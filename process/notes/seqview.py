# python process/notes/seqview.py PLAYER MOTION...   (on the host, from the root of a lane; PLAYER 0 to 20)
# The sequences of a player's motions: last frame, then for each flag (PL_SEQ in cPl.h) the frames that have it. Tells whether a motion is a blow
# (ATK_R, ATK_L) or only comes in front of one. Several files answer when the pack of the room has more than one character; the first is mostly the player's.
import sys,struct
sys.path.insert(0,'process/notes')
import idview
U=struct.unpack_from
NAME={0:'FOOT_R',1:'FOOT_L',4:'ATK_R',5:'ATK_R_EFF',9:'VOICE',12:'CANCEL_NORM',13:'CANCEL_ATK',15:'ATK_L_EFF',16:'ATK_L',24:'EFF',25:'EFF_2',26:'EFF_3',27:'WEP_HIDE'}
def rng(l):
    out=[]
    for a in l:
        if out and a-out[-1][1]<=1: out[-1][1]=a
        else: out.append([a,a])
    return ' '.join('%d-%d'%tuple(q) if q[0]!=q[1] else str(q[0]) for q in out)
pl=int(sys.argv[1]); mots=[int(x) for x in sys.argv[2:]]
d=idview.g(0x1593+(60*pl if pl<16 else 0)+1)
off,num=U('<II',d,0xC)
for i in range(num):
    f,o,s=U('<3I',d,off+12*i); m=d[o:o+s]
    if m[:4]!=b'pkSq': continue
    offs=U('<%dI'%m[4],m,8)
    if not all(x<m[4] and offs[x] for x in mots): continue
    print('file',hex(f))
    for x in mots:
        p=offs[x]; k=U('<H',m,p)[0]; r={}
        for j in range(k):
            fr,se,fl=U('<HHI',m,p+16+8*j)
            for b in range(32):
                if fl>>b&1: r.setdefault(b,[]).append(round(fr/64))
        print('  %d: end %g'%(x,U('<f',m,p+8)[0]),', '.join('%s %s'%(NAME.get(b,hex(1<<b)),rng(r[b])) for b in sorted(r)))
