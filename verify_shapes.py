from collections import Counter
from math import factorial,prod
from forest_gen import forest

def aut(kids):
    return prod(factorial(c) for c in Counter(kids).values())*prod(map(aut,kids))
def ordered(t):
    return tuple(sorted(map(ordered,t)))
for p in (7,9,11):
    tab={0:[]}
    for j in range(1,p+1):tab[j]=list(forest(j-1,tab))
    trees=list(forest(p,tab))
    assert len(set(map(ordered,trees)))==len(trees)
    number=sum(factorial(p)//aut(t) for t in trees)
    assert number==(p+1)**(p-1)
    print(p,len(trees),number)
