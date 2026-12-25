# python process/notes/idview.py FILE OUT.png [ids...]   (on the host, needs Pillow; from the root of a lane)
# One sheet with all pictures of a menu file (FILE = the number that cLoadID::load() gets), each with its id;
# prints place, priority and colour of each. For names that say what a picture shows.
# The textures are those of FILE + 1, as cLoadID::settingTexManager() takes them; only the pause menu (289) never calls it: its images
# use the textures of the battle's display (cockview.py), and file 290 with other ones (in Japanese) is never loaded.
# Where a menu replaces a texture (cLoadID::loadReplaceTexture()), the one of the file is shown: another player, stage or weapon.
import os,struct,sys
from PIL import Image,ImageDraw
F=open(next(p for p in ('disc/LINKDATA/LINKDATA.AFS','../../disc/LINKDATA/LINKDATA.AFS') if os.path.exists(p)),'rb')
def g(i):
    F.seek(8+8*i); o,s=struct.unpack('<II',F.read(8)); F.seek(o); return F.read(s)
B32=[0,1,4,5,16,17,20,21,2,3,6,7,18,19,22,23,8,9,12,13,24,25,28,29,10,11,14,15,26,27,30,31]
B4=[0,2,8,10,1,3,9,11,4,6,12,14,5,7,13,15,16,18,24,26,17,19,25,27,20,22,28,30,21,23,29,31]
C32=[0,1,4,5,8,9,12,13,2,3,6,7,10,11,14,15]
A=[0,4,16,20,32,36,48,52,2,6,18,22,34,38,50,54]; b1=[a+8 for a in A]
c=[33,37,49,53,1,5,17,21,35,39,51,55,3,7,19,23]; d=[a+8 for a in c]
sw=lambda r:r[4:8]+r[:4]+r[12:]+r[8:12]
C8=[A,b1,c,d]+[[x+64 for x in sw(r)] for r in(A,b1,c,d)]; C8+=[[x+128 for x in r] for r in C8]
r0=[k+j for k in(0,2,4,6) for j in(0,8,32,40,64,72,96,104)]; r2=[k+j for k in(0,2,4,6) for j in(65,73,97,105,1,9,33,41)]
sw4=lambda r:sum([r[i+4:i+8]+r[i:i+4] for i in range(0,32,8)],[])
R=[r0,[x+16 for x in r0],r2,[x+16 for x in r2]]
C4=R+[[x+128 for x in sw4(r)] for r in R]; C4+=[[x+256 for x in r] for r in C4]
def tex(p):
    t0=struct.unpack_from('<Q',p,0x28)[0]
    psm=(t0>>20)&63; w=1<<((t0>>26)&15); h=1<<((t0>>30)&15)
    rw,rh=struct.unpack_from('<II',p,0xb0)
    s=0xe0
    n=rw*rh*4; raw=p[s:s+n]; mem=bytearray(max(n,w*h)+8192*4)
    for y in range(rh):
        for x in range(0,rw):
            pg=(y//32)*(rw//64)+x//64; bl=B32[(y%32)//8*8+(x%64)//8]; a=pg*8192+bl*256+(y%8)//2*64+C32[(y%2)*8+x%8]*4
            q=(y*rw+x)*4; mem[a:a+4]=raw[q:q+4]
    q=s+n+0xe0; pal=p[q:q+1024]
    im=Image.new('RGBA',(w,h)); px=im.load(); tbw=max(1,((t0>>14)&63))
    def col(i):
        e=pal[i*4:i*4+4]; return (e[0],e[1],e[2],min(255,e[3]*2))
    cols=[]
    for i in range(256 if psm==0x13 else 16):
        j=i
        if psm==0x13: j=(i&~0x18)|((i&8)<<1)|((i&16)>>1)
        cols.append(col(j) if len(pal)>=j*4+4 else (255,0,255,255))
    for y in range(h):
        for x in range(w):
            if psm==0x13:
                a=((y//64)*(tbw//2 or 1)+x//128)*8192+B32[(y%64)//16*8+(x%128)//16]*256+C8[y%16][x%16]; v=mem[a]
            else:
                a=(((y//128)*(tbw//2 or 1)+x//128)*8192+B4[(y%128)//16*4+(x%128)//32]*256)*2+C4[y%16][x%32]; v=(mem[a>>1]>>(4*(a&1)))&15
            px[x,y]=cols[v]
    return im
def run(no,out,ids=None,cellw=170,cellh=110,cols=10):
    f=g(no); th,td,ph,pd=struct.unpack_from('<4I',f,8); nt=struct.unpack_from('<I',f,th)[0]; np=struct.unpack_from('<I',f,ph)[0]
    pk=g(no+1); fpk=pk[:4]==b'#fpk'; T={}
    def gt(i):
        if no==289 and not T: import cockview; T.update(cockview.textures()); T.update((k,None) for k in range(nt) if k not in T)
        if i not in T:
            if fpk: o,s=struct.unpack_from('<II',pk,struct.unpack_from('<I',pk,8)[0]+8*i); t=pk[o:o+s]
            else: t=g(struct.unpack_from('<I',f,td+16*i)[0]+319)
            try: T[i]=tex(t)
            except Exception as e: T[i]=None; print('tex',i,repr(e),t[:48].hex(' ',4))
        return T[i]
    L=[]
    for k in range(np):
        o=pd+0xa0*k; i=struct.unpack_from('<H',f,o)[0]
        if ids and i not in ids: continue
        x=struct.unpack_from('<4f',f,o+16); pr=struct.unpack_from('<i',f,o+0x30)[0]; kind=f[o+0x3c]; rgba=struct.unpack_from('<4f',f,o+0x40)
        uvo=0x50 if kind==3 else 0x80; uv=struct.unpack_from('<4f',f,o+uvo); tn=struct.unpack_from('<I',f,o+uvo+16)[0]
        L.append((i,x,pr,kind,rgba,uv,tn))
    rows=(len(L)+cols-1)//cols; S=Image.new('RGB',(cols*cellw,rows*cellh),(70,90,70)); D=ImageDraw.Draw(S)
    for n,(i,x,pr,kind,rgba,uv,tn) in enumerate(L):
        X,Y=n%cols*cellw,n//cols*cellh
        print(i,'xywh',[round(v) for v in x],'pri',pr,'kind',kind,'rgba',[round(v) for v in rgba],'tex',tn if kind>2 else '-')
        if kind>2 and tn<nt and gt(tn):
            t=gt(tn); box=[round(uv[0]*t.width),round(uv[1]*t.height),round(uv[2]*t.width),round(uv[3]*t.height)]
            if box[2]>box[0] and box[3]>box[1]:
                c=t.crop(box); c=c.resize((max(1,int(abs(x[2]))or 1),max(1,int(abs(x[3]))or 1))); c.thumbnail((cellw-6,cellh-18)); S.paste(c,(X+3,Y+14),c)
        D.text((X+2,Y+1),'%d t%d'%(i,tn if kind>2 else -1),fill=(255,255,0)); D.rectangle((X,Y,X+cellw-1,Y+cellh-1),outline=(0,0,0))
    S.save(out)
if __name__=='__main__': run(int(sys.argv[1],0),sys.argv[2],set(map(int,sys.argv[3:])) or None)
