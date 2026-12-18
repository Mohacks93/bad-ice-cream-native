import re,sys,zlib,struct,xml.etree.ElementTree as ET
from pathlib import Path
from PIL import Image
root=Path(sys.argv[1])
scripts=root/'scripts'
game=scripts/'com/nitrome/badicecream'
raw=zlib.decompress(Path('Bad-Ice-Cream.swf').read_bytes()[8:])
def u(s):return int.from_bytes(s[:2],'little')
def tags(s,p):
 while p<len(s):
  h=u(s[p:p+2]);p+=2;n=h&63
  if n==63:n=int.from_bytes(s[p:p+4],'little');p+=4
  yield h>>6,s[p:p+n];p+=n
sprites={};shapes={}
for t,b in tags(raw,4+(5+4*(raw[0]>>3)+7)//8):
 if t==39:sprites[u(b)]=b[4:]
 if t in (2,22,32,83):
  p=2+(5+4*(b[2]>>3)+7)//8
  if t==83:p+=1+(5+4*(b[p]>>3)+7)//8
  if b[p:p+4]==b'\x02\x43\xff\xff':shapes[u(b)]=u(b[p+12:])
  if b[p:p+1]==b'\1' and b[p+1] in range(64,68):shapes[u(b)]=u(b[p+2:])
def frames(i):
 a=[];label='';child=0
 for t,b in tags(sprites.get(i,b''),0):
  if t==43:label=b.split(b'\0')[0].decode()
  if t in (26,70) and b[0]&2:child=u(b[3+(t==70):])
  if t==1:a.append((label,child))
 return a
def pic(i):
 for _ in range(8):
  if i not in sprites:return shapes.get(i,i)
  i=frames(i)[0][1]
 return 0
def symbol(f):return int(re.search(r'symbol(\d+)',f.read_text()).group(1))
if __name__=='__main__' and len(sys.argv)>2:
 for i in map(int,sys.argv[2:]):
  print(i,[(l,c,pic(c)) for l,c in dict.fromkeys(frames(i))][:30])
 sys.exit()
imgs={int(f.stem.split('_')[0]):f for f in (root/'images').glob('*.png')}
atlas=Image.new('RGBA',(1024,2048)); rect={};x=y=row=0
def add(i):
 global x,y,row
 if i not in imgs:return 0
 if i in rect:return i
 a=Image.open(imgs[i]).convert('RGBA');w,h=a.size
 if x+w>1024:y+=row;x=row=0
 assert y+h<=2048
 atlas.paste(a,(x,y));rect[i]=(x,y,w,h);row=max(row,h);x+=w
 return i
out=open('data.h','w')
def array(name,seq):print('const int '+name+'[] = {'+','.join(map(str,seq))+'};',file=out)
tiles=eval(re.search(r'tileTypes:Array = (.*?);',(game/'TileGrid.as').read_text()).group(1),{'__builtins__':{}})
art=[0]*100
for n,name in enumerate(tiles,32):
 if n<34 or n==96:continue
 art[n]=add(pic(symbol(scripts/(name+'.as'))))
 if not art[n]:print('missing',name)
for n,i in enumerate([1085,1060,1035,1010,803,952,927,838,902,985],3):art[n]=add(pic(i))
for n,i in enumerate([1799,1799,1823,1845,1867,1790,1781,3412],24):art[n]=add(i)
array('art',art)
for i in [10,21,1876,1878,1880,1882,1884,1886,1888,1890,1892,1894,1896,1898,1900,1902,1904,1906,3416,3428,3430,3432,3434,3436,3438,4834,4836,4838,4840]:add(i)
glyph=[0]*128
for c,i in zip('0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ.,!?-/',[*range(372,402,3),402,405,411,417,420,429,435,438,441,444,447,450,453,456,459,462,465,471,474,483,486,489,492,495,498,501,480,414,426,468,423,432]):
 glyph[ord(c)]=add(i+60)
array('font',glyph)
lengths=[]
print('const int anim[][8][120]={',file=out)
for s in [4038,4271,3807,2516,2297,2228,2163,2963,3157,2659,3391,2096,2451,1780]:
 d=dict(frames(s));print('{',file=out)
 for action in ['Walk','Stand']:
  for direction in ['Right','Down','Left','Up']:
   v=d.get(direction+action,d.get(direction+'Walk',d.get('Walk0'+direction)))
   seq=[add(pic(c)) for l,c in frames(v) if pic(c) in imgs] or [add(pic(v))]
   assert all(seq) and len(seq)<=120,(s,v)
   lengths.append(len(seq))
   print('{'+','.join(str(seq[j%len(seq)]) for j in range(len(seq)))+'},',file=out)
 print('},',file=out)
print('};',file=out)
array("duration",lengths)
def track(sprite,depth):
 result=[];child=0
 for t,b in tags(sprites[sprite],0):
  if t in (26,70) and b[0]&2 and u(b[1+(t==70):])==depth:child=u(b[3+(t==70):])
  if t==1:result.append(add(pic(child)))
 return result
print('const int shots[][4][12]={',file=out)
for s in [4038,4271,3807]:
 print('{',file=out)
 for direction in ['Right','Down','Left','Up']:
  seq=track(dict(frames(s))[direction+'Shoot'],2 if direction=='Up' else 1)
  assert len(seq)==12 and all(seq)
  print('{'+','.join(map(str,seq))+'},',file=out)
 print('},',file=out)
print('};',file=out)
for s in [4038,4271,3807]:
 array('dead'+str(s),track(dict(frames(s))['Die'],1))
 array('won'+str(s),track(dict(frames(s))['Win'],1))
print('void initRects(){',file=out)
for i,r in rect.items():print('src[%s]={%d,%d,%d,%d};'%(i,*r),file=out)
print('}',file=out)
Path('Windows/atlas.rgba').write_bytes(atlas.crop((0,0,1024,y+row)).tobytes())
print('const Level levels[]={',file=out)
maps=re.findall(r'xml\[(\d+)\] = (<level .*?</level>)',(game/'LevelXML.as').read_text())
assert len(maps)==40
for k,(idx,s) in enumerate(maps,1):
 a=ET.fromstring(s);w,h=map(int,[a.get('w'),a.get('h')]);t=[]
 for pair in a.findtext('t').split(','):
  v,*r=map(int,pair.split(':'));t.extend([v]*(r or [1])[0])
 items=a.findtext('i').split('|')
 assert len(t)==w*h and int(idx)==k
 print('{%d,%d,{'%(w,h)+','.join(map(str,t))+'},{'+','.join('{'+o+'}' for o in items)+'}},',file=out)
print('};',file=out)
print(art, len(rect),y+row)
