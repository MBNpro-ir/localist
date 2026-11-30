#include <flutter/dart_project.h>
#include <flutter/flutter_view_controller.h>
#include <windows.h>
#include <shobjidl.h>

#include <cctype>
#include <algorithm>
#include <csignal>
#include <cstdio>
#include <cstdlib>
#include <exception>
#include <sstream>
#include <string>
#include <vector>

#include "flutter_window.h"
#include "embedded_remote.h"
#include "elevated_startup.h"
#include "virtual_devices.h"
#include "virtual_audio_driver.h"
#include "utils.h"

namespace {

constexpr const wchar_t kSingleInstanceMutexName[] =
    L"Local\\PRS.Localist.SingleInstance";
constexpr const wchar_t kDebugLogFileName[] = L"debug.log";
constexpr const wchar_t kRunMarkerFileName[] = L"localist-running.marker";
constexpr const char kDebugPreferenceKey[] = "\"flutter.debug.activeMode\"";

bool IsAnotherInstanceRunning(HANDLE mutex) {
  if (mutex == nullptr) {
    return ::GetLastError() == ERROR_ACCESS_DENIED;
  }
  return ::GetLastError() == ERROR_ALREADY_EXISTS;
}

void ActivateExistingWindow() {
  const UINT activate = RegisterWindowMessageW(L"PRS.Localist.Activate");
  for (int attempt = 0; attempt < 30; ++attempt) {
    const HWND window = FindWindowW(L"FLUTTER_RUNNER_WIN32_WINDOW", L"Localist");
    if (window != nullptr) {
      DWORD owner = 0;
      GetWindowThreadProcessId(window, &owner);
      AllowSetForegroundWindow(owner);
      PostMessageW(window, activate, 0, 0);
      return;
    }
    Sleep(100);
  }
}

std::wstring ModulePath() {
  std::vector<wchar_t> buffer(MAX_PATH);
  DWORD length = 0;
  while (true) {
    length = ::GetModuleFileNameW(nullptr, buffer.data(),
                                  static_cast<DWORD>(buffer.size()));
    if (length == 0) {
      return L"";
    }
    if (length < buffer.size() - 1) {
      return std::wstring(buffer.data(), length);
    }
    buffer.resize(buffer.size() * 2);
  }
}

std::wstring ParentDirectory(const std::wstring& path) {
  const size_t slash = path.find_last_of(L"\\/");
  if (slash == std::wstring::npos) {
    return L"";
  }
  if (slash <= 2) {
    return path.substr(0, slash + 1);
  }
  return path.substr(0, slash);
}

std::wstring JoinPath(const std::wstring& directory,
                      const std::wstring& name) {
  if (directory.empty()) {
    return name;
  }
  const wchar_t last = directory.back();
  if (last == L'\\' || last == L'/') {
    return directory + name;
  }
  return directory + L"\\" + name;
}

std::wstring ExeDirectory() {
  return ParentDirectory(ModulePath());
}

std::wstring DebugLogPath() {
  return JoinPath(ExeDirectory(), kDebugLogFileName);
}

std::wstring RunMarkerPath() {
  return JoinPath(ExeDirectory(), kRunMarkerFileName);
}

std::string WideToUtf8(const std::wstring& value) {
  return Utf8FromUtf16(value.c_str());
}

std::string Timestamp() {
  SYSTEMTIME time{};
  ::GetLocalTime(&time);
  char buffer[64];
  sprintf_s(buffer, "%04u-%02u-%02uT%02u:%02u:%02u.%03u",
            time.wYear, time.wMonth, time.wDay, time.wHour, time.wMinute,
            time.wSecond, time.wMilliseconds);
  return buffer;
}

std::string LastErrorText(DWORD error) {
  if (error == 0) {
    return "none";
  }
  std::ostringstream stream;
  stream << "0x" << std::hex << error;
  return stream.str();
}

bool ReadTextFile(const std::wstring& path, std::string* output) {
  FILE* file = nullptr;
  if (_wfopen_s(&file, path.c_str(), L"rb") != 0 || file == nullptr) {
    return false;
  }
  fseek(file, 0, SEEK_END);
  const long size = ftell(file);
  rewind(file);
  output->clear();
  if (size > 0) {
    output->resize(static_cast<size_t>(size));
    fread(output->data(), 1, static_cast<size_t>(size), file);
  }
  fclose(file);
  return true;
}

bool WriteTextFile(const std::wstring& path, const std::string& text) {
  FILE* file = nullptr;
  if (_wfopen_s(&file, path.c_str(), L"wb") != 0 || file == nullptr) {
    return false;
  }
  fwrite(text.data(), 1, text.size(), file);
  fclose(file);
  return true;
}

void AppendTextFile(const std::wstring& path, const std::string& text) {
  FILE* file = nullptr;
  if (_wfopen_s(&file, path.c_str(), L"ab") != 0 || file == nullptr) {
    return;
  }
  fwrite(text.data(), 1, text.size(), file);
  fclose(file);
}

std::wstring EnvironmentVariable(const wchar_t* name) {
  const DWORD size = ::GetEnvironmentVariableW(name, nullptr, 0);
  if (size == 0) {
    return L"";
  }
  std::wstring value(size, L'\0');
  const DWORD written = ::GetEnvironmentVariableW(name, value.data(), size);
  if (written == 0) {
    return L"";
  }
  value.resize(written);
  return value;
}

std::wstring CurrentDirectory() {
  const DWORD size = ::GetCurrentDirectoryW(0, nullptr);
  if (size == 0) {
    return L"";
  }
  std::wstring value(size, L'\0');
  const DWORD written =
      ::GetCurrentDirectoryW(static_cast<DWORD>(value.size()), value.data());
  if (written == 0) {
    return L"";
  }
  value.resize(written);
  return value;
}

std::wstring PreferencesPath() {
  const std::wstring app_data = EnvironmentVariable(L"APPDATA");
  if (app_data.empty()) {
    return L"";
  }
  return JoinPath(JoinPath(JoinPath(app_data, L"PRS"), L"Localist"),
                  L"shared_preferences.json");
}

bool IsDebugPreferenceEnabled() {
  std::string preferences;
  if (!ReadTextFile(PreferencesPath(), &preferences)) {
    return false;
  }
  const size_t key = preferences.find(kDebugPreferenceKey);
  if (key == std::string::npos) {
    return false;
  }
  const size_t colon = preferences.find(':', key);
  if (colon == std::string::npos) {
    return false;
  }
  size_t value = colon + 1;
  while (value < preferences.size() &&
         isspace(static_cast<unsigned char>(preferences[value]))) {
    ++value;
  }
  return preferences.compare(value, 4, "true") == 0;
}

void AppendNativeDebugLog(const std::string& message) {
  if (!IsDebugPreferenceEnabled()) return;
  AppendTextFile(DebugLogPath(),
                 "[" + Timestamp() + "] Native: " + message + "\r\n");
}

std::string ArchitectureName() {
  SYSTEM_INFO info{};
  ::GetNativeSystemInfo(&info);
  switch (info.wProcessorArchitecture) {
    case PROCESSOR_ARCHITECTURE_AMD64:
      return "x64";
    case PROCESSOR_ARCHITECTURE_ARM64:
      return "arm64";
    case PROCESSOR_ARCHITECTURE_INTEL:
      return "x86";
    case PROCESSOR_ARCHITECTURE_ARM:
      return "arm";
    default:
      return "unknown";
  }
}

void AppendBootDiagnostics() {
  std::ostringstream stream;
  stream << "Process start pid=" << ::GetCurrentProcessId()
         << " exe=" << WideToUtf8(ModulePath())
         << " cwd=" << WideToUtf8(CurrentDirectory())
         << " arch=" << ArchitectureName()
         << " appData=" << WideToUtf8(EnvironmentVariable(L"APPDATA"))
         << " prefs=" << WideToUtf8(PreferencesPath())
         << " commandLine=" << WideToUtf8(::GetCommandLineW());
  AppendNativeDebugLog(stream.str());
}

struct RunMarker {
  bool exists = false;
  bool debug_at_start = false;
  std::string text;
};

RunMarker ReadRunMarker() {
  RunMarker marker;
  marker.exists = ReadTextFile(RunMarkerPath(), &marker.text);
  marker.debug_at_start =
      marker.text.find("debugAtStart=1") != std::string::npos;
  return marker;
}

void WriteRunMarker(bool debug_at_start) {
  std::ostringstream stream;
  stream << "startedAt=" << Timestamp() << "\n"
         << "pid=" << ::GetCurrentProcessId() << "\n"
         << "debugAtStart=" << (debug_at_start ? "1" : "0") << "\n"
         << "exe=" << WideToUtf8(ModulePath()) << "\n";
  WriteTextFile(RunMarkerPath(), stream.str());
}

void DeleteRunMarker() {
  ::DeleteFileW(RunMarkerPath().c_str());
}

// An uncleared marker also occurs after Task Manager / forced shutdown.
// It must never change the user's logging preference or block startup.
void HandlePreviousAbnormalExit(bool debug_preference_enabled) {
  if (ReadRunMarker().exists && debug_preference_enabled) {
    AppendNativeDebugLog("Previous run ended without a clean shutdown.");
  }
}

LONG WINAPI HandleUnhandledException(EXCEPTION_POINTERS* exception_info) {
  std::ostringstream stream;
  stream << "Unhandled SEH exception";
  if (exception_info != nullptr && exception_info->ExceptionRecord != nullptr) {
    stream << " code=0x" << std::hex
           << exception_info->ExceptionRecord->ExceptionCode
           << " address=" << exception_info->ExceptionRecord->ExceptionAddress;
  }
  AppendNativeDebugLog(stream.str());
  return EXCEPTION_EXECUTE_HANDLER;
}

void HandleTerminate() {
  AppendNativeDebugLog("std::terminate called.");
  std::abort();
}

void HandleSignal(int signal) {
  std::ostringstream stream;
  stream << "Process signal received signal=" << signal;
  AppendNativeDebugLog(stream.str());
  std::_Exit(EXIT_FAILURE);
}

void InstallCrashHandlers() {
  ::SetUnhandledExceptionFilter(HandleUnhandledException);
  std::set_terminate(HandleTerminate);
  std::signal(SIGABRT, HandleSignal);
  std::signal(SIGSEGV, HandleSignal);
  std::signal(SIGILL, HandleSignal);
}

}  // namespace

void MarkLocalistCleanExit() { DeleteRunMarker(); }

int APIENTRY wWinMain(_In_ HINSTANCE instance, _In_opt_ HINSTANCE prev,
                      _In_ wchar_t *command_line, _In_ int show_command) {
#ifdef LOCALIST_CAPTURE_QA_RUNNER
  ::SetCurrentDirectoryW(ExeDirectory().c_str());
  ::CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
  flutter::DartProject qa_project(JoinPath(ExeDirectory(), L"data"));
  qa_project.set_dart_entrypoint_arguments(GetCommandLineArguments());
  FlutterWindow qa_window(qa_project, false);
  if (!qa_window.Create(L"LocalistCaptureReceiverQA", Win32Window::Point(0, 0), Win32Window::Size(160, 120))) return EXIT_FAILURE;
  qa_window.SetQuitOnClose(true);
  MSG qa_message;
  while (::GetMessage(&qa_message, nullptr, 0, 0)) {
    ::TranslateMessage(&qa_message); ::DispatchMessage(&qa_message);
  }
  ::CoUninitialize();
  return EXIT_SUCCESS;
#endif
  if (IsEmbeddedRemoteExecutable()) return RunEmbeddedRemote(instance);
  // Explorer's sign-in Run key starts applications in an arbitrary directory.
  ::SetCurrentDirectoryW(ExeDirectory().c_str());
  const auto arguments = GetCommandLineArguments();
  if (std::find(arguments.begin(), arguments.end(), "--install-windows-integration") != arguments.end()) {
    const auto configuration=JoinPath(ExeDirectory(),L"capture-devices.ini");
    const int registeredCameras = InstalledLocalistCameraCount(ExeDirectory());
    const int installedMicrophones = InstalledLocalistCableCount();
    int cameras=GetPrivateProfileIntW(L"Devices",L"Cameras",registeredCameras > 0 ? registeredCameras : 1,configuration.c_str());
    int microphones=GetPrivateProfileIntW(L"Devices",L"Microphones",installedMicrophones > 0 ? installedMicrophones : 1,configuration.c_str());
    std::wstring packages;
    for(const auto& argument:arguments){
      if(argument.rfind("--camera-count=",0)==0){const int n=atoi(argument.c_str()+15);if(n)cameras=n;}
      if(argument.rfind("--microphone-count=",0)==0){const int n=atoi(argument.c_str()+19);if(n)microphones=n;}
      if(argument.rfind("--cable-packages=",0)==0){const auto p=argument.substr(17);
        const int size=MultiByteToWideChar(CP_UTF8,MB_ERR_INVALID_CHARS,p.data(),static_cast<int>(p.size()),nullptr,0);
        packages.resize(size);if(size)MultiByteToWideChar(CP_UTF8,MB_ERR_INVALID_CHARS,p.data(),static_cast<int>(p.size()),packages.data(),size);}
    }
    if(cameras<1||cameras>4||microphones<1||microphones>4)return EXIT_FAILURE;
    if (!InstallLocalistCableCount(ExeDirectory(),microphones,packages)) return EXIT_FAILURE;
    const bool microphoneReboot = GetLastError() == ERROR_SUCCESS_REBOOT_REQUIRED;
    if (!InstallLocalistCameras(ExeDirectory(),cameras)) return EXIT_FAILURE;
    if (!ConfigureLocalistLanAccess(ExeDirectory(), true)) return EXIT_FAILURE;
    if (!MigrateLegacyLocalistStartup(JoinPath(ExeDirectory(), L"Localist.exe"))) return EXIT_FAILURE;
    if (!WritePrivateProfileStringW(L"Devices",L"Cameras",std::to_wstring(cameras).c_str(),configuration.c_str()) ||
        !WritePrivateProfileStringW(L"Devices",L"Microphones",std::to_wstring(microphones).c_str(),configuration.c_str())) return EXIT_FAILURE;
    return microphoneReboot ? ERROR_SUCCESS_REBOOT_REQUIRED : EXIT_SUCCESS;
  }
  if (std::find(arguments.begin(), arguments.end(), "--repair-elevated-startup") != arguments.end()) {
    return MigrateLegacyLocalistStartup(JoinPath(ExeDirectory(), L"Localist.exe")) ? EXIT_SUCCESS : EXIT_FAILURE;
  }
  if (std::find(arguments.begin(), arguments.end(), "--remove-windows-integration") != arguments.end()) {
    const auto app = JoinPath(ExeDirectory(), L"Localist.exe");
    const bool task = !IsElevatedStartupEnabled(app) || ConfigureElevatedStartup(false, app);
    bool camera = true;
    for (int slot = 0; slot < 4; ++slot)
      camera = ConfigureLocalistCamera(ExeDirectory(), false, slot) && camera;
    const bool firewall = ConfigureLocalistLanAccess(ExeDirectory(), false);
    const bool microphone = RemoveLocalistMicrophones(ExeDirectory());
    return task && camera && firewall && microphone ? EXIT_SUCCESS : EXIT_FAILURE;
  }
  bool startup = false;
  for (const auto& argument : arguments) {
    if (argument == "--startup") startup = true;
    constexpr char wait_prefix[] = "--wait-for-pid=";
    if (argument.rfind(wait_prefix, 0) == 0) {
      const DWORD pid = static_cast<DWORD>(strtoul(
          argument.c_str() + sizeof(wait_prefix) - 1, nullptr, 10));
      HANDLE previous = ::OpenProcess(SYNCHRONIZE, FALSE, pid);
      if (previous != nullptr) {
        const DWORD waited = ::WaitForSingleObject(previous, 45000);
        ::CloseHandle(previous);
        if (waited != WAIT_OBJECT_0) return EXIT_FAILURE;
      }
    }
  }
  HANDLE single_instance_mutex =
      ::CreateMutexW(nullptr, TRUE, kSingleInstanceMutexName);
  if (IsAnotherInstanceRunning(single_instance_mutex)) {
    if (!startup) ActivateExistingWindow();
    if (single_instance_mutex != nullptr) {
      ::CloseHandle(single_instance_mutex);
    }
    return EXIT_SUCCESS;
  }

  bool debug_preference_enabled = IsDebugPreferenceEnabled();
  HandlePreviousAbnormalExit(debug_preference_enabled);
  if (debug_preference_enabled) {
    AppendBootDiagnostics();
  }
  WriteRunMarker(debug_preference_enabled);
  InstallCrashHandlers();
  const HRESULT app_id_result =
      ::SetCurrentProcessExplicitAppUserModelID(L"PRS.Localist");
  if (debug_preference_enabled && FAILED(app_id_result)) {
    AppendNativeDebugLog("SetCurrentProcessExplicitAppUserModelID failed.");
  }

  // Attach to console when present (e.g., 'flutter run') or create a
  // new console when running with a debugger.
  if (!::AttachConsole(ATTACH_PARENT_PROCESS) && ::IsDebuggerPresent()) {
    CreateAndAttachConsole();
  }

  const HRESULT com_result = ::CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
  const bool com_initialized = SUCCEEDED(com_result);
  if (debug_preference_enabled) {
    std::ostringstream stream;
    stream << "CoInitializeEx result=0x" << std::hex << com_result
           << " lastError=" << LastErrorText(::GetLastError());
    AppendNativeDebugLog(stream.str());
  }

  flutter::DartProject project(JoinPath(ExeDirectory(), L"data"));

  std::vector<std::string> command_line_arguments = GetCommandLineArguments();

  project.set_dart_entrypoint_arguments(std::move(command_line_arguments));

  FlutterWindow window(project);
  Win32Window::Point origin(10, 10);
  Win32Window::Size size = Win32Window::Size::SystemDefault();
  if (!window.Create(L"Localist", origin, size)) {
    AppendNativeDebugLog("Flutter window creation failed.");
    DeleteRunMarker();
    if (com_initialized) {
      ::CoUninitialize();
    }
    if (single_instance_mutex != nullptr) {
      ::CloseHandle(single_instance_mutex);
    }
    if (!startup) {
      const bool persian = PRIMARYLANGID(::GetUserDefaultUILanguage()) == LANG_PERSIAN;
      ::MessageBoxW(nullptr,
          persian ? L"پنجرهٔ لوکالیست ساخته نشد. کد خطا: WIN-UI-INIT"
                  : L"Localist could not open its window. Error: WIN-UI-INIT",
          L"Localist", MB_OK | MB_ICONERROR);
    }
    return EXIT_FAILURE;
  }
  window.SetQuitOnClose(true);

  ::MSG msg;
  while (::GetMessage(&msg, nullptr, 0, 0)) {
    ::TranslateMessage(&msg);
    ::DispatchMessage(&msg);
  }

  if (debug_preference_enabled) {
    AppendNativeDebugLog("Process exited normally.");
  }
  DeleteRunMarker();
  if (com_initialized) {
    ::CoUninitialize();
  }
  if (single_instance_mutex != nullptr) {
    ::CloseHandle(single_instance_mutex);
  }
  return EXIT_SUCCESS;
}
