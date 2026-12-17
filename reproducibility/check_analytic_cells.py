"""Exact supplementary cross-check: partition the circle at all threshold boundaries."""
from fractions import Fraction as F
from math import gcd, comb, prod, isqrt
from csv import DictReader
from pathlib import Path
import sys
ROOT=Path(__file__).parent
def fold(x):
    x=x%1
    return min(x,1-x)
def partition(v,d,upper=F(1)):
    cuts={F(0),upper}
    for a,b in zip(v,d):
        for k in range(a):
            for x in ((F(k)+b)/a,(F(k+1)-b)/a):
                if 0<x<upper: cuts.add(x)
    return sorted(cuts)
def overlap(a,b):
    v=(a,b); d=(F(1,4),F(1,8)); C=partition(v,d)
    return sum((y-x for x,y in zip(C,C[1:]) if fold(a*(x+y)/2)>=d[0] and fold(b*(x+y)/2)<d[1]),F(0))
exc=[]
for a in range(1,10):
    for b in range(1,10):
        if a*b>=10 or gcd(a,b)!=1: continue
        x=overlap(a,b)
        assert x<=F(1,6)
        if x>F(3,20): exc.append((a,b))
        print(f'{a}:{b} {x}')
assert set(exc)=={(1,3),(2,3),(6,1)}
v=(1,2,3,4,5,7); d=(F(1,4),)+(F(1,8),)*5
C=partition(v,d)
def valid(t):return all(fold(a*t)>=b for a,b in zip(v,d))
assert not any(valid((x+y)/2) for x,y in zip(C,C[1:]))
assert [t for t in C if valid(t)]==[F(3,8),F(5,8)]
assert min(fold(F(a,4))-b for a,b in zip((6,18,9,1),d[:4]))>=F(1,8)
rho=(F(1,4),F(1,12),F(1,36),F(1,480),F(1,1600))
B5=prod(F(5-j,2)/(rho[j-1]-rho[-1]) for j in range(1,5))
B6=prod(F(6-j,2)/rho[j-1] for j in range(1,6))
assert B5==F(265420800000000,144516337)<127**3
assert B6==4976640000<127**5
A=list(DictReader(open(ROOT/'results.csv')))
B=list(DictReader(open(ROOT/'independent_results.csv')))
assert [a['p'] for a in A]==[b['p'] for b in B]
P=[int(a['p']) for a in A[:-1]]
assert len(set(P))==28 and all(p>2 and all(p%d for d in range(2,isqrt(p)+1)) for p in P)
assert len(P[:11])>5*2 and len(P)>6*4 and F(1,8*max(P[:11]))>rho[-1]
for a,b in zip(A,B):
    assert a['cover4']==b['cover4']==a['bad16']==b['bad16']=='0'
    assert a['cover5']==b['cover5']
    assert int(b['raw_bad8'])==4*int(a['bad8'])
    assert int(b['raw_lifts16'])==4*int(a['lifts16'])==64*int(b['raw_bad8'])
for rows in (A,B):
    for key in rows[-1]:
        if key!='p': assert int(rows[-1][key])==sum(int(row[key]) for row in rows[:-1])
print('B5',B5,'B6',B6)
print('subsets',sum(comb(p//2,4) for p in P),sum(comb(p//2,5) for p in P))
print('tight feasible times 3/8,5/8; all 28 prime rows agree; PASS')
