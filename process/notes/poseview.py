# python process/notes/poseview.py OUT.png PLAYER MOTION FRAME...   (on the host, needs Pillow and numpy; from the root of a lane)
# A motion as stick figures from behind and from the side at the given frames; the right arm and leg are red, the left ones blue.
# Right is -x: the figure looks to +z, and the stick to the left (pad.cpp, cPl.cpp: PL_MOT_KAIHI_L) moves it to +x.
# Prints the places of hands and feet relative to the root's start. PLAYER 0 to 20, or "em": the common soldiers.
import sys,struct
sys.path.insert(0,'process/notes')
import idview
import numpy as np
from PIL import Image,ImageDraw
U=struct.unpack_from
def entries(d,o,n): return [U('<3I',d,o+12*i) for i in range(n)]
def pack(pl,room=1,kind=0): return idview.g(0x1593+(60*pl if pl<16 else 0)+3*room+kind)
def key(d,num,to,vo,fr,ofs):
    if not num or not vo: return None
    t=U('<%dH'%num,d,ofs+to); 
    if num==1 or fr<=t[0]: return np.array(U('<3f',d,ofs+vo))
    for i in range(1,num):
        if t[i]>=fr:
            a,b=(np.array(U('<3f',d,ofs+vo+12*k)) for k in(i-1,i)); r=(fr-t[i-1])/max(1,t[i]-t[i-1]); return a+(b-a)*r
    return np.array(U('<3f',d,ofs+vo+12*(num-1)))
def rot(a):
    c,s=np.cos(a),np.sin(a)
    X=np.array([[1,0,0],[0,c[0],-s[0]],[0,s[0],c[0]]]);Y=np.array([[c[1],0,s[1]],[0,1,0],[-s[1],0,c[1]]]);Z=np.array([[c[2],-s[2],0],[s[2],c[2],0],[0,0,1]])
    return Z@Y@X
class Motion:
    def __init__(s,pk,no):
        h=U('<I',pk,8+4*no)[0] if no<pk[4] else 0
        s.ok=h!=0
        if not h: return
        s.d=pk; s.jn=pk[h+4]; s.end=U('<H',pk,h+6)[0]; s.j=[h+U('<I',pk,h+8+4*i)[0] for i in range(s.jn)]
    def get(s,i,fr):
        o=s.j[i]; pn,an,pt,pp,at,ap=U('<2H4I',s.d,o+4); return key(s.d,pn,pt,pp,fr,o),key(s.d,an,at,ap,fr,o)
    def pose(s,joints,fr):
        """World matrices of the joints, with the move of the root."""
        rp,ra=s.get(0,fr); rp0,ra0=s.get(0,0)
        P=(rp-rp0) if rp is not None else np.zeros(3); R=rot(ra) if ra is not None else np.eye(3); W=[]
        for i,(x,y,z,par) in enumerate(joints):
            p,a=s.get(i+1,fr) if i+1<s.jn else (None,None)
            p=np.array([x,y,z]) if p is None else p; r=rot(a) if a is not None else np.eye(3)
            pr,pp=(R,P) if par<0 else W[par]
            W.append((pr@r,pr@p+pp))
        return W
def joints(m): return [U('<3fi',m,U('<I',m,4)[0]+16*i) for i in range(U('<H',m,8)[0])]
def model(pl):
    """The joints of a player's model, or of the first model for a soldier, from the packs."""
    d=pack(0 if pl=='em' else pl)
    for no,o,s in entries(d,*U('<2I',d,4)):
        J=joints(d[o:o+s])
        if pl!='em' and len(J)>20 or pl=='em' and len(J) in(16,17): return no,J
    return None,None
if __name__=='__main__':
    out,pl,mo=sys.argv[1:4]; fr=[float(x) for x in sys.argv[4:]]; mo=int(mo,0); em=pl=='em'; pl=pl if em else int(pl)
    no,J=model(pl); M=Motion(idview.g(0x9CD if em else 0xA0C+pl),mo); print('model',hex(no),len(J),'motion',M.ok and (M.jn,M.end))
    R,L=((3,4,5,10,11,12),(6,7,8,13,14,15)) if em else ((4,5,6,7,8,15,16,17),(9,10,11,12,13,18,19,20)); n=16 if em else 21
    H=260; S=Image.new('RGB',(H*len(fr),2*H),(255,255,255)); D=ImageDraw.Draw(S)
    for q,f in enumerate(fr):
        W=M.pose(J,f); print('%g: '%f+', '.join('%s (%s)'%(k,' '.join('%.1f'%v for v in W[i][1])) for k,i in (zip(('head','hand R','hand L','foot R','foot L'),(2,5,8,12,15) if em else (3,8,13,17,20)))))
        for v in(0,1):
            c=W[0][1]; pt=lambda i:((q+.5)*H+(-(W[i][1][0]-c[0]) if v==0 else W[i][1][2]-c[2])*6,(v+.86)*H-W[i][1][1]*6)
            for i in range(1,n):
                D.line([pt(J[i][3]),pt(i)],fill=(220,0,0) if i in R else (0,0,220) if i in L else (0,0,0),width=3)
            D.line([(q*H,(v+.86)*H),((q+1)*H,(v+.86)*H)],fill=(0,140,0)); D.text((q*H+3,v*H+3),'%g %s'%(f,('from behind','side, looks to the right')[v]),fill=(0,0,0))
    S.save(out)
