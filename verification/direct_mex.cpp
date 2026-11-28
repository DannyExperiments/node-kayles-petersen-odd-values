#include <array>
#include <bit>
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <algorithm>
#include <stdexcept>
#include <vector>
#include <unistd.h>

using Word=uint64_t;
struct State{
    Word outer,inner;
    bool operator==(const State&)const=default;
    bool empty()const{return !(outer|inner);}
    State operator^(State other)const{return {outer^other.outer,inner^other.inner};}
};
Word reverse_bits(Word x){
    x=__builtin_bswap64(x);
    x=((x&0x0f0f0f0f0f0f0f0fULL)<<4)|((x>>4)&0x0f0f0f0f0f0f0f0fULL);
    x=((x&0x3333333333333333ULL)<<2)|((x>>2)&0x3333333333333333ULL);
    return ((x&0x5555555555555555ULL)<<1)|((x>>1)&0x5555555555555555ULL);
}
Word hash_key(State s){
    Word x=s.outer ^ (s.inner*0x9e3779b97f4a7c15ULL);
    x^=x>>30;x*=0xbf58476d1ce4e5b9ULL;x^=x>>27;x*=0x94d049bb133111ebULL;return x^(x>>31);
}
struct __attribute__((packed)) Entry{
    Word low;
    uint16_t tag;
};
struct PackedKey{Word low;unsigned high;};
struct Cache{
    std::vector<Entry> cells;
    size_t filled=0;
    int n;
    Cache(int log,int n):cells(1ULL<<log),n(n){}
    PackedKey pack(State s)const{
        return {s.outer | (s.inner<<n), unsigned(s.inner>>(64-n))};
    }
    static bool match(const Entry& e,PackedKey k){return e.low==k.low && unsigned(e.tag>>6)==k.high;}
    static bool used(const Entry& e){return e.low||e.tag;}
    size_t slot(PackedKey k,Word hash)const{
        size_t p=hash&(cells.size()-1);
        while(used(cells[p]) && !match(cells[p],k))p=(p+1)&(cells.size()-1);
        return p;
    }
    void direct(size_t p,PackedKey k,unsigned v){cells[p]={k.low,uint16_t((k.high<<6)|v)};}
    void store(PackedKey k,Word hash,unsigned v){
        size_t p=slot(k,hash);
        if(!used(cells[p]) && (++filled)*10>cells.size()*8)throw std::runtime_error("cache capacity reached");
        direct(p,k,v);
    }
};
struct Solver{
    int n;
    Word all;
    Cache memo,raw;
    std::array<State,64> kill_outer{},kill_inner{};
    uint64_t calls=0;
    std::chrono::steady_clock::time_point start=std::chrono::steady_clock::now();
    Solver(int n,int log,int rawlog):n(n),all((1ULL<<n)-1),memo(log,n),raw(rawlog,n){
        for(int i=0;i<n;i++){
            Word v=1ULL<<i;
            kill_outer[i]={all^(v|rot(v,1)|rot(v,n-1)),all^v};
            kill_inner[i]={all^v,all^(v|rot(v,2)|rot(v,n-2))};
            if(std::popcount(all^kill_outer[i].outer)+std::popcount(all^kill_outer[i].inner)!=4 ||
               std::popcount(all^kill_inner[i].outer)+std::popcount(all^kill_inner[i].inner)!=4)throw std::runtime_error("bad degree");
        }
    }
    double elapsed()const{return std::chrono::duration<double>(std::chrono::steady_clock::now()-start).count();}
    Word rot(Word s,int k)const{return ((s<<k)&all)|(s>>(n-k));}
    Word reflect(Word s)const{return reverse_bits(s)>>(64-n);}
    State component(State s)const{
        State c=s.outer?State{s.outer&-s.outer,0}:State{0,s.inner&-s.inner};
        for(;;){
            Word together=c.outer|c.inner;
            State next={(together|rot(c.outer,1)|rot(c.outer,n-1))&s.outer,
                        (together|rot(c.inner,2)|rot(c.inner,n-2))&s.inner};
            if(next==c)return c;
            c=next;
        }
    }
    State canonical(State s)const{
        // Pick the rarest occupied column type, with fixed type tie-breaking.
        // Every candidate column and both traversal directions yield equivalent
        // positions. The least pair among them is an orbit invariant.
        Word both=s.outer&s.inner,only_o=s.outer^both,only_i=s.inner^both;
        Word anchor=both | only_o | only_i;
        for(Word c:{both,only_o,only_i})
            if(c && std::popcount(c)<std::popcount(anchor))anchor=c;
        // Deterministically refine by reflection-invariant neighbor properties.
        Word both_adj=rot(both,1)&rot(both,n-1);
        if(anchor&both_adj)anchor&=both_adj;
        Word outer_adj=rot(s.outer,1)&rot(s.outer,n-1);
        if(anchor&outer_adj)anchor&=outer_adj;
        Word inner_adj=rot(s.inner,1)&rot(s.inner,n-1);
        if(anchor&inner_adj)anchor&=inner_adj;
        Word either=rot(both,1)|rot(both,n-1);
        if(anchor&either)anchor&=either;
        Word ra=reflect(s.outer),rb=reflect(s.inner);
        State best={all,all};
        auto take=[&](Word a,Word b,int k){
            Word x=rot(a,k);
            if(x<=best.outer){
                Word y=rot(b,k);
                if(x<best.outer || y<best.inner)best={x,y};
            }
        };
        while(anchor){
            int i=std::countr_zero(anchor);anchor&=anchor-1;
            take(s.outer,s.inner,n-i);
            take(ra,rb,i+1);
        }
        return best;
    }
    unsigned value(State s){
        if(s.empty())return 0;
        if(!s.inner && std::has_single_bit(s.outer))return 1;
        if(!s.outer && std::has_single_bit(s.inner))return 1;
        if((++calls&((1ULL<<27)-1))==0){
            fprintf(stderr,"progress calls=%llu connected=%zu seconds=%.1f\n",(unsigned long long)calls,memo.filled,elapsed());
            fflush(stderr);
        }
        PackedKey input=raw.pack(s);
        size_t p=hash_key(s)&(raw.cells.size()-1);
        if(Cache::match(raw.cells[p],input))return raw.cells[p].tag&63;
        unsigned result;
#ifndef NO_ISOLATES
        State isolates={s.outer&~(s.inner|rot(s.outer,1)|rot(s.outer,n-1)),
                        s.inner&~(s.outer|rot(s.inner,2)|rot(s.inner,n-2))};
        if(!isolates.empty()){
            result=value(s^isolates)^((std::popcount(isolates.outer)+std::popcount(isolates.inner))&1);
            raw.direct(p,input,result);
            return result;
        }
#endif
        State c=component(s);
        if(c!=s){result=value(c)^value(s^c);}
        else{
            State key=canonical(s);
            PackedKey canonical_key=memo.pack(key);
            Word hash=hash_key(key);
            size_t idx=memo.slot(canonical_key,hash);
            if(Cache::used(memo.cells[idx])){result=memo.cells[idx].tag&63;}
            else{
                Word seen=0;
                auto options=[&](Word moves,const std::array<State,64>& keep){
                    while(moves){
                        int i=std::countr_zero(moves);moves&=moves-1;
                        unsigned v=value({key.outer&keep[i].outer,key.inner&keep[i].inner});
                        if(v>=64)throw std::runtime_error("nimber exceeds option mask");
                        seen|=1ULL<<v;
                    }
                };
                options(key.outer,kill_outer);options(key.inner,kill_inner);
                result=std::countr_zero(~seen);
                memo.store(canonical_key,hash,result);
            }
        }
        raw.direct(p,input,result);
        return result;
    }
};
int main(int argc,char**argv){
    if(argc<4)return 2;
    int n=atoi(argv[1]);
    if(n<5||n>37)return 2;
    Solver solver(n,atoi(argv[2]),atoi(argv[3]));
    unsigned a=solver.value(solver.kill_outer[0]);
    printf("orbit family=gp n=%d outer=%u seconds=%.3f\n",n,a,solver.elapsed());fflush(stdout);
    unsigned b=solver.value(solver.kill_inner[0]);
    printf("orbit family=gp n=%d inner=%u seconds=%.3f\n",n,b,solver.elapsed());
    unsigned g=std::countr_zero(~((1ULL<<a)|(1ULL<<b)));
    printf("result family=gp rows=2 cols=%d G=%u connected=%zu calls=%llu seconds=%.3f pid=%d\n",n,g,solver.memo.filled,(unsigned long long)solver.calls,solver.elapsed(),getpid());fflush(stdout);
    return argc>4 && int(g)!=atoi(argv[4]);
}
