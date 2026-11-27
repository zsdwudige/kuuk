from functools import lru_cache
def forest(n,table,lower=()):
    if n==0:
        yield ()
        return
    for s in range(1,n+1):
        for t in table[s]:
            if (s,t)<lower:continue
            for rem in forest(n-s,table,(s,t)):yield (t,)+rem
def emit(p):
    table={0:[]}
    for k in range(1,p+1):table[k]=list(forest(k-1,table))
    for F in forest(p,table):
        parents=[];group=[];symbols={}
        def visit(t,par):
            v=len(parents);parents.append(par)
            for child in t:visit(child,v)
        for j,t in enumerate(F):
            group.append(symbols.setdefault(t,len(symbols)))
            visit(t,-1-j)
        print(len(F),*group,*parents)
if __name__=='__main__':
    import sys
    emit(int(sys.argv[1]))
