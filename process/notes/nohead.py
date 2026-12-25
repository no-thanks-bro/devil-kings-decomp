import re,glob,sys,os
MIN=45
tot=0;res={}
for f in sorted(glob.glob('src/**/*.c*',recursive=True)):
    L=open(f,encoding='utf-8',errors='replace').read().replace('\r','').split('\n')
    for i,l in enumerate(L):
        if l=='{' :
            j=i-1
            while j>0 and L[j].strip() and not L[j].rstrip().endswith((';','}','*/')) and not L[j].startswith('#'): j-=1
            sig=' '.join(L[j+1:i])
            if '(' not in sig: continue
            k=i+1
            while k<len(L) and L[k]!='}': k+=1
            n=k-i
            head=L[j].rstrip().endswith('*/')
            first=any('/*' in x for x in L[i+1:i+3])
            if n>=MIN:
                tot+=1
                if not head: res.setdefault(f,[]).append((i+1,n,sig.strip()[:90],first))
print(tot,'long functions,',sum(map(len,res.values())),'without a head')
for f,r in sorted(res.items(),key=lambda x:-len(x[1])):
    print(len(r),f)
    if len(sys.argv)>1:
        for x in r: print('   ',*x)
