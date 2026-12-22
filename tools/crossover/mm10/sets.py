# usage: python3 -I sets.py <this dir> OUT.png [FIRST LAST] -- MM10's sprite sets (obj_dat.bin / obj_fnt.bin): each set's first frames, labelled
import sys,os;sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
from mm10lib import *
from PIL import Image, ImageDraw
D=arc(R+'game/02_0000000d/obj_dat.bin');F=arc(R+'game/02_0000000d/obj_fnt.bin')
def pal(f):
    nt=struct.unpack('>H',f[4:6])[0]*8; p=f[20+nt:20+nt+32]
    return [((v>>11)*255//31,(v>>6&31)*255//31,(v>>1&31)*255//31) for v in struct.unpack('>16H',p)] if len(p)==32 else [(i*16,)*3 for i in range(16)]
def frame(i,fi,C=128):
    d,f=D[i],F[i]
    if len(d)<12 or len(f)<20:return None
    lo,mo=struct.unpack('>II',d[:8]);L=d[4+lo:]
    nt=struct.unpack('>H',f[4:6])[0]*8;T=f[20:20+nt];P=pal(f)
    nfr=struct.unpack('>H',L[:2])[0]//4
    if fi>=nfr:return None
    off,n=struct.unpack('>HB',L[fi*4:fi*4+3]);im=Image.new('RGBA',(C,C),(0,0,0,0))
    for k in range(n):
        tile,size,attr,x,y=struct.unpack('>HBBbb',L[off+k*6:off+k*6+6])
        w,h=8<<(size>>3&3),8<<(size&3)
        for ty in range(h//8):
            for tx in range(w//8):
                t=tile+ty*(w//8)+tx
                for py in range(8):
                    for px in range(8):
                        b=T[t*32+py*4+px//2] if t*32+32<=len(T) else 0
                        c=(b&15) if px%2==0 else b>>4
                        if not c:continue
                        X=tx*8+px;Y=ty*8+py
                        if size&0x80:X=w-1-X
                        if size&0x40:Y=h-1-Y
                        xx,yy=C//2+x+X,C//2+y+Y
                        if 0<=xx<C and 0<=yy<C: im.putpixel((xx,yy),P[c]+(255,))
    return im
if __name__=="__main__":
    a=int(sys.argv[3],16) if len(sys.argv)>3 else 0;b=int(sys.argv[4],16) if len(sys.argv)>4 else len(D)-1
    n=b-a+1;cols=12;sheet=Image.new('RGB',(cols*96,((n+cols-1)//cols)*110),(40,40,60));dr=ImageDraw.Draw(sheet)
    for j,i in enumerate(range(a,b+1)):
        try: im=frame(i,0)
        except Exception: im=None
        X,Y=(j%cols)*96,(j//cols)*110
        if im: sheet.paste(im.crop((16,16,112,112)),(X,Y+12),im.crop((16,16,112,112)))
        dr.text((X+2,Y),'%x'%i,fill=(255,255,0))
    sheet.save(sys.argv[2])
