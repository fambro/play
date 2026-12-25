"""Check the installable bundle without installing any browser dependencies."""
import json
from pathlib import Path
import struct
import subprocess
import sys
import tempfile

root = Path(__file__).resolve().parents[1]
with tempfile.TemporaryDirectory() as tmp:
    out = Path(tmp)
    (out / 'game.js').write_text('/* test */')
    (out / 'game.wasm').write_bytes(b'wasm')

    def package():
        subprocess.run([sys.executable, root / 'web/package.py', out], check=True)
        return (out / 'sw.js').read_text()

    worker = package()
    assert worker == package()
    assert '<script src="updates.js">' in (out / 'index.html').read_text()
    assert (out / 'updates.js').read_bytes() == (root / 'web/updates.js').read_bytes()
    assert '__REVISION__' not in worker and '__FILES__' not in worker
    manifest = json.loads((out / 'manifest.webmanifest').read_text())
    assert manifest['scope'] == manifest['start_url'] == manifest['id'] == './'
    assert manifest['display'] == 'standalone'
    icons = manifest['icons']
    assert {'192x192', '512x512'} <= {i['sizes'] for i in icons if i.get('purpose','any') == 'any'}
    assert any(i.get('purpose') == 'maskable' for i in icons)
    for icon in icons + [{'src':'apple-touch-icon.png', 'sizes':'180x180'}]:
        data = (out / icon['src']).read_bytes()
        assert data[:8] == b'\x89PNG\r\n\x1a\n'
        assert '%dx%d' % struct.unpack('>II', data[16:24]) == icon['sizes']
    for asset in out.iterdir():
        if asset.name != 'sw.js':
            assert json.dumps(asset.name) in worker
    (out / 'game.wasm').write_bytes(b'new build')
    assert worker != package()
    print('OK: PWA manifest, icons, offline assets and cache revision')
