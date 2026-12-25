"""Vendor the exact-board GFX sources at an immutable Waveshare revision."""
import concurrent.futures
import hashlib
import json
from pathlib import Path
import urllib.request

ROOT = Path(__file__).resolve().parents[1]
SHA = 'e4344e70c2fa78a13e8a06566507f1ba8af6672a'
REPO = 'waveshareteam/ESP32-S3-Touch-AMOLED-1.75'
PREFIX = 'examples/arduino/libraries/GFX_Library_for_Arduino/'

def fetch(path):
    url = f'https://raw.githubusercontent.com/{REPO}/{SHA}/{path}'
    return urllib.request.urlopen(url, timeout=60).read()

tree = json.load(urllib.request.urlopen(
    f'https://api.github.com/repos/{REPO}/git/trees/{SHA}?recursive=1', timeout=60))
if tree.get('truncated'):
    raise RuntimeError('Incomplete GitHub file tree')
jobs = []
for entry in tree['tree']:
    path = entry['path']
    if entry['type'] == 'blob' and path.startswith(PREFIX):
        relative = path[len(PREFIX):]
        if relative.startswith('src/') or '/' not in relative:
            jobs.append((path, 'lib/WaveshareGFX/' + relative))
for source, target in [
    ('examples/arduino/01_HelloWorld/01_HelloWorld.ino', 'reference/waveshare/01_HelloWorld.ino'),
    ('examples/arduino/libraries/Mylibrary/pin_config.h', 'include/pin_config.h'),
    ('examples/arduino/10_Touch_CST9217/10_Touch_CST9217.ino', 'reference/waveshare/10_Touch_CST9217.ino'),
    ('examples/arduino/libraries/SensorLib/library.properties', 'reference/waveshare/SensorLib.properties'),
    ('HARDWARE_REFERENCE.md', 'reference/waveshare/HARDWARE_REFERENCE.md'),
    ('LICENSE', 'reference/waveshare/LICENSE'),
]:
    jobs.append((source, target))

def download(job):
    source, destination = job
    data = fetch(source)
    target = ROOT / destination
    target.parent.mkdir(parents=True, exist_ok=True)
    target.write_bytes(data)
    return {'source': source, 'local': destination, 'sha256': hashlib.sha256(data).hexdigest()}

with concurrent.futures.ThreadPoolExecutor(max_workers=8) as pool:
    files = list(pool.map(download, jobs))
manifest = {'repository': REPO, 'commit': SHA, 'files': sorted(files, key=lambda f: f['local'])}
(ROOT / 'reference/waveshare/manifest.json').write_text(json.dumps(manifest, indent=2) + '\n')
print(f'Downloaded {len(files)} pinned source files; manifest saved.', flush=True)
