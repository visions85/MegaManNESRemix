# usage: python3 -I frames.py <this dir> OUT.png SET [SET ...] -- every frame of MM10 sprite sets, a row per set (hex numbers)
import sys;sys.path.insert(0,sys.argv[1])
import sets as S
from PIL import Image, ImageDraw
rows=[int(a,16) for a in sys.argv[3:]];W=64
ims=[]
for s in rows:
    fr=[];i=0
    while True:
        try: im=S.frame(s,i)
        except Exception: im=None
        if im is None: break
        fr.append(im);i+=1
        if i>=40: break
    ims.append(fr)
cols=max(len(f) for f in ims) or 1
sheet=Image.new('RGB',(cols*W+30,len(rows)*(W+10)),(40,40,60));dr=ImageDraw.Draw(sheet)
for r,(s,fr) in enumerate(zip(rows,ims)):
    dr.text((2,r*(W+10)+2),'%x'%s,fill=(255,255,0))
    for c,im in enumerate(fr):
        sub=im.crop((32,32,96,96)); sheet.paste(sub,(30+c*W,r*(W+10)+8),sub); dr.text((30+c*W,r*(W+10)),str(c),fill=(150,150,150))
sheet=sheet.resize((sheet.width*2,sheet.height*2),Image.NEAREST); sheet.save(sys.argv[2])
