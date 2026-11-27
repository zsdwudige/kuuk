// Independent certificate verifier. Reads shapes from a file and raw witnesses from stdin.
#include <algorithm>
#include <fstream>
#include <iostream>
#include <numeric>
#include <stdexcept>
#include <string>
#include <vector>
using namespace std;
int p,g;long long seen,forms;
vector<int> typ,par,a;
void verify(){
 string s;if(!getline(cin,s)||int(s.size())!=p)throw runtime_error("missing record");
 vector<int> freq(p),edge(p/2+1),v(p);
 for(int i=0;i<p;i++){
  v[i]=s[i]-'a';if(v[i]<0||v[i]>=p||freq[v[i]]++)throw runtime_error("vertex");
  int parent=par[i]<0?a[-par[i]-1]:v.at(par[i]);
  int d=(v[i]-parent+p)%p;++edge[min(d,p-d)];
 }
 for(int d=0;d<=p/2;d++)if(edge[d]!=(d?2:1))throw runtime_error("edge");
 ++seen;
}
void anchors(int i){
 if(i<g){
  int lb=i&&typ[i]==typ[i-1]?a[i-1]:0;
  for(int z=lb;z<(!i?1:p);z++){a[i]=z;anchors(i+1);}
  return;
 }
 for(int u=2;u<p;u++)if(gcd(u,p)==1){
  vector<int> b=a;for(auto& x:b)x=u*x%p;
  for(int l=0;l<g;){int r=l+1;while(r<g&&typ[r]==typ[l])r++;sort(b.begin()+l,b.begin()+r);l=r;}
  if(b<a)return;
 }
 verify();
}
int main(int argc,char**argv){
 p=stoi(argv[1]);ifstream shapes(argv[2]);if(!shapes)throw runtime_error("input");
 while(shapes>>g){++forms;typ.resize(g);a.resize(g);par.resize(p);
 for(auto& x:typ)shapes>>x;
 for(int i=0;i<p;i++){shapes>>par[i];if(par[i]>=i||par[i]<-g)throw runtime_error("parent");}
 anchors(0);}
 string extra;if(getline(cin,extra))throw runtime_error("excess records");
 cout<<p<<" : verified "<<forms<<" forests and "<<seen<<" explicit simultaneous assignments"<<endl;
}
