"""Build the native sprite bank from exported timeline layers and UI states.
Inputs: recorded UI frames at logical 978x550, FFDec images, sprites, frames."""
from pathlib import Path
from PIL import Image,ImageDraw
import struct,sys
ref,images,sprites,frames,extra=map(Path,sys.argv[1:6])
out=open('assets/ui.bin','wb')
def write(id,im):
 im=im.convert('RGBA')
 out.write(struct.pack('<III',id,*im.size));out.write(im.tobytes())
def frame(n):return Image.open(ref/f'full{n}.png').convert('RGBA')
def asset(n):return Image.open(next(images.glob(f'{n}.png'))).convert('RGBA')
def sprite(id,n):return Image.open(next(sprites.glob(f'DefineSprite_{id}*/{n}.png'))).convert('RGBA')
def key(im):
 im.putdata([(0,0,0,0) if c[:3] in {(245,253,253),(246,254,254),(147,213,239)} else c for c in im.getdata()])
 return im
for n,k in [(24,921),(25,240),(34,934),(44,44),(55,55),(65,65),(75,75),(85,85),(115,115),*((i,i) for i in range(105,110))]:
 im=frame(k).crop((214,0,764,550))
 # Only remove the exterior snow. The white mascot is opaque.
 old=im.copy()
 key(im)
 def layer(source,depth):
  return Image.open(Path(sys.argv[6])/f'0:{source}:{depth}.png').convert('RGBA')
 if n in (24,25,34):
  im.paste((0,0,0,0),(0,0,550,458))
  if n==34:
   panel=layer(33,287)
   im.paste(old,(0,0),panel.getchannel('A'))
  im.paste(key(old.crop((487,22,532,40))),(487,22))
 if n==75:
  clean=layer(74,274)
  im.paste(clean.crop((88,73,464,445)),(88,73))
 if n==44:
  write(440,im.crop((320,118,470,318)))
 if n in (44,55,65):
  clean=layer(43 if n==44 else 54,274)
  im.paste(clean.crop((45,83,507,319)),(45,83))
 write(n,im)


# "submit_score" and "view_scores" share the off-site message (shape 4366).
panel=layer(94,274)
panel.alpha_composite(layer(94,362))
source=frame(85).crop((214,0,764,550))
text=source.crop((134,194,408,314))
text.putdata([c if max(c[:3])<128 else (0,0,0,0) for c in text.getdata()])
panel.alpha_composite(text,(141,187))
panel.alpha_composite(key(source.crop((110,525,440,550))),(110,525))
write(95,panel)
for i in range(11,15):
 im=frame(i).crop((267,67,711,483))
 for x in range(12):
  for y in range(12):
   if x+y<10:
    for u in (x,443-x):
     for v in (y,415-y):im.putpixel((u,v),(0,0,0,0))
 write(200+i,im)
im=frame(1).crop((309,185,669,365))
for x in range(12):
 for y in range(12):
  if x+y<10:
   for u in (x,359-x):
    for v in (y,179-y):im.putpixel((u,v),(0,0,0,0))
write(201,im)
for n in [579,683,722]:write(n,asset(n))
for i in range(10):
 write(800+i,asset(342+3*i));write(810+i,asset(82+3*i))
for n in [125,135]:
 im=Image.open(frames/f'{n}.png').convert('RGBA')
 if n==125:
  im=key(im.crop((0,0,550,46)))
  im.paste((0,0,0,0),(335,12,369,46))
 else:
  im.paste((0,0,0,0),(0,0,550,408))
  im.paste((0,0,0,0),(0,408,44,550))
  im.paste((0,0,0,0),(502,408,550,550))
  im.paste((0,0,0,0),(0,539,550,550))
 write(n,im)

for n in range(1,27):
 im=Image.open(next(images.glob(f'{n}_*.png'))).convert('RGBA')
 im.putdata([(0,0,0,0) if c[1]>=248 else c for c in im.getdata()])
 write(820+n,im)

import re
for path in (images.parent/'scripts').glob('white_*.as'):
 name=path.stem[6:]
 if name.startswith('NUMBER_'):name=name[-1]
 name={'EQUALS':'=','EXCLAMATION':'!','QUESTION':'?'}.get(name,name)
 if len(name)!=1:continue
 id=int(re.search(r'symbol(\d+)',path.read_text()).group(1))-2
 write(1000+ord(name),asset(id))
for i in [375,115]:write(900+(i==115),asset(i))
out.close()
# The fifth argument is the stage export made by tools/Intro.java.
import subprocess
subprocess.run([sys.executable,'tools/pack_intro.py',str(extra)],check=True)
