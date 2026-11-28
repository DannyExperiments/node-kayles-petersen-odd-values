#include <bit>
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <vector>
#include <algorithm>
using W = uint64_t;
struct S {W a,b; bool operator==(const S&) const =default;};
struct E {S s; int val;};
int n;
W all;
W r(W x,int k){return ((x>>k)|(x<<(n-k)))&all;}
W bit(W x){return x&-x;}
W rev(W x) {
 x=((x>>1)&0x5555555555555555ull)|((x&0x5555555555555555ull)<<1);
 x=((x>>2)&0x3333333333333333ull)|((x&0x3333333333333333ull)<<2);
 x=((x>>4)&0x0f0f0f0f0f0f0f0full)|((x&0x0f0f0f0f0f0f0f0full)<<4);
 return __builtin_bswap64(x)>>(64-n);
}
S canon(S s) {
 W h=s.a|s.b;
 W cuts=h&~r(h,n-1)&~r(h,n-2);
 if (!cuts) cuts=h&~r(h,n-1);
 if (!cuts) cuts=s.a&~r(s.a,n-1);
 if (!cuts) return s;
 S out{all,all};
 for(W t=cuts;t;t-=bit(t)){
   int i=std::countr_zero(t);
   W a=r(s.a,i),b=r(s.b,i);
   if (a<out.a||(a==out.a&&b<out.b)) out={a,b};
 }
 // For unwrapped segments the reflected segment begins at the opposite endpoint.
 if (out.a || out.b) {
   int shift=std::countl_zero(out.a|out.b)-(64-n);
   W a=rev(out.a)>>shift,b=rev(out.b)>>shift;
   if (a<out.a||(a==out.a&&b<out.b)) out={a,b};
 }
 return out;
}
W hash(S s){W x=(s.a*0x9e3779b97f4a7c15ull)^s.b;x^=x>>30;x*=0xbf58476d1ce4e5b9ull;x^=x>>27;return x;}

S part(S s){
 S p{bit(s.a),0}; if(!p.a)p.b=bit(s.b);
 while(true){
  S q{(p.a|p.b|r(p.a,1)|r(p.a,n-1))&s.a,
      (p.b|p.a|r(p.b,2)|r(p.b,n-2))&s.b};
  if(q==p)return p;
  p=q;
 }
}

struct Answers {
 S board;
 unsigned no;
 int yes;
};
std::vector<Answers> answers;
unsigned long long queries;
bool isvalue(S s,int k);
int getvalue(S s){
 for(int k=0;k<64;k++) if(isvalue(s,k))return k;
 std::abort();
}
int size(S s){return std::popcount(s.a)+std::popcount(s.b);}
Answers &which(S key){
 size_t j=hash(key)&(answers.size()-1);
 return answers[j];
}
int lookup(S s,int k){
 auto &e=which(s);
 if(e.board==s){
   if(e.yes!=-1)return k==e.yes;
   if(k<32 && ((e.no>>k)&1))return 0;
 }
 return -1;
}
void record(S p,int k,bool equal){
 auto &e=which(p);
 if(e.board!=p)e={p,0,-1};
 if(equal)e.yes=k;
 else if(k<32)e.no|=1u<<k;
}
bool isvalue(S s,int k){
 ++queries;
 if(!(s.a|s.b))return k==0;
 W lonerA=s.a&~(r(s.a,1)|r(s.a,n-1)|s.b);
 W lonerB=s.b&~(r(s.b,2)|r(s.b,n-2)|s.a);
 if(lonerA|lonerB){s.a^=lonerA;s.b^=lonerB;k^=(std::popcount(lonerA)+std::popcount(lonerB))&1;}
 if(!(s.a|s.b))return k==0;
 int nodes=size(s);
 if(k>nodes)return false;
 S key=canon(s);
 int known=lookup(key,k);if(known>=0)return known;
 // In each independent summand except the largest, determine the exact nimber.
 // The remaining target is then the original one XOR all those nimbers.
 S c=part(key);
 if(c!=key){
   S rem{key.a^c.a,key.b^c.b};
   if(size(c)>size(rem))std::swap(c,rem);
   bool answer=isvalue(rem,k^getvalue(c));
   record(key,k,answer);return answer;
 }
 // To disprove equality, first search graph options with the same target.
 // Search from occupied ends of the masks, alternating the two vertex classes.
 W a=key.a,b=key.b;
 while(a|b){
  if(a){
   W t=bit(a);a^=t;
   S child{key.a&~(t|r(t,1)|r(t,n-1)),key.b&~t};
   if(isvalue(child,k)){record(key,k,false);return false;}
  }
  if(b){
   W t=bit(b);b^=t;
   S child{key.a&~t,key.b&~(t|r(t,2)|r(t,n-2))};
   if(isvalue(child,k)){record(key,k,false);return false;}
  }
 }
 for(int j=0;j<k;j++)if(isvalue(key,j)){record(key,k,false);return false;}
 record(key,k,true);return true;
}
int main(int argc,char**argv){
 n=std::atoi(argv[1]);if(n<5||n>60)return 2;
 all=(W(1)<<n)-1;
 answers.resize(1ull<<(argc>2?std::atoi(argv[2]):24));
 S us{all&~(3ull|(1ull<<(n-1))),all^1};
 S vs{all^1,all&~(5ull|(1ull<<(n-2)))};
 for(int k=0;k<3;k++){
  bool u=isvalue(us,k);
  std::printf("n=%d outer_eq_%d=%d queries=%llu\n",n,k,u,queries);std::fflush(stdout);
  bool v=isvalue(vs,k);
  std::printf("n=%d inner_eq_%d=%d queries=%llu\n",n,k,v,queries);std::fflush(stdout);
  if(!u&&!v){std::printf("n=%d G=%d\n",n,k);return 0;}
 }
 return 3;
}
