"""Check one local HDMI candidate against retained C1 direct ABI providers."""
import base64
import hashlib
import json
from pathlib import Path
import subprocess
import sys

root = Path(__file__).resolve().parents[1]
binary, output = map(Path, sys.argv[1:3])
extra = sys.argv[3:]
assert extra in ([], ['--with-clip'], ['--with-resource-client'])
runtime = root / 'build/phase-2/admission-runtime-20261111'
old = json.loads((root / 'build/phase-1/abi-endurance-0.1.3.json').read_text())['firmwareLibrarySha256']
files = {}
for inventory in ['inventory.json', 'transitive-inventory.json']:
    for row in json.loads((runtime / inventory).read_text())['rows']:
        file = runtime / row['localFile']
        assert file.stat().st_size == row['bytes']
        assert hashlib.sha256(file.read_bytes()).hexdigest() == row['sha256']
        files[row['path']] = file
for name in ['libluna-service2.so.3', 'libjson-c.so.4']:
    files['/usr/lib/' + name] = root / 'build/phase-1/firmware-inspection/native-idle' / name
files['/usr/lib/libSDL2-2.0.so.0'] = root / 'build/phase-1/firmware-inspection/libSDL2-2.0.so.0'
if extra == ['--with-clip']:
    files['/usr/lib/libplayerAPIs.so.1'] = root / 'build/phase-1/firmware-inspection/libplayerAPIs.so.1'
if extra == ['--with-resource-client']:
    for name, path, digest in (
        ('libresource_mgr_client_c.so.1', 'c1-sub0-compat-20261217-001/c.elf',
         '2eda533b0a2f72191d78eb10fb7f9ce359b7a507ecb7ae617a72bbea3a16cb99'),
        ('libresource_mgr_client.so.1', 'hdmi-resource-client-evidence-20261116-001/resource-client.elf',
         '5f731199a4af70956cb186cd51f5c0d4cc82b16a92519ec0a0ea80b3eb988cd3')):
        provider = runtime.parent / path
        assert hashlib.sha256(provider.read_bytes()).hexdigest() == digest
        files['/usr/lib/' + name] = provider
for file in files.values():
    if file.name in old:
        assert hashlib.sha256(file.read_bytes()).hexdigest() == old[file.name]
checked = subprocess.run([sys.executable, str(root / 'scripts/verify-native-abi.py'), str(binary)],
    input=json.dumps({name: base64.b64encode(file.read_bytes()).decode() for name, file in files.items()}),
    text=True, capture_output=True)
assert checked.returncode == 0, checked.stdout + checked.stderr
report = {'schemaVersion': 1, 'status': 'passed_direct_executable_abi',
          'binarySha256': hashlib.sha256(binary.read_bytes()).hexdigest(),
          'binaryBytes': binary.stat().st_size,
          'deviceReference': {'model': 'LG C1', 'firmware': '03.53.45', 'sdk': '6.5.3'},
          'runtimeSha256': {name: hashlib.sha256(file.read_bytes()).hexdigest() for name, file in files.items()},
          'report': checked.stdout, 'tvExecuted': False,
          'limits': ['Direct executable providers/imports only; no full graphics closure or dlopen check',
                     'No loader execution, effective admission, picture or restoration proof']}
with (output / 'direct-abi.json').open('x') as stream:
    json.dump(report, stream, indent=2)
    stream.write('\n')
print(checked.stdout.strip())
