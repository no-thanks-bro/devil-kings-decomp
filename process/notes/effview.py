# python process/notes/effview.py OUT.png EFF...   (on the host, needs Pillow; from the root of a lane)
# The effects by the numbers that emi_set() gets: in which file each one is (core.ed: always there), and for each of its parts how it is
# drawn (EFF_DRAW_...), colour, life, scale, speed, gravity, model; OUT shows the images of each part (EMI_DATA::anmNo).
# "-" as OUT: only the list. EFF = "file:0xFC4": all effects of that file.
import struct,sys
sys.path.insert(0,'process/notes')
import idview
from PIL import Image,ImageDraw
U=struct.unpack_from
EMI=range(0xFC2,0xFF0)
def effects():
    r={}
    for f in EMI:
        d=idview.g(f)
        if len(d)<16: continue
        for k in range(U('<I',d,0)[0]):
            o=U('<I',d,16+4*k)[0]
            no,fl,pn,num=U('<HHBB',d,o); L=[]
            for i in range(num):
                p=o+16+0xf0*i
                L.append(dict(spd=U('<3f',d,p),spdr=U('<3f',d,p+16),size=U('<3f',d,p+0x30),pos=U('<3f',d,p+0x40),rgba=tuple(d[p+0x60:p+0x64]),sizeSpd=U('<f',d,p+0x64)[0],life=U('<H',d,p+0x6c)[0],
                    scale=U('<f',d,p+0x70)[0],wh=U('<2f',d,p+0x78),grav=U('<f',d,p+0x88)[0],follow=d[p+0x91],posr=U('<3f',d,p+0x94),anm=U('<H',d,p+0xa0)[0],move=d[p+0xa2],
                    pat=d[p+0xa3],draw=d[p+0xa4],alpha=d[p+0xa5],link=d[p+0xa6],start=U('<H',d,p+0xaa)[0],inter=d[p+0xac],setn=d[p+0xad],emit=d[p+0xae]+U('<H',d,p+0xdc)[0],mdl=d[p+0xaf]))
            r.setdefault(no,[]).append((f,fl,pn,L))
    return r
class Tex:
    """The textures of the effects (core.t32) and their animations (core.am)."""
    def __init__(s):
        d=s.d=idview.g(5422); n=U('<I',d,0)[0]; s.T=[U('<4I2Q',d,0x18+32*i) for i in range(n)]
        img=0x210; w,h=64,1856; raw=d[img+80:img+80+w*h*4]; m=s.m=bytearray(w*h*4)
        for y in range(h):
            for x in range(w):
                a=y//32*8192+idview.B32[y%32//8*8+x//8]*256+y%8//2*64+idview.C32[y%2*8+x%8]*4; q=(y*w+x)*4; m[a:a+4]=raw[q:q+4]
        s.clut=[]
        o=0x74610
        while o<len(d): s.clut.append(d[o+80:o+80+1024]); o+=0x480
        a=idview.g(5423); s.A={}; clut=page=old=0
        for i in range(U('<H',a,0)[0]):
            lo,hi,no=U('<3H',a,4+6*i); o=lo|hi<<16; fl,cn,pn,tn=U('<HBBB',a,o)
            if tn!=old:
                old=tn
                if page: page=0; clut+=1
            pats=[U('<4f',a,o+16+16*k) for k in range(pn)]
            s.A[no]=(tn,clut,None if fl&4 else page,pats,fl)
            if fl&4: clut+=cn
            else:
                page+=cn
                if page>>2: page-=4; clut+=1
    def image(s,no,k=0,sub=0):
        if no not in s.A: return None
        tn,cl,page,P,fl=s.A[no]; sub=sub or 0; t0=s.T[tn][4]; base=(t0&0x3fff)*256; m=s.m; c8=page is None
        k=min(k,len(P)-1); x0,y0,x1,y1=[round(v*256) for v in P[k]]
        if x1<=x0 or y1<=y0: return None
        pal=s.clut[cl+(sub if c8 else 0)]; im=Image.new('RGBA',(x1-x0,y1-y0))
        for y in range(max(0,y0),min(256,y1)):
            for x in range(max(0,x0),min(256,x1)):
                if c8:
                    v=m[base+(y//64*2+x//128)*8192+idview.B32[y%64//16*8+x%128//16]*256+idview.C8[y%16][x%16]]; j=(v&~0x18)|(v&8)<<1|(v&16)>>1
                else:
                    a=(y//128*2+x//128)*16384+idview.B4[y%128//16*4+x%128//32]*512+idview.C4[y%16][x%32]; v=(m[base+(a>>1)]>>4*(a&1))&15
                    j=((page+sub)>>1)*128+((page+sub)&1)*8+(v&7)+(v&8)*2
                e=pal[j*4:j*4+4]; im.putpixel((x-x0,y-y0),(e[0],e[1],e[2],min(255,e[3]*2)))
        return im
def main(out,args):
    E=effects(); nos=[]
    for a in args:
        if a.startswith('file:'): nos+=[n for n in sorted(E) if any(f==int(a[5:],0) for f,*_ in E[n])]
        else: nos.append(int(a,0))
    cells=[]
    for n in nos:
        if n not in E: print('%#x: in no file'%n); continue
        for f,fl,pn,L in E[n]:
            print('%#x: file %#x, flag %d, joint %d'%(n,f,fl,pn))
            for i,e in enumerate(L):
                r=lambda v:'('+' '.join('%g'%round(x,2) for x in v)+')'
                print('   %d draw %d anm %d pat %d rgba %s life %d follow %d scale %g wh %s grow %g spd %s +- %s grav %g pos %s +- %s start %d every %d x%d for %d mdl %d alpha %d size %s move %d'%(i,e['draw'],e['anm'],e['pat'],e['rgba'],e['life'],e['follow'],e['scale'],
                    r(e['wh']),round(e['sizeSpd'],3),r(e['spd']),r(e['spdr']),round(e['grav'],3),r(e['pos']),r(e['posr']),e['start'],e['inter'],e['setn'],e['emit'],e['mdl'],e['alpha'],r(e['size']),e['move']))
                cells.append((n,i,e))
    if out=='-': return
    T=Tex(); W=130; cols=10; S=Image.new('RGB',(cols*W,(len(cells)+cols-1)//cols*W),(60,60,60)); D=ImageDraw.Draw(S)
    for q,(n,i,e) in enumerate(cells):
        X,Y=q%cols*W,q//cols*W; im=T.image(e['anm'],e['pat'],e['link']&7)
        if im:
            im.thumbnail((W-6,W-18)); im=im.resize((im.width*2,im.height*2)) if max(im.size)<50 else im; S.paste(im,(X+3,Y+14),im)
        D.text((X+2,Y+1),'%x.%d a%d d%d'%(n,i,e['anm'],e['draw']),fill=(255,255,0)); D.rectangle((X,Y,X+W-1,Y+W-1),outline=(0,0,0))
    S.save(out)
if __name__=='__main__': main(sys.argv[1],sys.argv[2:])
