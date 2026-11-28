"""Exact Node-Kayles nimbers by mex and xor, using a cyclic two-row bitboard."""
import argparse
import json
import time
from functools import lru_cache

def evaluate(n):
    assert n >= 5
    size = 2*n
    full = (1<<size)-1
    outer = full//3
    inner = 2*outer

    def rotate(x,k):
        return ((x<<k)&full) | (x>>(size-k))
    def adjacent(x):
        top,bot = x&outer,x&inner
        return (top<<1)|(bot>>1)|rotate(top,2)|rotate(top,size-2)|rotate(bot,4)|rotate(bot,size-4)
    closed=[(1<<v)|adjacent(1<<v) for v in range(size)]
    assert all(x.bit_count()==4 for x in closed)
    enc=tuple(bytes((k&3,(k>>2)&3,(k>>4)&3,(k>>6)&3)) for k in range(256))
    def key(x):
        # Column labels: zero, outer only, inner only or both. Both a cyclic
        # shift and a reversal of columns preserve each of the three edge types.
        w=b''.join(enc[t] for t in x.to_bytes((size+7)//8,'little'))[:n]
        # Doubling and selecting rotations by the smallest four-letter prefix
        # also handles periodic words and all possible symmetries exactly.
        rev=w[::-1]
        def best(w):
            ww=w+w
            offset=0
            for i in range(1,n):
                if ww[i:i+n]<ww[offset:offset+n]:
                    offset=i
            return ww[offset:offset+n]
        return min(best(w),best(rev))
    cache={}
    def value(x):
        nim=0
        while x:
            v=x&-x
            part=front=v
            while front:
                front=adjacent(front)&x&~part
                part|=front
            x^=part
            # A singleton is precisely a one-move game.
            if part==v:
                nim^=1
                continue
            canon=key(part)
            val=cache.get(canon)
            if val is None:
                options=0
                rest=part
                while rest:
                    vertex=rest&-rest; rest^=vertex
                    options |= 1<<value(part&~closed[vertex.bit_length()-1])
                val=(~options & (options+1)).bit_length()-1
                cache[canon]=val
            nim^=val
        return nim
    start=time.monotonic()
    g0=value(full&~closed[0]);g1=value(full&~closed[1])
    opts={g0,g1}; mex=next(k for k in range(3) if k not in opts)
    return dict(n=n,outer_child=g0,inner_child=g1,grundy=mex,connected_cache=len(cache),seconds=round(time.monotonic()-start,3))
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('orders',type=int,nargs='+')
    for n in p.parse_args().orders:print(json.dumps(evaluate(n)),flush=True)
