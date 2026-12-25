# python process/notes/msgview.py MSG ASC   (on the host, from the root of a lane): the texts of a #MSG file with their numbers; ASC = its #ASC file, MSG + 3 in all menus (0x4BE, 0x4C6)
import struct,sys
sys.path.insert(0,'process/notes')
import idview
def texts(m,a):
    M=idview.g(m);A=idview.g(a)
    n=struct.unpack_from('<I',M,8)[0]
    asc=struct.unpack_from('<128H',A,8)
    inv={}
    for i,c in enumerate(asc): inv.setdefault(c,chr(i))
    r=next(c for c in inv if inv[c]=='r')
    for i in range(8): inv.setdefault(r+1+i,'stuvwxyz'[i])
    inv[0xfffe]='|'
    r=[]
    for i in range(n):
        p,l=struct.unpack_from('<II',M,0x14+8*i)
        b=struct.unpack_from('<I',M,16)[0]; s=M[b+p*2:b+(p+l)*2]
        r.append(''.join(inv.get(c,'<%x>'%c) for c in struct.unpack('<%dH'%(len(s)//2),s)))
    return r
if __name__=='__main__':
    m,a=int(sys.argv[1],0),int(sys.argv[2],0)
    for i,t in enumerate(texts(m,a)): print('%02X'%i,t[:200])
