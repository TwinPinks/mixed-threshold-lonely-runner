from fractions import Fraction as F
from math import gcd, prod, comb, isqrt
P=[127,131,137,139,157,163,167,173,191,193,197,199,211,223,227,229,233,239,241,251,257,263,269,271,277,281,283,293]
# Direct interval intersection, no floating point.
def good(v,d):
    return [(F(j,v)+d/v,F(j+1,v)-d/v) for j in range(v)]
def intersect(A,B):
    return [(max(a,c),min(b,d)) for a,b in A for c,d in B if max(a,c)<=min(b,d)]
def measure(A):return sum((b-a for a,b in A),F(0))
def J(a,b):
    return F(1,2)-measure(intersect(good(a,F(1,4)),good(b,F(1,8))))
exceptions=[]
for a in range(1,10):
    for b in range(1,10//a+1):
        if a*b>=10 or gcd(a,b)!=1:continue
        x=J(a,b)
        print('J',a,b,x)
        if x==F(1,6):exceptions.append((a,b))
        else:assert x<=F(3,20)
assert set(exceptions)=={(1,3),(2,3),(6,1)}
def dist(x):
    x%=1
    return min(x,1-x)
assert min(dist(F(v,4))-d for v,d in zip([6,18,9,1],[F(1,4)]+[F(1,8)]*3))>=F(1,8)
rho=[F(1,4),F(1,12),F(1,36),F(1,480)]
e=F(1,1600)
B5=prod(F(4-i,2)/(r-e) for i,r in enumerate(rho))
B6=prod(F(5-i,2)/r for i,r in enumerate(rho+[e]))
assert B5<127**3 and F(1,8*197)>e
assert B6<127**5 and len(P)>6*4
assert P[:11]==[127,131,137,139,157,163,167,173,191,193,197]
assert len(set(P))==28
for p in P:assert p>2 and all(p%d for d in range(2,isqrt(p)+1))
print('B5=', B5, float(B5));print('B6=',B6)
# No positive uniform margin for the six-coordinate target.
A=[(F(0),F(1))]
for v,d in zip([1,2,3,4,5,7],[F(1,4)]+[F(1,8)]*5): A=intersect(A,good(v,d))
assert set(A)=={(F(3,8),F(3,8)),(F(5,8),F(5,8))}
print('Tight example:',A)
print('Combinations4:',sum(comb(p//2,4) for p in P))
print('Combinations5:',sum(comb(p//2,5) for p in P))
print('PASS')
