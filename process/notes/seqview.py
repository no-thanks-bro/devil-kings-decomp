# python process/notes/seqview.py PLAYER MOTION...   (on the host, from the root of a lane; PLAYER 0 to 20)
# The sequences of a player's motions: last frame, then for each flag (PL_SEQ in cPl.h) the frames that have it. Tells whether a motion is a blow
# (ATK_R, ATK_L) or only comes in front of one. Several files answer when the pack of the room has more than one character; the first is mostly the player's.
# python process/notes/seqview.py em|kiba|machine|uma|0xFILE MOTION...|all : the same for the enemies (SEQ_... in cEmBase.cpp, SEQ_..._NN in cEmNN.cpp).
# em = all soldiers on foot. The frames are those of the file: a motion played faster (setMotionSpeed) gets there earlier.
import sys,struct
sys.path.insert(0,'process/notes')
import idview
U=struct.unpack_from
NAME={0:'FOOT_R',1:'FOOT_L',4:'ATK_R',5:'ATK_R_EFF',9:'VOICE',12:'CANCEL_NORM',13:'CANCEL_ATK',15:'ATK_L_EFF',16:'ATK_L',24:'EFF',25:'EFF_2',26:'EFF_3',27:'WEP_HIDE'}
EM_NAME={0:'STEP_R',1:'STEP_L',2:'TOBI_HOLD',3:'TOBI_SHOT',4:'ATK',5:'ATK_EFF',8:'FALL_EFF',9:'FALL_SE',10:'FALL_SE_2',11:'ATK_SE',12:'ATK_SE'}
EM_FILE={'em':0xA1E,'machine':0xA20,'kiba':0xA21,'uma':0xA37}
def rng(l):
    out=[]
    for a in l:
        if out and a-out[-1][1]<=1: out[-1][1]=a
        else: out.append([a,a])
    return ' '.join('%d-%d'%tuple(q) if q[0]!=q[1] else str(q[0]) for q in out)
def find(file):
    for r in range(20):
        d=idview.g(0x1593+3*r+1)
        if not d: continue
        off,num=U('<II',d,0xC)
        for i in range(num):
            f,o,s=U('<3I',d,off+12*i)
            if f==file and d[o:o+4]==b'pkSq': return d[o:o+s]
def show(f,m,mots,names):
    offs=U('<%dI'%m[4],m,8)
    if mots is None: mots=[x for x in range(m[4]) if offs[x]]
    if not all(x<m[4] and offs[x] for x in mots): return
    print('file',hex(f))
    for x in mots:
        p=offs[x]; k=U('<H',m,p)[0]; r={}
        for j in range(k):
            fr,se,fl=U('<HHI',m,p+16+8*j)
            for b in range(32):
                if fl>>b&1: r.setdefault(b,[]).append(round(fr/64))
        print('  %d (0x%X): end %g'%(x,x,U('<f',m,p+8)[0]),', '.join('%s %s'%(names.get(b,hex(1<<b)),rng(r[b])) for b in sorted(r)))
who=sys.argv[1]; mots=None if sys.argv[2:3]==['all'] else [int(x,0) for x in sys.argv[2:]]
if who in EM_FILE or who.startswith('0x'):
    f=EM_FILE.get(who) or int(who,16); m=find(f)
    if m is None: sys.exit('no pack has the file '+hex(f))
    show(f,m,mots,EM_NAME)
else:
    pl=int(who); d=idview.g(0x1593+(60*pl if pl<16 else 0)+1)
    off,num=U('<II',d,0xC)
    for i in range(num):
        f,o,s=U('<3I',d,off+12*i); m=d[o:o+s]
        if m[:4]==b'pkSq': show(f,m,mots,NAME)
