#include <array>
#include <vector>
#include <iostream>
#include <cstdint>
#include <algorithm>
#include <cassert>
using namespace std;
using U=__uint128_t;
using L=uint64_t;
using Bits=vector<L>;
const vector<int> P={127,131,137,139,157,163,167,173,191,193,197,199,211,223,227,229,233,239,241,251,257,263,269,271,277,281,283,293};
int dist(long long x,int q){int a=x%q;return min(a,q-a);}
int crt(int r,int s,int p,int m){for(int x=r;x<p*m;x+=p)if(x%m==s)return x;abort();}
bool safe(int q,const array<int,6>& v){for(int k=0;k<=q/2;k++){if(4*dist(1LL*k*v[0],q)<q)continue;int i=1;for(;i<6;i++)if(8*dist(1LL*k*v[i],q)<q)break;if(i==6)return true;}return false;}
struct Lift {
 int p,q,W; array<int,6> r,s; vector<Bits> masks[6]; long long tested=0,bad8=0,checked16=0,bad16=0;
 Lift(int p_,array<int,6> r_):p(p_),q(8*p),W((q/2+64)/64),r(r_) {
  for(int i=0;i<6;i++)for(int a=0;a<8;a++){int v=crt(r[i],a,p,8);Bits b(W);for(int k=0;k<=q/2;k++)if((i?8:4)*dist(1LL*v*k,q)>=q)b[k/64]|=L(1)<<(k%64);masks[i].push_back(move(b));}
 }
 void last(){tested++;array<int,6> v;for(int i=0;i<6;i++)v[i]=crt(r[i],s[i],p,8);if(safe(q,v)){cerr<<"BAD internal q8\n";abort();}bad8++;for(int z=0;z<64;z++){for(int i=0;i<6;i++)v[i]=crt(r[i],s[i]+8*((z>>i)&1),p,16);checked16++;if(!safe(16*p,v)){bad16++;cerr<<"FAIL p="<<p<<" residues";for(int x:v)cerr<<' '<<x;cerr<<'\n';}}}
 // Enumerate all residues mod 8, normalizing first odd to 1 by a CRT unit.
 void rec(int i,bool odd,bool zero,const Bits& b){
  if(i==6){if(odd&&zero){bool any=false;for(L x:b)any|=x!=0;if(!any)last();}return;}
  for(int a=0;a<8;a++){if(!odd&&(a%2)&&a!=1)continue;s[i]=a;Bits c(W);for(int j=0;j<W;j++)c[j]=b[j]&masks[i][a][j];rec(i+1,odd||(a%2),zero||a==0,c);}
 }
 void run(){Bits b(W,~L(0));rec(0,false,false,b);}
};
int main(){long long total5=0,total8=0,total16=0,fail=0;cout<<"p,cover4,cover5,bad8,lifts16,bad16\n";
 for(int p:P){for(int j=2;j*j<=p;j++)assert(p%j);int n=p/2;vector<U>B(n+1);int start=p/4+1,sz=n-start+1;U full=(U(1)<<sz)-1;
  for(int r=1;r<=n;r++)for(int k=start;k<=n;k++)if(8*dist(r*k,p)<p)B[r]|=U(1)<<(k-start);
  long long c4=0,c5=0,b8=0,l16=0,b16=0;
  // Four distinct residues suffice to detect all covers of <=4 (extend with arbitrary masks).
  for(int a=1;a<=n;a++)for(int b=a+1;b<=n;b++)for(int c=b+1;c<=n;c++)for(int d=c+1;d<=n;d++)if((B[a]|B[b]|B[c]|B[d])==full)c4++;
  if(c4){cout<<p<<','<<c4<<",SKIP\n"<<flush;return 1;}
  for(int a=1;a<=n;a++)for(int b=a+1;b<=n;b++)for(int c=b+1;c<=n;c++)for(int d=c+1;d<=n;d++){
   U missing=full&~(B[a]|B[b]|B[c]|B[d]);
   for(int e=d+1;e<=n;e++)if((B[e]&missing)==missing){c5++;Lift x(p,{1,a,b,c,d,e});x.run();b8+=x.bad8;l16+=x.checked16;b16+=x.bad16;}
  }
  cout<<p<<','<<c4<<','<<c5<<','<<b8<<','<<l16<<','<<b16<<'\n'<<flush;total5+=c5;total8+=b8;total16+=l16;fail+=b16;
 }cout<<"TOTAL,0,"<<total5<<','<<total8<<','<<total16<<','<<fail<<'\n';return fail?1:0;}
