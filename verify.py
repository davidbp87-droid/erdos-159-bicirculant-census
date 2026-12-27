#!/usr/bin/env python3
"""Independent verifier (second implementation, pure Python).
Checks: bicirculant witnesses, ER7 minus one vertex, negative controls.
Alpha by exact branch-and-bound; C4 by all-pairs common neighbours."""
import itertools, sys

def alpha(adj):
    n=len(adj); best=[0]
    def rec(P,d):
        while P:
            if d+bin(P).count('1')<=best[0]: return
            v=(P&-P).bit_length()-1
            rec(P&~adj[v]&~(1<<v),d+1); P&=~(1<<v)
        best[0]=max(best[0],d)
    rec((1<<n)-1,0); return best[0]

def c4free(adj):
    n=len(adj)
    return all(bin(adj[i]&adj[j]).count('1')<=1 for i in range(n) for j in range(i+1,n))

def bicirc(m,A,B,C):
    n=2*m; adj=[0]*n
    for i in range(m):
        for d in A:
            j=(i+d)%m; adj[i]|=1<<j; adj[j]|=1<<i
        for d in B:
            j=m+(i+d)%m; adj[m+i]|=1<<j; adj[j]|=1<<(m+i)
        for s in C:
            j=m+(i+s)%m; adj[i]|=1<<j; adj[j]|=1<<i
    for i in range(n): adj[i]&=~(1<<i)
    return adj

def er(q,delete=None):
    pts=[]
    for x in range(q):
        for y in range(q):
            for z in range(q):
                if not(x or y or z): continue
                v=x or y or z; inv=pow(v,-1,q); p=(x*inv%q,y*inv%q,z*inv%q)
                if p not in pts: pts.append(p)
    idx=[i for i in range(len(pts)) if i!=delete]
    adj=[0]*len(idx)
    for a,i in enumerate(idx):
        for b,j in enumerate(idx):
            if a!=b and sum(pts[i][k]*pts[j][k] for k in range(3))%q==0: adj[a]|=1<<b
    return adj

def check(name,adj,exp_alpha):
    cf=c4free(adj); a=alpha(adj); e=sum(bin(x).count('1') for x in adj)//2
    print(f"{name}: n={len(adj)} edges={e} c4free={cf} alpha={a} expected_alpha={exp_alpha}")
    assert cf and a==exp_alpha, name

check("bicirc m20 A1 B9 C0,1,4,15", bicirc(20,[1],[9],[0,1,4,15]), 11)
check("bicirc m22 A1 B10 C0,1,4,16", bicirc(22,[1],[10],[0,1,4,16]), 12)
check("ER7", er(7), 15)
check("ER7 minus vertex25", er(7,delete=25), 14)
# negative controls: must be rejected
bad=bicirc(20,[1],[9],[0,1,4,15])
for i,j in [(0,1),(1,2),(2,3),(3,0)]: bad[i]|=1<<j; bad[j]|=1<<i
print("negative control (added edge): c4free =",c4free(bad)); assert not c4free(bad)
empty=[0]*10; print("negative control (empty graph): alpha =",alpha(empty)); assert alpha(empty)==10
print("PASS")
