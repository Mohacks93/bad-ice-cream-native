"""Compare SDL's composited intro to all 256 original stage frames."""
from pathlib import Path
import sys
import numpy as np
from PIL import Image

source, replay = map(Path,sys.argv[1:])
def rgb(name):
    with Image.open(replay/f'{name}.bmp') as im:
        return np.asarray(im.convert('RGB'))
credit = Image.open(source/'credit.png').convert('RGBA')
peak = count = 0
for i in range(256):
    reference = Image.new('RGBA',(550,550),(246,254,254,255))
    with Image.open(source/f'source-{i}.png') as layer:
        reference.alpha_composite(layer.convert('RGBA'))
    reference.alpha_composite(credit)
    diff = np.abs(rgb(i)[:,214:764].astype('int16') - np.asarray(reference.convert('RGB')))
    peak = max(peak,int(diff.max()))
    count += int(not diff.any())
print(f'256 reference frames, {count} pixel-exact, maximum channel error {peak}/255')
assert peak <= 4
assert len({rgb(f'motion-{i}').tobytes() for i in range(8)})==8
for w,h in ((1920,1080),(3072,1920),(3440,1440)):
    shot = rgb(f'screen-{w}')
    assert shot.shape==(h,w,3)
    assert not np.all(shot==(255,0,255),axis=2).any(),w
    # Compare horizontal centre of the bottom credit to centre of the output.
    _,xs = np.where(shot[-int(h*20/550):,:,0] < 100)
    assert abs((int(xs.min())+int(xs.max())+1)/2-w/2)<h/550+1
print('OK: 8 distinct samples during the shine, 3 aspect ratios without gaps, credit centred')
