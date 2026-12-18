"""Decode the packed bank and check each registered RGBA frame against Bake's SWF export."""
from pathlib import Path
import re
import struct
import sys
import numpy as np
from PIL import Image

root = Path(__file__).resolve().parents[1]
source = Path(sys.argv[1])
index = (root / 'motion_ids.h').read_text()

def records(name):
    body = index.split(name + '[]={', 1)[1].split('};', 1)[0]
    return [tuple(map(int, row.split(','))) for row in re.findall(r'\{([\d,-]+)\}', body)]

regions = records('regions')
clips = {key: (first, length) for key, first, length in records('clips')}
pages = []
with (root / 'assets/motion.bin').open('rb') as stream:
    while header := stream.read(8):
        height, count = struct.unpack('<II', header)
        lengths, values = np.fromfile(stream, '<u4', count*2).reshape(-1, 2).T
        pages.append(np.repeat(values, lengths).reshape(height, 2048))

checked = deaths = 0
for row in (source / 'clips').read_text().splitlines():
    name, label, count, ox, oy = row.split()
    symbol, frame = map(int, name.split('_'))
    first, length = clips.pop(symbol*256 + frame)
    assert length == int(count) and first == checked, name
    for tick in range(length):
        path = source / f'{name}_{tick}.png'
        with Image.open(path) as image:
            reference = np.asarray(image.convert('RGBA')).view('<u4')[:, :, 0]
        sheet, x, y, w, h, left, top, scale = regions[first + tick]
        patch = pages[sheet][y:y+h, x:x+w]
        left -= int(ox)
        top -= int(oy)
        actual = np.zeros_like(reference)
        actual[top:top+h*scale, left:left+w*scale] = patch.repeat(scale, 0).repeat(scale, 1)
        if not np.array_equal(actual, reference):
            raise ValueError(f'{path}: {np.count_nonzero(actual != reference)} different pixels')
        if label == 'Die':
            deaths += 1
            # From frame 11 the only visible layer must be the body (depth 3).
            if tick >= 10:
                assert not actual[:, :102].any() and not actual[:, 154:].any(), path
        checked += 1
assert not clips and checked == len(regions) and deaths == 360
print(f'OK: {checked} RGBA frames with registration, including {deaths} death frames')
