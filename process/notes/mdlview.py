# python process/notes/mdlview.py OUT.png MODEL,TEXTURE [MODEL,TEXTURE ...]   (on the host, needs Pillow and numpy; from the root of a lane)
# Draws models of the disc from the front and from the side: the numbers mdbNo,t32No as in the tables Pl.._wep_data_tbl of cEmCtrl.cpp.
# Prints the joints. The models of characters and soldiers are only in the packs from 0x1593 on (MDB_PACK in cObjLoad.cpp):
# a file that is empty by itself, a weapon of an enemy for example, is looked for there.
import sys,struct
sys.path.insert(0,'process/notes')
import idview
from PIL import Image,ImageDraw
import numpy as np
U=struct.unpack_from
def pack(no):
    d=idview.g(no)
    if d: return d
    for r in range(20):
        for k in (0,2):
            d=idview.g(0x1593+3*r+k)
            if not d: continue
            for a in ([4] if k==0 else [4,12]):
                off,num=U('<II',d,a)
                for i in range(num):
                    f,o,s=U('<3I',d,off+12*i)
                    if f==no: return d[o:o+s]
    raise SystemExit('no data for '+hex(no))
def info(no,v=1):
    d=pack(no); 
    _,p,pn,sn,_,comb,fl,mt,me=U('<IIHHHHiII',d,0)
    print(hex(no),len(d),'parts',pn,'strips',sn,'comb',comb,'flag',hex(fl),'mesh',hex(me))
    P=[];W=[]
    for i in range(pn):
        x,y,z,par=U('<3fi',d,p+16*i); P.append(par)
        w=(x,y,z) if par<0 else tuple(a+b for a,b in zip(W[par],(x,y,z))); W.append(w)
        if v: print('  part',i,'par',par,[round(a,2) for a in (x,y,z)],'world',[round(a,2) for a in w])
    if comb: return d,W,[]
    S=[]
    for i in range(sn):
        o=U('<I',d,0x20+4*i)[0]
        ve,no_,st,co,we,vn,tx,rm=U('<5IHBB',d,o); S.append((o,ve,no_,st,co,we,vn,tx,rm))
        vs=[U('<4f',d,o+ve+16*k) for k in range(vn)]
        if v: print('  strip',i,'n',vn,'tex',tx,'min',[round(min(a[k] for a in vs),1) for k in range(3)],'max',[round(max(a[k] for a in vs),1) for k in range(3)])
    return d,W,S
def draw(no,t32,out,size=340,labels=True):
    d,W,S=info(no,0)
    try: T=idview.tex(pack(t32)); T=np.array(T.convert('RGBA'))
    except Exception as e: print('tex',repr(e)); T=None
    tris=[]
    allv=[]
    for (o,ve,n_,st,co,we,vn,tx,rm) in S:
        V=[U('<4f',d,o+ve+16*k) for k in range(vn)]; N=[U('<4f',d,o+n_+16*k) for k in range(vn)]; X=[U('<4f',d,o+st+16*k) for k in range(vn)]
        allv+=[v[:3] for v in V]
        for k in range(2,vn):
            if struct.unpack('<I',struct.pack('<f',V[k][3]))[0]&0x8000 or X[k][3]!=X[k][3]: continue
            tris.append(((V[k-2],V[k-1],V[k]),(X[k-2],X[k-1],X[k]),N[k]))
    A=np.array(allv); lo=A.min(0); hi=A.max(0); c=(lo+hi)/2; s=(size-30)/max(hi-lo)
    im=Image.new('RGB',(size*2,size),(60,90,120)); 
    for view in (0,1):
        zb=np.full((size,size),-1e9); buf=np.zeros((size,size,3),np.uint8)+np.array([60,90,120],np.uint8)
        for P,X,N in tris:
            q=[((-(p[0]-c[0]) if view==0 else (p[2]-c[2]))*s+size/2, size/2-(p[1]-c[1])*s, (p[2] if view==0 else p[0])) for p in P]
            x0=max(0,int(min(a[0] for a in q)));x1=min(size-1,int(max(a[0] for a in q))+1);y0=max(0,int(min(a[1] for a in q)));y1=min(size-1,int(max(a[1] for a in q))+1)
            D=(q[1][0]-q[0][0])*(q[2][1]-q[0][1])-(q[2][0]-q[0][0])*(q[1][1]-q[0][1])
            if abs(D)<1e-6 or (x1-x0)>size: continue
            yy,xx=np.mgrid[y0:y1+1,x0:x1+1]
            b=((xx-q[0][0])*(q[2][1]-q[0][1])-(q[2][0]-q[0][0])*(yy-q[0][1]))/D; g_=((q[1][0]-q[0][0])*(yy-q[0][1])-(xx-q[0][0])*(q[1][1]-q[0][1]))/D; a=1-b-g_
            m=(a>=-.01)&(b>=-.01)&(g_>=-.01); z=a*q[0][2]+b*q[1][2]+g_*q[2][2]
            m&=z>zb[y0:y1+1,x0:x1+1]
            if T is not None:
                u=(a*X[0][0]+b*X[1][0]+g_*X[2][0]); v=(a*X[0][1]+b*X[1][1]+g_*X[2][1])
                uu=(np.nan_to_num(u)*T.shape[1]).astype(int)%T.shape[1]; vv=(np.nan_to_num(v)*T.shape[0]).astype(int)%T.shape[0]
                C=T[vv,uu]; m&=C[...,3]>40; C=C[...,:3]
            else: C=np.zeros(m.shape+(3,),np.uint8)+int(abs(N[2])*200)%256
            zb[y0:y1+1,x0:x1+1][m]=z[m]; buf[y0:y1+1,x0:x1+1][m]=C[m]
        im.paste(Image.fromarray(buf.astype(np.uint8)),(view*size,0))
    ImageDraw.Draw(im).text((3,3),'%s front(+z) / side'%no,fill=(255,255,0))
    return im
if __name__=='__main__':
    L=[tuple(int(x,0) for x in a.split(',')) for a in sys.argv[2:]]
    ims=[draw(a,b,'') for a,b in L]
    S=Image.new('RGB',(1360,340*((len(ims)+1)//2)))
    for i,m in enumerate(ims): S.paste(m,(i%2*680,i//2*340))
    S.save(sys.argv[1])
