"""Build just the December reading copy with the project's existing styles.
Usage: uv run --no-project --with Markdown python tools/december/notes.py
"""
from pathlib import Path
from html import unescape
from urllib.parse import unquote, urlsplit
import re
import sys

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import reading
from pack import IDS

reading.pages.append(('docs/December-assets', 'December models', 'Model workshop'))
dest=reading.write_page(len(reading.pages)-1)
links=re.findall(r'(?:href|src)="([^"]+)"',dest.read_text())
for ref in links:
    parsed=urlsplit(unescape(ref))
    if parsed.scheme or parsed.netloc:
        continue
    target=(dest.parent/unquote(parsed.path)).resolve() if parsed.path else dest
    if not target.exists():
        raise ValueError(f'Missing {ref}')
    if parsed.fragment and target.suffix=='.html':
        if target.parent.name=='december' and target.name=='index.html':
            if parsed.fragment not in IDS:
                raise ValueError(f'Unknown 3D view {ref}')
        elif f'id="{parsed.fragment}"' not in target.read_text():
            raise ValueError(f'Unknown heading {ref}')
print(f'Wrote {dest.name}. Checked {len(links)} links and images.')
