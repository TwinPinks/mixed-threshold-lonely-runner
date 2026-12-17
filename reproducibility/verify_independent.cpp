// Second verifier: allowed-set intersections, no parity normalization,
// time-major CRT table, direct time checks for surviving lifts.
#include <array>
#include <vector>
#include <iostream>
#include <cstdint>
#include <algorithm>
#include <cstdlib>
using namespace std;
using U=__uint128_t;
const int P[]={127,131,137,139,157,163,167,173,191,193,197,199,211,223,227,229,233,239,241,251,257,263,269,271,277,281,283,293};
int fold(int x,int q){int r=x%q;return r<=q/2?r:q-r;}
int join(int r,int s,int p,int m){int x=s;while(x%p!=r)x+=m;return x;}
bool direct(int q,const array<int,6>& v){for(int k=1;k<=q/2;k++){int i=0;while(i<6&&(i?8:4)*fold(k*v[i],q)>=q)i++;if(i==6)return true;}return false;}
struct Test {
 int p,q;array<int,6> r,s;vector<array<unsigned char,6>> time;long long bad=0,lifts=0,fail=0;
 Test(int p_,array<int,6> r_):p(p_),q(8*p),r(r_) {
  array<array<int,8>,6> val;for(int i=0;i<6;i++)for(int j=0;j<8;j++)val[i][j]=join(r[i],j,p,8);
  for(int k=1;k<=q/2;k++){
   array<unsigned char,6> a{};bool use=true;
   for(int i=0;i<6;i++){for(int j=0;j<8;j++)if((i?8:4)*fold(k*val[i][j],q)>=q)a[i]|=1u<<j;if(!a[i]){use=false;break;}}
   if(use)time.push_back(a);
  }
 }
 void leaf(){
  array<unsigned char,6> b;for(int i=0;i<6;i++)b[i]=1u<<s[i];
  for(size_t j=0;j<time.size();j++){
   auto& a=time[j];if((a[0]&b[0])&&(a[1]&b[1])&&(a[2]&b[2])&&(a[3]&b[3])&&(a[4]&b[4])&&(a[5]&b[5])){if(j)swap(time[0],time[j]);return;}
  }
  bad++;array<int,6> v;for(int i=0;i<6;i++)v[i]=join(r[i],s[i],p,8);if(direct(q,v))abort();
  for(int z=0;z<64;z++){for(int i=0;i<6;i++)v[i]=join(r[i],s[i]+8*((z>>i)&1),p,16);lifts++;if(!direct(16*p,v)){fail++;cerr<<"counterexample "<<p<<'\n';}}
 }
 void rec(int i,bool odd,bool zero){if(i==6){if(odd&&zero)leaf();return;}for(int a=0;a<8;a++){s[i]=a;rec(i+1,odd||(a&1),zero||!a);}}
};
int main(){long long t5=0,t8=0,t16=0,tf=0;cout<<"p,cover4,cover5,raw_bad8,raw_lifts16,bad16\n";
 for(int p:P){int n=p/2,start=p/4+1;vector<U>A(n+1);for(int r=1;r<=n;r++)for(int k=start;k<=n;k++)if(8*fold(k*r,p)>=p)A[r]|=U(1)<<(k-start);
  long long c4=0,c5=0,b8=0,l16=0,f16=0;
  for(int a=1;a<=n;a++)for(int b=a+1;b<=n;b++)for(int c=b+1;c<=n;c++){
   U x=A[a]&A[b]&A[c];for(int d=c+1;d<=n;d++){U y=x&A[d];if(!y)c4++;for(int e=d+1;e<=n;e++)if(!(y&A[e])){c5++;Test t(p,{1,a,b,c,d,e});t.rec(0,false,false);b8+=t.bad;l16+=t.lifts;f16+=t.fail;}}
  }
  cout<<p<<','<<c4<<','<<c5<<','<<b8<<','<<l16<<','<<f16<<'\n'<<flush;if(c4||f16)return 1;t5+=c5;t8+=b8;t16+=l16;tf+=f16;
 }cout<<"TOTAL,0,"<<t5<<','<<t8<<','<<t16<<','<<tf<<'\n';return 0;}
