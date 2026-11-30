# Release Notes

## [7.4.4] — Windows first-launch reliability

- Bundled the Visual C++ runtime so Localist can start on Windows computers
  where the runtime is missing. The temporary updater is now self-contained.
- Windows retries with Skia if the primary renderer cannot initialize. Windows
  appearance errors no longer prevent the language screen from opening.
- Localist reports an error code if startup fails before the main screen opens.
  Setup identifies missing Windows media components on affected Windows N editions.

## [7.4.3] — About navigation and hosted updates

- About Localist has a Back button in the Windows title bar and a new animated
  illustration with two opposing 3D arrows. The illustration respects reduced
  motion settings.
- Windows checks for updates and verifies Setup downloads from `mbnpro.ir`.
  Android builds downloaded from the site find the matching APK and open it in
  the browser when you choose Download.

## [7.4.2] — Android permissions, microphone modes, and About Localist

- Android file transfers use scoped app storage. Use Transfer history to open
  or share received files. Android updates come from the installation source.
- Android 9 and later use a new release signing key with Android's upgrade
  lineage. Android 8 still uses the legacy certificate for update compatibility.
- Android Remote Control can host screen viewing after consent and connect to
  remote devices. Android touch control requires Accessibility consent.
  Android keeps local HTTP/SOCKS5 proxy support. System-wide VPN receiving and
  root routing were removed from the Android build.
- Choose an Android microphone input and a supported recording mode. The Player
  displays the connected sender's choices. The Original microphone sound button
  turns off Localist's echo cancellation, noise suppression, and automatic gain.
- Added a short low-latency audio buffer and smoothed playback after missing
  frames to reduce clicks at interruptions.
- Open About Localist beside the app name for project links and privacy details.

## [7.4.1] — Clear Sharing and Receiving flows

- Quick Send Receiving shows device readiness and transfer history. Nearby
  devices and browser transfer for iPhone or Mac are available in Sharing.
- Remote Control Sharing shows this device’s ID, password and host controls.
  Receiving contains Connect, Paste & connect, and the address book.
- Stream Sharing serves the selected media on one local address with a fixed
  port and one QR code. Stream Receiving finds nearby streams automatically,
  opens the selected stream in a browser, and accepts a manually entered address.
  Phones can also scan the QR code.
- Android Remote Control settings show the options supported on the phone.
  Printer setup and Windows-specific display and session controls remain on Windows.

## [7.4.0] — Send and Receive, nearby streams, and live capture controls

- Start with Send or Receive. On phones, the feature icons are at the bottom.
  The Quick Send readiness card scrolls with both pages. Receive shows when
  nearby discovery is running and how many devices it found.
- Find shared streams automatically on the local network. Scan the gallery QR
  in Localist or open the gallery in a browser.
- Start discovery when its feature becomes visible. Leaving the feature stops
  searches while active transfers and sessions continue.
- Change a connected phone’s camera and audio settings directly on its Windows
  receiver card, including camera input, resolution, zoom, microphone and audio
  processing.
- Android camera capture follows device orientation at 16:9 or 9:16. The
  local preview stays in a 9:16 portrait frame, and camera light is in the
  live toolbar.
- Windows VPN proxy settings save as they change and flag invalid values
  before allowing the service to start.

## [7.3.2] — Windows updater recovery and safe device migration

- Fixed Windows update recovery when a prepared download was removed. Setup
  selection and validation now share the same versioned package-name rules.
  Missing packages show a useful retry message and official download link.
- Fixed Setup passing unexpanded device-count parameters. Selected webcam and
  microphone counts now reach the app correctly, including licensed cable
  package paths containing spaces.
- Updates retain the installed capture-device configuration instead of copying
  stale build settings. Legacy installations without a settings file retain
  their registered webcam slots and existing audio cables. Shared VB-CABLE
  devices remain installed; previous versioned webcam modules remain available
  during registration migration.
- Windows updater requests normal Setup elevation when needed and waits for
  device maintenance to finish before restarting the app.
- Improved Persian/English interfaces and error messages across the app, web
  transfer and capture viewer. Embedded Remote Control follows the app language.
- Added redacted diagnostics and debug confirmation; fixed duplicate debug
  dialogs and sensitive native exception details appearing in debug traces.
- New GitHub releases remain drafts until every platform package is uploaded.

**Migration:** versions through 7.2.0 use a ZIP-only updater. Install the Windows
Setup manually once over the existing installation; no uninstall is needed.
Later versions update through Setup. Windows 10 build 19041 or later is required.

Validation: 238 passing Flutter tests, clean analysis, Windows Release build,
live release download/SHA-256 verification, isolated real Setup
install/update/repair/relaunch/uninstall and native device-migration tests.
Physical driver upgrades, Windows 10 hardware and UAC interaction were not
repeated for this release.

## [7.3.1] — Live audio controls, USB microphone recovery and independent outputs

- Added Server and Player panels for camera/microphone sharing. Server input
  selectors and settings keep their position after Start. Microphone-only
  sessions show audio controls without a camera preview.
- Server audio settings are displayed in Player and can be changed from either
  device while connected: echo cancellation, noise suppression, automatic gain,
  continuous transmission, quality/bitrate, PCM and manual gain from -30 to
  +40 dB. Applied state is synchronized between devices. Camera hardware
  controls remain available when the sender supports them.
- Fixed Android USB-tethering media discovery by including downstream network
  interfaces in WebRTC. Available Bluetooth SCO/LE and USB microphones update
  automatically without separate Bluetooth or Refresh input buttons.
- Windows reception writes to an allocated VB-CABLE recording device without
  speaker monitoring or changing system volume/default devices. Independent
  licensed A/B/C/D cables are supported for up to four microphone outputs.
  The base signed VB-CABLE package is included unchanged; additional cables
  require the user's separately licensed packages.
- Setup lets users select 1–4 webcams and microphones, detects existing devices
  and preserves settings during updates. Windows is distributed as Setup only.
  Shared VB-CABLE drivers are retained when Localist is uninstalled.
- Added per-Player audio output, gain, bounded buffer and EventSync controls,
  plus Android AudioTrack/OpenSL ES playback options. System/app audio sharing
  is available on supported Windows/Android devices; Android 10+ requires
  MediaProjection consent and apps may prohibit playback capture.
- Server audio/video charts display estimated transport delay in milliseconds.
  Estimates use RTT/2 and encoder statistics rather than claiming measured
  end-to-end playback delay. Android background services share silent status
  notifications.

Validation: 219 passing Flutter tests, clean analysis, native packet/queue/gain
probes, Windows Release and Android ARM64/x86_64 Debug builds. Physical USB
microphone-only reception reached the Windows virtual recording endpoint with
unchanged system volume/default devices. Android emulator runtime checks covered
Opus/PCM, AudioTrack/OpenSL ES, live gain/APM/input changes and retained RTC
connections. Bluetooth input enumeration was observed; Bluetooth capture quality,
four physical independent microphones and Android system-audio capture are not
claimed as hardware-tested. See docs/WINDOWS_VB_CABLE.md for evidence and limits.

## [7.2.1] — Windows webcam reception and Setup-only distribution

- Fixed Windows Unified Plan reception: register incoming OnTrack streams before
  native renderer lookup. Prevent audio-first binding and asynchronous detach
  from leaving a reconnected video source blank while RTP still decodes.
- Windows is distributed only as Setup. Setup registers all four x86/x64 virtual
  webcams and an executable-scoped local-subnet firewall rule, including USB
  networks classified as Public. The app updater verifies and runs this Setup
  after restart confirmation. Removal cleans this installation's integration.
- **Migration:** versions through 7.2.0 used a ZIP-only updater. Install this
  Setup manually once; later updates use Setup automatically.
- Removed camera sharing links, copy-link controls and browser/OBS URL
  instructions. Localist discovers receivers automatically; OBS and desktop
  programs select the installed Localist Camera device.
- Camera orientation now uses the actual WebRTC frame metadata rather than
  reconstructing raw camera sensor rotation. Locked landscape/portrait rotate
  the image itself instead of letterboxing a portrait image into landscape.
  Preview rebinding is serialized, including screen-off/resume transitions.
- Support camera format enumeration when Android falls back to Camera1.
  Optional encoder rate-control rejection no longer drops a negotiated peer.
  Stalled viewer handshakes release their slots. Capture state and errors are
  exported in logs with pairing credentials redacted.

Validation: Flutter suite and clean analysis; device-side asymmetric-pixel
rotation tests; real Android WebRTC to four Windows receivers, forced reconnect,
RTP audio/video counters, four real DirectShow webcam consumers and libobs at
four output formats; actual Setup install/update/repair/native-updater handoff,
downgrade rejection and uninstall with user data retained.

Android source hardware was the API 30 emulator; Windows receive ran on this
workstation. The reported physical phone and Windows 10 PC were not available
for direct acceptance. Independent virtual microphone endpoints are unchanged.

## [7.2.0] — Hardware capture settings, linked preview rotation and remote privileges

- **Camera and microphone selection:** concrete available inputs are selected
  from the start. Removed Automatic input entries and the redundant Rear
  camera switch. Camera resolution and frame-rate choices come from the
  selected device, including supported sizes above 1080p and nonstandard
  aspect ratios. Camera capabilities refresh when the selected device changes.
- **Device-specific bitrate:** Android queries supported WebRTC encoder
  capabilities for the selected resolution/FPS. Rate controls use those limits
  rather than a fixed 250–12000 kbps interval. Where a Windows driver does not
  report encoder limits, the UI states that and accepts a target rate instead
  of inventing hardware bounds. Network/thermal conditions still affect the
  achieved quality and rate.
- **Video and preview orientation:** Landscape is the default. Automatic uses
  physical device rotation even with Android display rotation locked. Portrait
  and Landscape retain the selected canvas, with upright image content fitted
  without stretching. Pixels are rotated before local preview and transmission;
  preview dimensions follow the actual rendered frames.
- **Simpler capture controls:** background sharing, paired receiver/OBS
  controls and automatic device reception remain enabled. Removed their
  unnecessary switches; per-device camera/audio/connection switches remain.
  OBS capture settings receive the sender's actual modes and bitrate bounds.
- **Android capture stability:** wait for foreground-service destruction before
  a new capture starts; prevent late stop callbacks from terminating a new
  session. Starting/stopping or changing capture settings is serialized, and
  cancelled startup cannot revive capture. Frame-processing errors report an
  actionable message and stop capture instead of escaping its capture thread.
- **Remote Control privileges:** use upstream's elevated portable bootstrap so
  an already-authorized Windows host starts its authenticated SYSTEM helper
  automatically. Initial Windows admin authorization remains necessary;
  destination password/2FA/manual approval policies are preserved. Android's
  Input permission request disappears after permission is granted and returns
  if it is revoked.

**Validation:** 197 Flutter tests passed, clean analysis, Android device-side
capability/rotation/foreground-service tests, compiled camera/mic restart stress
(8 sessions and 5 cancelled starts), real WebRTC preview/receiver orientation,
Windows camera enumeration and four independent OBS camera/control tests.
The native privilege probe confirmed the authenticated SYSTEM helper.

**Coverage:** Android hardware acceptance used an API 30 emulator; physical
phone/cable configurations and every OEM's camera/codec limits are not claimed.
Four independent virtual microphone endpoints remain outside this update.
See [capture validation](https://github.com/MBNpro-ir/localist/blob/v7.2.0/docs/VALIDATION_CAPTURE_DEVICE_SETTINGS.md)
and [remote privilege validation](https://github.com/MBNpro-ir/localist/blob/v7.2.0/docs/VALIDATION_REMOTE_PRIVILEGE.md).

## [7.1.0] — Automatic multi-device capture and Remote Control IPC repair

- **Automatic camera and microphone reception:** discover active Localist
  senders on the local network and receive up to four simultaneous streams,
  without copying a URL. Each device has its own enable, video and audio
  switches, authorized capture settings and persistent webcam slot.
- **Four Windows webcams:** received video is exposed as Localist Camera 1–4.
  Independent DirectShow consumers, Chrome and OBS were exercised with real
  frames. OBS Configure Video controls target only the paired sender after
  that sender grants permission. Audio reception supports independent mute;
  input to other applications still uses an installed virtual-audio driver
  and a mixed audio output, not four separate virtual microphone endpoints.
- **Cable preference:** USB tethering network interfaces take precedence over
  Wi-Fi for discovery and media candidates. Network routes refresh after
  launch so a newly connected cable can be recognized. USB tethering must be
  enabled; a charge-only USB connection does not create a network route.
- **Camera orientation:** automatic device rotation or portrait/landscape
  locks affect outgoing video. Mic, camera pause, camera switch, mirror,
  screen-off and stop controls use a compact icon toolbar.
- **iPhone browser transfer:** choose the current local network without
  starting or configuring a hotspot, alongside the existing hotspot option.
- **Windows Remote Control:** preserve byte-identical app/helper executables
  required by authenticated native IPC. The helper is hidden using file
  metadata instead of modifying PE resources. ZIP and Setup include it, and
  package checks reject a mismatched executable pair or missing camera module.
  The status indicator waits for a device ID before displaying Ready.

**Validation:** 187 passing Flutter tests, clean analysis, Windows Release and
Android Debug builds, four concurrent Android WebRTC receivers, actual
orientation changes, LAN-only web transfer, four native/browser webcam
consumers, OBS capture and isolated installer lifecycle checks.

**Coverage limits:** the original Windows 10 machine, physical USB failover,
four physical phones, iPhone browser hardware and every third-party webcam
application have not been tested. Independent virtual microphone inputs need
additional driver work. See [validation details](https://github.com/MBNpro-ir/localist/blob/v7.1.0/docs/VALIDATION_7.1.0.md).

## [7.0.0] — Camera & Mic, rebuilt web streaming and reliable file transfers

- **Camera & Mic:** share live video/audio over Wi-Fi or USB tethering and
  receive in Localist, a browser or an OBS Browser Source. Android includes
  screen-off capture, battery presets, resolution/FPS/bitrate, input selection,
  noise/echo/gain controls, hardware zoom and torch. Capture controls adapt to
  desktop, narrow displays and larger text.
- **Windows webcam output:** Localist Camera works as a DirectShow webcam,
  including in OBS, with independent output resolution/FPS. OBS Configure Video
  can control the paired sender after opt-in. Received audio can route to a
  virtual audio device; installing VB-CABLE remains an explicit user action
  using the signature-checked official installer.
- **New Stream web interface:** responsive Persian/English gallery and player,
  light/dark themes, thumbnails, search, media filters, sorting, grid/list views,
  a collection sidebar, keyboard controls and image zoom/pan. All assets load
  locally; native media controls remain available without JavaScript. Sharing
  addresses stay IP:port.
- **File transfers with VPN:** an active VPN now displays a warning while
  sending, receiving, discovery, manual connections and browser sharing remain
  enabled. VPN status changes preserve existing transfer sessions and nearby
  devices. Actual LAN reachability still depends on the VPN's routing policy.
- **Remote Control:** updated the embedded RustDesk source and matching native
  engines to pinned upstream commit `78450f49877fa047b729619c662703ed93bb119a`.
  Improved self-device filtering, inline credential copy, encrypted saved-device
  passwords with edit/remove, private-server migration and discovery startup.
- **Android:** opening Localist preserves an existing VPN. Foreground services
  and incoming requests share one silent notification. Transfer sounds play
  once per batch, with a distinct failure cue. APKs retain only their target ABI.
- **Windows installation:** Persian animated Setup and uninstaller support
  installation discovery, repair/upgrade and downgrade protection. App and
  remote hosts use administrator privileges, with per-user elevated startup
  registration and a hidden helper icon.

**Validation:** 179 passing Flutter tests, clean analysis, successful local
Windows build, verified bundled native engines, real loopback file transfers,
Chrome web-player acceptance and OBS/Chrome/FFmpeg webcam consumers. Physical
iPhone/TV/console coverage and all third-party webcam/VPN configurations are
not claimed; codec and virtual-device compatibility depend on the destination.

Details: [core validation](https://github.com/MBNpro-ir/localist/blob/v7.0.0/docs/VALIDATION_6.1.0_LOCAL.md),
[notifications and devices](https://github.com/MBNpro-ir/localist/blob/v7.0.0/docs/VALIDATION_6.1.0_NOTIFICATIONS_DEVICES.md),
[OBS and startup](https://github.com/MBNpro-ir/localist/blob/v7.0.0/docs/VALIDATION_6.1.0_OBS.md),
[Stream web](https://github.com/MBNpro-ir/localist/blob/v7.0.0/docs/VALIDATION_6.1.0_STREAM_WEB.md),
[VPN and transfers](https://github.com/MBNpro-ir/localist/blob/v7.0.0/docs/VALIDATION_6.1.0_VPN_TRANSFERS.md).

## [6.0.9] — Reliable remote passwords and immediate settings synchronization

Permanent passwords now enable the correct authentication policy and apply
immediately to the retained Windows host. The host reads fresh settings across
processes instead of keeping an outdated preferences cache. Changing or removing
a permanent password updates the accepted credentials, and one-time password
changes wait for the new native value before it is displayed or copied.

Android settings now run the native permission, network and audio callbacks;
server configuration changes reconnect with the complete ID/relay/key settings.
Password forms retain native errors and no longer erase an existing password
when submitted empty. Audio inputs use actual device names, unavailable saved
printers remain selected, and RDP controls show the actual system state.

Validation includes 148 passing tests, clean analysis, Windows and Android Debug
builds, 83 matching setting readbacks, real bidirectional password authentication,
two-factor login and permanent-password login after restarting the Windows host.
See the [setting-by-setting validation report](docs/VALIDATION_REMOTE_SETTINGS.md)
for details and device/peripheral testing limits.

## [6.0.8] — Remote host liveness and embedded session stability

Remote Control no longer retires a live embedded RustDesk host when its Flutter
heartbeat is delayed while opening a session or child window. Native identity
checks verify the executable path, creation time, user and Windows session;
authenticated active sessions remain protected. Session opening has a longer
startup window and does not replay commands after a failed dispatch.

Child Flutter windows register the file-drop plugin so Quick Send and the remote
file manager keep drag and drop support. The Remote Control page now shows one
`This device` heading and a clear `Connect` heading for the destination card.

See [validation](docs/VALIDATION_6.0.8.md) for Windows, Android emulator and
official RustDesk relay interoperability evidence.

## [6.0.7] — Remote host recovery and multi-media web gallery

Remote Control validates the bundled host's executable path, SHA-256 identity,
fresh heartbeat and authenticated readiness before reusing it. Stale hosts left
by a crash or another build are retired with native process, user, session and
creation-time checks. Existing live sessions are protected and failed startup
can recover without accepting a different build's settings IPC.

Stream now accepts multiple photos, videos and audio files in one selection.
The local IP:port page shows a responsive gallery with lazy previews. Each
item has its own player, gallery return and previous/next navigation, playback
controls and HTTP seeking. DLNA casting has a separate media selection and
stable per-item URLs.

## [6.0.6] — ABI-labelled Android packages and reliable Windows drops

Android release APKs now use their exact ABI in the filename (`armeabi-v7a`
and `arm64-v8a`) so the package architecture is clear. Quick Send now accepts
Explorer OLE drops through `desktop_drop`, keeps the existing native Windows
fallback, expands dropped folders safely and prevents duplicate selections.
The Windows navigation rail uses an opaque dark surface on older Windows 10
compositors, avoiding a white rail when the app is in dark mode.

## [6.0.5] — Unified VPN sharing, LAN discovery and faster update flow

Sharing and Receiving now live under one VPN Sharing section. The navigation
order is Quick Send, Remote Control, VPN Sharing and Stream; active transfers,
VPN sessions, streaming and remote sessions reserve the feature area so other
controls cannot overlap them.

Stream addresses are now shown as a simple local `IP:port` root URL. The web
player still keeps its private media endpoint internally and supports playback
controls, seeking, volume, fullscreen, picture-in-picture and image zoom.

LAN discovery uses each physical interface's real prefix and directed broadcast
on Android, Windows and USB/RNDIS networks. Discovery remains available while
other pages are open, duplicate refreshes are coalesced, and multicast locks
are shared safely between discovery and Quick Send.

Updates download and prepare automatically. The update action shows download
progress, a green ready state and a deferred pulse. The install prompt requires
an explicit Yes or No choice and a newer release supersedes a prepared older
package. QR scanning waits for the camera view to attach and can retry on older
Android layouts. Persian labels for the changed Remote settings and Android
notifications were added.

Release validation is performed before publishing on the maintainer's machine;
the release workflow keeps native runtime, APK signature and artifact checks
while omitting the full Flutter analyzer and test suite to reduce build time.

## [6.0.4] — Stable desktop session dispatch and compact device views

Windows opens remote sessions through the retained hidden engine host instead of
starting another native command process per connection. Session close/show,
reused tabs, detached tabs and additional monitors retain the upstream window
callbacks without displaying the standalone home page. Connection requests are
serialized and are never automatically replayed after a failed dispatch.

The address book now uses the full desktop width. Choose Compact, Cards or List;
the preference is saved, columns respond to available width and text size, and
pages contain at most 12 devices. Search and filters reset pagination. Names,
tags, favorites and direct click-to-connect remain available.

Saved and recent devices display native online/offline responses, refreshed
while connected to the selected server. Missing, expired or failed responses are
shown as unknown. Fresh LAN discovery is shown separately. Old spaced IDs are
normalized without merging different device IDs. See
[validation and device acceptance limits](docs/VALIDATION_6.0.4.md).

## [6.0.3] — Android permissions and remote hosting fixes

Android Settings now has a Permissions page with separate screen capture, input,
file transfer, audio, clipboard and camera controls, plus system access status.
Welcome requests notifications, background activity and storage together; other
access remains optional and is requested with guidance when a feature needs it.
Restricted Accessibility instructions cover APKs installed from GitHub.

The Android host listens for incoming connections before screen capture is
enabled. Localist provides Accept, Decline and one-time-password sharing, checks
the required access before approval, restores native events after returning from
a session, and returns to the existing app when the final session closes.

Private server settings automatically enable relay. Clearing them selects public
servers. Windows retries settings IPC on the existing bridge, repairs disabled
startup approval when startup is enabled, and requests VPN elevation through a
scoped worker without restarting the main app. See [validation and remaining
device checks](docs/VALIDATION_6.0.3.md).

## [6.0.2] — Remote Control startup and attribution fix

Remote Control now shows the requested `Powered by RustDesk` attribution above
its workspace. Its Windows FFI/RPC bridge keeps one RustdeskPlatform instance
for the lifetime of the process; a failed partial initialization is never
retried by constructing a second bridge, removing the singleton RPC error that
left the page stuck at “Starting”.

## [6.0.1] — automatic updates and remote connection fixes

Updates now download and verify automatically, show real progress, and prepare the Windows bundle before asking to restart. The updater backs up the installed bundle, restores it after a failed copy and preserves unrelated files. Android uses the system installer and its required consent. Update notifications open the Updates page directly.

Remote Control automatically selects relay when private-server settings are populated. Temporary engine passwords are the default; incoming connections support password or manual approval. Mouse-button swapping is off by default, and copying an ID, password or connection shows an in-app confirmation. Windows printer settings enumerate actual installed printers.

The local Address Book supports names, tags, favorites, search, filters and sorting. Device cards connect directly, LAN discovery excludes the current device, and an animated status reflects engine registration and the selected server. Remote preferences adapt to wider Windows layouts with icon navigation.

Launching Localist again restores the existing window without an “already running” dialog. Forced closure, crashes and Debug builds no longer enable the user’s Debug logging preference automatically. See [validation and remaining device checks](docs/VALIDATION_6.0.1.md).

## [6.0.0] — Localist remote, stream and web sharing

Remote Control packages its native engine and session interface on Windows and Android. Settings apply inside Localist, the ID/relay defaults use the supplied server with an empty API field, and sessions interoperate with compatible official clients. Separate client installation is unnecessary.

Embedded sessions now follow Localist's colors and light/dark mode. Welcome includes the app's feature permissions, with explicit optional elevation/root controls and Android's per-session capture consent. Stream exposes its local Web player alongside network playback. Received history includes media previews, categories, search and sorting; completed Android remote uploads are also published to Download/Localist.

Windows startup, cross-process engine access, transfer progress and receive-batch sounds are corrected. Windows uses software codecs; receiver formats, drivers and OS permissions still determine feature support. See [validation and device-test limits](docs/VALIDATION_6.0.0.md).

## [5.0.10] — embedded Remote Control

Remote Control now includes its native engine and full session interface on Windows and Android, with no separate client installation. It is visible in Debug and Release; full preferences open through Localist Settings. Android includes all three native ABIs and capture/input/audio/clipboard services. Windows uses an isolated Localist engine identity.

Corresponding source, licenses and build/verification tools are included. This build has not been published. See [validation and device-test limits](docs/VALIDATION_5.0.10.md).

The identity card now formats the local ID and offers separate Copy ID, Copy
password and Copy connection actions. On the destination, Paste & connect
validates the payload, fills both fields and starts the requested session;
passwords are kept out of profile settings.

## [5.0.9] — local debug build

Adds multi-device web transfers, a gallery/history redesign, Stream with local browser/DLNA playback, Android Downloads storage and selected-label navigation. Fixes Windows startup, progress accounting and repeated receive sounds. Remote launches the official RustDesk companion and is visible only in debug builds; the complete embedded port is not finished. TV codecs, Miracast and hosted Wi-Fi need compatible hardware and real-device validation.

This build has not been published as a GitHub Release. See [validation and manual test checklist](docs/VALIDATION_5.0.9.md).

## [5.0.8]
✨ Makes background Quick Send alerts reliable, adds subtle event sounds, and completes the device-profile experience.

## ✨ Highlights

- 🔔 Delivers incoming Android and Windows notifications immediately while Localist is behind other apps or minimized, without waiting for a new Flutter frame.
- 📡 Keeps Android Quick Send receiving active while Localist remains in Recents and stops it when the task is swiped away.
- 🔊 Adds default-on CC0 sound effects for requests, acceptance, cancellation, completion, and failure, with a Settings toggle.
- 🚀 Adds a first-run Windows startup choice and a matching App behavior setting.
- 👤 Opens profile and avatar customization directly when the user selects their Quick Send avatar.
- 🧭 Animates each mobile navigation label and selected icon as one unit.
- 🪟 Registers the Windows notification identity explicitly, retains taskbar attention fallback, and requests subtly rounded Windows 11 corners.

## 📦 Assets

- 🤖 Android 32-bit APK.
- 🤖 Android 64-bit APK.
- 🪟 Windows 64-bit ZIP package.

## [5.0.7]
✨ Evolves Quick Send into a profile-driven, background-ready transfer workspace with a complete received-file history.

## ✨ Highlights

- 🚀 Opens Quick Send first and adds a guided first-run device profile with a validated custom name, colorful Material avatars, or a personal photo.
- 🔔 Keeps Android receiving available during normal background use and delivers Android or Windows system notifications when Localist is behind other apps; opening a notification brings the pending request into view.
- 📥 Replaces passive incoming-request cards with a focused Accept/Decline popup, while trusted Quick Save receives remain automatic and report their arrival without interrupting the user.
- 🗂 Adds a dedicated Transfer history with received-file status, sender, date, size, errors, per-file Share/Open actions, one Open folder action, and safe history clearing.
- 🧹 Adds Clear beside live Transfers and moves the Apple browser-transfer card to the end of Quick Send.
- 🧭 Refines the three-button Android navigation with persistent labels, a selected icon, smoother motion, and accessibility-aware animation behavior.
- ⚙️ Reorganizes Settings into focused profile, Quick Send, network, appearance, behavior, and update pages with validated automatic saving.
- 🎨 Refreshes responsive Android and Windows layouts with rounder Material 3 surfaces, animated theme/color changes, stable Windows hover navigation, and a practical minimum window size.
- 🤖 Updates the Android project for API 37, AGP 9.2.1, Gradle 9.4.1, and current file-picker integration.

## 📦 Assets

- 🤖 Android 32-bit APK.
- 🤖 Android 64-bit APK.
- 🪟 Windows 64-bit ZIP package.

## [5.0.0]
✨ Reimagines Localist with a polished Windows workspace, unified navigation, and simpler Quick Send settings.

## ✨ Highlights

- 🪟 Adds a Flutter-rendered Windows title bar, native window controls, and a hover navigation rail that keeps every page stable.
- 🧭 Unifies Android navigation with a transparent, app-colored bottom treatment that preserves scrolling and touch interaction.
- 📤 Brings Quick Send status, connection addresses, receiving options, storage, and security controls together inside Settings.
- ✅ Saves valid Quick Send changes automatically and safely restores the last valid values when invalid input is discarded.
- 🔔 Shows incoming Quick Send requests outside the page through in-app, Android, and Windows notifications.
- 🔒 Repairs Windows update checks and downloads on certificate-store-sensitive systems by retrying GitHub requests through Windows `curl.exe`.

## 📦 Assets

- 🤖 Android 32-bit APK.
- 🤖 Android 64-bit APK.
- 🪟 Windows 64-bit ZIP package.
