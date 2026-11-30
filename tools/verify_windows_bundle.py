"""Release packaging invariants, including native IPC executable-pair trust."""
from pathlib import Path
import hashlib
import re
import struct
import sys

root = Path(__file__).resolve().parent.parent
bundle = Path(sys.argv[1]) if len(sys.argv) > 1 else root / 'build/windows/x64/runner/Release'
spec = (root/'pubspec.yaml').read_text(encoding='utf-8')
version,build = re.search(r'^version:\s*(\d+\.\d+\.\d+)\+(\d+)',spec,re.M).groups()
app,helper = bundle/'Localist.exe',bundle/'LocalistRemote.exe'
assert 'LocalistCaptureReceiverQA'.encode('utf-16-le') not in app.read_bytes(), 'Never package an isolated capture QA host'
assert hashlib.sha256(app.read_bytes()).digest() == hashlib.sha256(helper.read_bytes()).digest(), \
    'Localist.exe and LocalistRemote.exe must be byte-identical for authenticated native IPC'
for arch in (32,64):
    for slot in range(4):
        suffix = f'-{slot+1}' if slot else ''
        camera = bundle/f'LocalistCamera{arch}{suffix}-{version}.{build}.dll'
        assert camera.is_file() and camera.stat().st_size > 10000, f'Missing camera: {camera.name}'
for relative in ('flutter_windows.dll','flutter_webrtc_plugin.dll','libwebrtc.dll',
                 'librustdesk.dll','LocalistUpdater.exe','data/app.so',
                 'data/flutter_assets/assets/live_capture.html'):
    assert (bundle/relative).is_file(), f'Missing bundle file: {relative}'

for name in ('msvcp140.dll', 'vcruntime140.dll', 'vcruntime140_1.dll'):
    path = bundle / name
    assert path.is_file(), f'Missing Microsoft Visual C++ runtime: {name}'
    with path.open('rb') as library:
        assert library.read(2) == b'MZ', f'Invalid PE file: {name}'
        library.seek(0x3c)
        pe_offset, = struct.unpack('<I', library.read(4))
        library.seek(pe_offset)
        assert library.read(6) == b'PE\0\0\x64\x86', f'Expected x64 runtime: {name}'
print(f'Verified Windows {version}+{build}: IPC pair, eight camera modules and x64 runtime assets.')
