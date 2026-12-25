# python process/notes/roommsg.py ROOM [FROM TO] [PLAYER]   (on the host, from the root of a lane; PYTHONIOENCODING=utf8)
# The texts of a stage by the number that call_Msg() gets. ROOM = 2 for r002. PLAYER 5 (Shingen) has English texts,
# players that the USA version leaves out (0) have Japanese ones, whose letters show as <number>.
import sys,struct
sys.path.insert(0,'process/notes')
import idview
a=[int(x,0) for x in sys.argv[1:]]; room=a[0]; lo,hi=(a+[200,299])[1:3] if len(a)>2 else (200,299); pl=a[3] if len(a)>3 else 5
d=idview.g(907+pl*18+room)
num,off=struct.unpack_from('<II',d,4)
ent=[struct.unpack_from('<II',d,off+8*i) for i in range(num)]
P=[d[o:o+s] for o,s in ent]
M,R,F,A=P[:4]
asc=struct.unpack_from('<%dH'%min(128,(len(A)-8)//2),A,8)
inv={}
for i,c in enumerate(asc): inv.setdefault(c,chr(i))
r=next((c for c in inv if inv[c]=='r'),None)
if r is not None:
    for i in range(8): inv.setdefault(r+1+i,'stuvwxyz'[i])
def lines(X):
    n=struct.unpack_from('<I',X,8)[0];b=struct.unpack_from('<I',X,16)[0];o=struct.unpack_from('<I',X,12)[0]
    out=[]
    for i in range(n):
        p,l=struct.unpack_from('<II',X,o+8*i)
        out.append(struct.unpack_from('<%dh'%l,X,b+2*p))
    return out
RL=lines(R)
NP={5:1,6:1,110:1,112:1,114:1,116:1}
def dec(m,dep=0):
    s='';i=0
    while i<len(m):
        c=m[i]
        if c>=0: s+=inv.get(c&0xffff,'<%x>'%c)
        elif c==-1: break
        elif c==-2: s+=' / '
        elif c==-3: s+=' // '
        elif c<=-10000 and dep<3: s+=dec(RL[-10000-c],dep+1)
        else:
            s+=""; i+={4:1,5:1,6:1,110:1,112:1,114:1,116:1,200:1,1002:1,1005:1,302:2,1001:3,1004:3}.get(-c,0)
        i+=1
    return s
for i,m in enumerate(lines(M)):
    if lo<=i<=hi and len(m)>1: print(i,dec(m))
