#include <algorithm>
#include <array>
#include <cstdlib>
#include <iostream>
#include <vector>
#include <numeric>
using namespace std;
int p,g,full; vector<int> group,par,anc,f;long long cases,fail,total,counter,shapes; bool emit;
bool solve(int i,int used,int single,int twice){
 if(i==p)return true;
 int a=par[i]>=0?f[par[i]]:anc[-par[i]-1];
 for(int mask=full^used;mask;mask&=mask-1){
  int x=__builtin_ctz(mask),k=abs(x-a);k=min(k,p-k);int b=1<<k;
  if((twice&b)||((single&b)&&k==0))continue;
  f[i]=x;
  if(solve(i+1,used|(1<<x),single|b,twice|(single&b)))return true;
 }
 return false;
}
void test(int index){
 if(index==g){
  // Affine unit scalings preserve the full unsigned block spectrum.
  for(int h=2;h<p;++h){
    if(gcd(p,h)!=1)continue;
    vector<int> a(g);
    for(int i=0;i<g;++i)a[i]=(anc[i]*h)%p;
    for(int i=0,j;i<g;i=j){for(j=i+1;j<g&&group[j]==group[i];j++);sort(a.begin()+i,a.begin()+j);}
    if(a<anc)return;
  }
  cases++;if(solve(0,0,0,0)){
    if(emit){for(int x:f)cout.put(char('a'+x));cout.put('\n');}return;
  }
  fail++;if(fail==1){cout<<"bad ";for(int x:par)cout<<x<<" ";cout<<"anc ";for(int x:anc)cout<<x<<" ";cout<<endl;}return;
 }
 int lo=index&&group[index-1]==group[index]?anc[index-1]:0;
 for(int v=lo;v<(index?p:1);v++){anc[index]=v;test(index+1);}
}
int main(int argc,char**argv){p=atoi(argv[1]);emit=(argc>2);full=(1<<p)-1;
 while(cin>>g){group.resize(g);anc.resize(g);par.resize(p);f.resize(p);for(auto& x:group)cin>>x;for(auto&x:par)cin>>x;
 cases=fail=0;test(0);total+=cases;counter+=fail;shapes++;}
 cerr<<"shapes "<<shapes<<" cases "<<total<<" failures "<<counter<<endl;
}
