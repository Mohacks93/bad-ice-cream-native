"""Export the supplied timeline without the animated chocolate curtain."""
from pathlib import Path
import zlib,struct,sys
swf=Path('Bad-Ice-Cream.swf').read_bytes()
raw=zlib.decompress(swf[8:])
p=4+(5+4*(raw[0]>>3)+7)//8
res=bytearray(raw[:p])
while p<len(raw):
 start=p
 word=struct.unpack_from('<H',raw,p)[0];p+=2
 t,n=word>>6,word&63
 if n==63:n=struct.unpack_from('<I',raw,p)[0];p+=4
 off=p+(t==26)+2*(t==70)
 p+=n
 if t in (26,28,70) and struct.unpack_from('<H',raw,off)[0]in (798,800,805):continue
 if t in (26,70) and raw[p-n]&2 and struct.unpack_from("<H",raw,off+2)[0] in (418,5304):continue
 res.extend(raw[start:p])
Path(sys.argv[1]).write_bytes(b'FWS'+swf[3:4]+struct.pack('<I',len(res)+8)+res)
