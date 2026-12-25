# python process/notes/roomunit.py SET [all]   (on the host, from the root of a lane)
# The units of a battle from its file (EM_SET_DATA): number, side, whether it comes up later, seconds until it falls by itself,
# number of groups, emId of the first and the last member, those with a name as emId=nameId (0 = the lord).
# "all" prints the first member and the place of every group too. SET = the number of the room: 9 for r009, 17 for r011.
import sys,struct
sys.path.insert(0,'process/notes')
import idview
d=idview.g(0x1531+int(sys.argv[1],0))
n=struct.unpack_from('<i',d,0x10)[0]; o=0x14
print('units',n)
for _ in range(n):
    no,_a,gn,side,nodisp=struct.unpack_from('<iHHhh',d,o); die=struct.unpack_from('<i',d,o+0x10)[0]; turn=d[o+12:o+16]; o+=0x4c
    ids=[]; names=[]; gs=[]
    for g in range(gn):
        nm=struct.unpack_from('<5h',d,o+0x1a); em=struct.unpack_from('<5I',d,o+0x28); pos=struct.unpack_from('<3f',d,o)
        ids+=[e for e in em if e<0xffff]; gs.append((em[0],[round(p) for p in pos]))
        names+=['%d=%d'%(e,x) for x,e in zip(nm,em) if x>=0]
        o+=0x68
    print(no,'FRIEND' if side==1 else 'enemy' if side==0 else side,'later' if nodisp else '','die %d'%die if die>0 else '','turn %s'%list(turn) if any(turn) else '','groups',gn,'em',min(ids,default=None),'-',max(ids,default=None),' '.join(names))
    if len(sys.argv)>2: print('   ',gs)
