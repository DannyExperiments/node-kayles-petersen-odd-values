#include <bits/stdc++.h>
#include <unistd.h>
#include <sys/resource.h>
using namespace std;
using U=__uint128_t;
using D=uint64_t;
using W=uint32_t;
static inline int countb(U x){return __builtin_popcountll((D)x)+__builtin_popcountll((D)(x>>64));}
static inline int first(U x){return (D)x?__builtin_ctzll((D)x):64+__builtin_ctzll((D)(x>>64));}
static inline U low(int n){return n==128?~U(0):(U(1)<<n)-1;}
static inline D rev(D x){
 x=__builtin_bswap64(x);
 x=((x&0x5555555555555555ull)<<1)|((x>>1)&0x5555555555555555ull);
 x=((x&0x3333333333333333ull)<<2)|((x>>2)&0x3333333333333333ull);
 return ((x&0x0f0f0f0f0f0f0f0full)<<4)|((x>>4)&0x0f0f0f0f0f0f0f0full);
}
struct Entry{D lo,hi; W absent; int16_t exact; uint16_t weight;};
struct Solver{
 bool gp; int n,rows,total; U all,top,bottom,ring; int cache_bits;
 vector<Entry> table; U del[128]{},perm[4][16][256]{};
 unsigned long long calls=0, q=0, hits=0,replace=0;
 double start=clock()/double(CLOCKS_PER_SEC);
 Solver(bool gp_,int r,int c,int bits):gp(gp_),n(c),rows(r),total(r*c),all(low(total)),ring(low(c)),cache_bits(bits),table(size_t(1)<<bits){
  if(total>128||n<1||(gp&&(n<5||n>63)))throw runtime_error("unsupported dimension");
  if(!gp){top=bottom=0;for(int j=0;j<n;j++){top|=U(1)<<(rows*j);bottom|=U(1)<<(rows*j+rows-1);}}
  for(int v=0;v<total;v++){
   U z=U(1)<<v;del[v]=z|neighbors(z);
   if(gp&&countb(del[v])!=4)throw runtime_error("not cubic");
   if(!gp){int i=v%rows,j=v/rows;
    for(int p=0;p<4;p++)for(int x=0;x<256;x++)if((x>>(v%8))&1)
      perm[p][v/8][x]|=U(1)<<((p&1?rows-1-i:i)+rows*(p&2?n-1-j:j));
   }
  }
 }
 inline D rol(D a,int k)const{return ((a<<k)|(a>>(n-k)))&(D)ring;}
 inline U neighbors(U s)const{
  if(!gp)return ((s<<rows)|(s>>rows)|((s&~bottom)<<1)|((s&~top)>>1))&all;
  D a=s&ring,b=s>>n;
  return (rol(a,1)|rol(a,n-1)|b)|(U(rol(b,2)|rol(b,n-2)|a)<<n);
 }
 inline U flood(U s)const{U c=s&-s, old;do{old=c;c|=s&neighbors(c);}while(old!=c);return c;}
 inline U orient(D a,D b)const{
  // For a mixed set of nonempty columns choose the first nonempty after an empty;
  // this equivariant candidate set includes a representative from every orbit.
  D used=a|b,starts=used&~rol(used,1)&ring;
  if(!starts) starts=used;
  U best=~U(0);
  for(;starts;starts&=starts-1){int k=first(starts);U x=rol(a,n-k)|(U(rol(b,n-k))<<n);best=min(best,x);}
  return best;
 }
 inline U canonical(U s)const{
  if(gp){D a=s&ring,b=s>>n;return min(orient(a,b),orient(rev(a)>>(64-n),rev(b)>>(64-n)));}
  U best=~U(0);for(int p=0;p<4;p++){U z=0,x=s;for(int j=0;x;j++,x>>=8)z|=perm[p][j][x&255];z>>=(first(z)/rows)*rows;best=min(best,z);}return best;
 }
 inline Entry& slot(U key){
  D h=(D)key^(D(key>>64)*0x9e3779b97f4a7c15ull);h^=h>>30;h*=0xbf58476d1ce4e5b9ull;h^=h>>27;h*=0x94d049bb133111ebull;h^=h>>31;
  size_t i=(h&(table.size()-1))&~size_t(3),pick=i;
  for(size_t j=i;j<i+4;j++){Entry&e=table[j];if(e.lo==(D)key&&e.hi==(D)(key>>64))return e;if(!e.lo&&!e.hi)return e;if(e.weight<table[pick].weight)pick=j;}
  return table[pick];
 }
 void save(U key,int k,bool val){
  Entry&e=slot(key);
  if(e.lo!=(D)key||e.hi!=(D)(key>>64)){if(e.lo||e.hi)replace++;e={(D)key,(D)(key>>64),0,-1,(uint16_t)countb(key)};}
  if(val)e.exact=k;else if(k<32)e.absent|=(W(1)<<k);
 }
 bool one(U s,int k){
  if((s&(s-1))==0)return k==1;
  if(countb(s)==2)return k==1; // connected two-vertex graph
  if(k>countb(s))return false;
  U key=canonical(s);Entry&e=slot(key);
  if(e.lo==(D)key&&e.hi==(D)(key>>64)){
   if(e.exact>=0){hits++;return e.exact==k;}
   if(k<32&&(e.absent&(W(1)<<k))){hits++;return false;}
  }
  // A win is witnessed by a board move or by reducing the heap.
  for(U z=s;z;z&=z-1){
   if(equal(s&~del[first(z)],k)){save(key,k,false);return false;}
  }
  for(int j=0;j<k;j++){
   if(one(s,j))return false; // subcall stored the exact value
  }
  save(key,k,true);return true;
 }
 int exactOne(U c){for(int j=0;;j++)if(one(c,j))return j;}
 bool equal(U s,int k){
  calls++;
  if((calls&((1u<<24)-1))==0){struct rusage ru{};getrusage(RUSAGE_SELF,&ru);cerr<<"checkpoint calls="<<calls<<" cpu_s="<<clock()/double(CLOCKS_PER_SEC)-start<<" maxrss_kib="<<ru.ru_maxrss<<" evictions="<<replace<<"\n";}
  if(!s)return k==0;
  U c=flood(s);if(c==s)return one(c,k);
  U largest=c;s^=c;
  while(s){c=flood(s);s^=c;if(countb(c)>countb(largest))swap(c,largest);k^=exactOne(c);}
  return one(largest,k);
 }
 int exact(U s){for(int j=0;;j++)if(equal(s,j))return j;}
 bool raw(U s,int k){for(U z=s;z;z&=z-1)if(raw(s&~del[first(z)],k))return false;for(int j=0;j<k;j++)if(raw(s,j))return false;return true;}
};
int main(int ac,char**av){try{
 if(ac<5)return 2;
 string kind=av[1];int r=stoi(av[2]),n=stoi(av[3]),bits=stoi(av[4]);
 Solver s(kind=="gp"||kind=="control",r,n,bits);cerr<<"begin pid="<<getpid()<<" type="<<kind<<" vertices="<<s.total<<" table_MiB="<<(s.table.size()*sizeof(Entry)/(1<<20))<<"\n";
 if(kind=="control"){
  unsigned tests=0;for(U z=0;z<=s.all;z++)for(int k=0;k<4;k++){if(s.equal(z,k)!=s.raw(z,k))throw runtime_error("raw discrepancy");tests++;}
  cout<<"raw comparisons="<<tests<<" positive singleton+1="<<s.equal(1,1)<<" negative empty+1="<<s.equal(0,1)<<" full+0(wrong)="<<s.equal(s.all,0)<<" full+1(correct)="<<s.equal(s.all,1)<<"\n";
 }else if(kind=="gp"){
  // Rotation around the rim leaves two possible first moves.
  int ans=-1;for(int k=0;k<=2;k++){
   bool a=s.equal(s.all&~s.del[0],k);cout<<"GP "<<n<<" heap "<<k<<" outer_child_loses "<<a<<endl;
   bool b=s.equal(s.all&~s.del[n],k);cout<<"GP "<<n<<" heap "<<k<<" inner_child_loses "<<b<<endl;
   if(!a&&!b){ans=k;break;}
  }if(ans<0)throw runtime_error("root mex exceeds number of move orbits");
  cout<<"RESULT gp "<<n<<" "<<ans<<endl;
 }else{int result=s.exact(s.all);cout<<"RESULT grid "<<r<<" "<<n<<" "<<result<<endl;}
 cerr<<"end calls="<<s.calls<<" hits="<<s.hits<<" evictions="<<s.replace<<" cpu_s="<<clock()/double(CLOCKS_PER_SEC)-s.start<<"\n";
 }catch(exception&e){cerr<<e.what()<<"\n";return 3;} }
