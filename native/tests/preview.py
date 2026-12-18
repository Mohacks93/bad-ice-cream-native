"""Lossless preview of SDL replay frames. Run at the repository root."""
from pathlib import Path
from PIL import Image
import sys
root=Path(sys.argv[1])
output=Path(sys.argv[2])
output.mkdir(parents=True,exist_ok=True)
for name,length in [('title',60),('choice',75),('play',185),('death',150),('restart',49)]:
 frames=[Image.open(root/f'{name}-{i}.bmp').convert('RGB') for i in range(length)]
 durations=[round(1000*(i+1)/30)-round(1000*i/30) for i in range(length)]
 frames[0].save(output/(name+'.webp'),save_all=True,append_images=frames[1:],loop=0,duration=durations,lossless=True,method=3)
 print(name,length)
