"""Package the web build with a content-versioned offline cache."""
import hashlib
import json
from pathlib import Path
import shutil
import sys

source = Path(__file__).parent
out = Path(sys.argv[1])
files = ['game.js', 'game.wasm', 'updates.js', 'index.html', 'manifest.webmanifest',
         'apple-touch-icon.png', 'icon-192.png', 'icon-512.png', 'maskable-512.png']
worker = (source / 'sw.js').read_text().replace('__FILES__', json.dumps(files))
revision = hashlib.sha256(worker.encode())
for name in files:
    if name not in ('game.js', 'game.wasm'):
        shutil.copyfile(source / name, out / name)
    revision.update(hashlib.sha256((out / name).read_bytes()).digest())
(out / 'sw.js').write_text(worker.replace('__REVISION__', revision.hexdigest()[:20]))
