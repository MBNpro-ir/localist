set(LOCALIST_UPDATER_BINARY_NAME "LocalistUpdater")

add_executable(${LOCALIST_UPDATER_BINARY_NAME} WIN32
  "main.cpp"
)

apply_standard_settings(${LOCALIST_UPDATER_BINARY_NAME})
# The updater runs from a private temporary copy while the app is replaced.
set_property(TARGET ${LOCALIST_UPDATER_BINARY_NAME} PROPERTY
  MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
target_compile_definitions(${LOCALIST_UPDATER_BINARY_NAME} PRIVATE "NOMINMAX")
target_link_libraries(${LOCALIST_UPDATER_BINARY_NAME} PRIVATE "shell32.lib")
