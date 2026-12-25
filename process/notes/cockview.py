# python process/notes/cockview.py OUT.png PART [PLAYER ROOM]   (on the host, needs Pillow; from the root of a lane)
# The images of a part of the battle's display as poly[] has them after loadCockpit() (PARTS_... of cCockpit.cpp; 13 = cCockpit_GetItem),
# drawn with their textures; prints place, priority, kind, colour and texture of each. PART "tex": all its textures with their numbers.
import struct,sys
sys.path.insert(0,'process/notes')
import idview
from PIL import Image,ImageDraw
U=struct.unpack_from
NO=[13,0,1,16,17,3,14,18,2,15,4,19,20,21,26,24,25,27,28,29,30,31,22,23,5,6,33,7,34]
def pack(i):
    d=idview.g(i); n,o=U('<II',d,4); return [d[a:a+s] for a,s in (U('<II',d,o+8*k) for k in range(n))]
def textures(pl=0,room=0):
    T=dict(zip(NO,pack(47))); P=pack(48+pl); R=pack(64+room)
    for k,d in zip((8,9),(P[0],P[-1])): T[k]=d
    for k,d in zip((10,11,12,32),R): T[k]=d
    r={}
    for k,d in T.items():
        try: r[k]=idview.tex(d)
        except Exception as e: print('texture',k,repr(e))
    return r
def polys(no):
    d=idview.g(284); num,ws,_,po,wo=U('<HHIII',d,16+16*no)
    for i in range(num):
        o=po+0x90*i; kind=d[o+0x2c]
        yield i,U('<4f',d,o),U('<3f',d,o+16)[2],U('<iIi',d,o+0x20),kind,U('<4f',d,o+0x30),U('<4fI',d,o+0x40) if kind==3 else U('<4fI',d,o+0x70) if kind==4 else None
if __name__=='__main__':
    out,no=sys.argv[1:3]; pl,room=([int(x,0) for x in sys.argv[3:5]]+[0,0])[:2]; T=textures(pl,room); L=[]
    if no=='tex': L=[(k,(0,0,T[k].width,T[k].height),0,(0,0,0),3,(128,)*4,(0,0,1,1,k)) for k in sorted(T)]
    else: L=list(polys(int(no,0)))
    W=170; H=190; S=Image.new('RGB',(8*W,(len(L)+7)//8*H),(70,90,70)); D=ImageDraw.Draw(S)
    for q,(i,x,rot,(pri,center,blend),kind,rgba,ft) in enumerate(L):
        X,Y=q%8*W,q//8*H
        if no!='tex': print(i,'xywh',[round(v,1) for v in x],'rot',round(rot,2),'pri',pri,'center',center,'blend',blend,'kind',kind,'rgba',[round(v) for v in rgba],'tex',ft and (ft[4],[round(v,3) for v in ft[:4]]))
        if ft and ft[4] in T:
            t=T[ft[4]]; b=[round(ft[0]*t.width),round(ft[1]*t.height),round(ft[2]*t.width),round(ft[3]*t.height)]
            if b[2]>b[0] and b[3]>b[1]:
                c=t.crop(b); c.thumbnail((W-6,H-20)); S.paste(c,(X+3,Y+14),c)
        D.text((X+2,Y+1),'%d t%s'%(i,ft and ft[4]),fill=(255,255,0)); D.rectangle((X,Y,X+W-1,Y+H-1),outline=(0,0,0))
    S.save(out)
