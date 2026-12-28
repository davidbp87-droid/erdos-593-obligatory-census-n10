// Second, independent implementation: triples in reverse lex order,
// bridges tested by deleting each incidence and BFS, Berge cycles
// tested by enumerating simple cycles of the Levi graph directly.
#include <bits/stdc++.h>
using namespace std;
int n; vector<array<int,3>> tri; vector<unsigned long long> pm;
vector<int> edges; long long cnt[32]={0};
bool valid(){
 int m=edges.size(), N=n+m;
 vector<vector<int>> adj(N);
 for(int e=0;e<m;e++){int en=n+e; for(int k=0;k<3;k++){int v=tri[edges[e]][k];
   adj[en].push_back(v); adj[v].push_back(en);}}
 // bridge at every edge-node: incidence (en,v) is a bridge iff v
 // unreachable from en after deleting that incidence.
 for(int e=0;e<m;e++){int en=n+e; bool ok=false;
  for(int v:adj[en]){
   vector<int> seen(N,0); queue<int> q; q.push(en); seen[en]=1;
   while(!q.empty()){int u=q.front();q.pop();
    for(int w:adj[u]){ if((u==en&&w==v)||(u==v&&w==en)) continue;
     if(!seen[w]){seen[w]=1;q.push(w);}}}
   if(!seen[v]) ok=true;
  }
  if(!ok) return false;}
 // simple cycles: DFS from each start s, only vertices >= s, close to s
 vector<int> path; vector<int> inpath(N,0);
 function<bool(int,int)> dfs=[&](int s,int u)->bool{
  for(int w:adj[u]){
   if(w==s && (int)path.size()>=4){
     if((int)path.size()%4!=0) return false;
   } else if(w>s && !inpath[w]){
     inpath[w]=1; path.push_back(w);
     if(!dfs(s,w)) return false;
     path.pop_back(); inpath[w]=0;
   }
  }
  return true;
 };
 for(int s=0;s<N;s++){ path={s}; inpath[s]=1;
   if(!dfs(s,s)) return false; inpath[s]=0; }
 return true;
}
void rec(int start, unsigned long long used){
 cnt[edges.size()]++;
 for(int t=start;t<(int)tri.size();t++){
  if(pm[t]&used) continue;
  edges.push_back(t);
  if(valid()) rec(t+1, used|pm[t]);
  edges.pop_back();
 }
}
int main(int argc,char**argv){
 n=atoi(argv[1]);
 int pid[16][16]; int pc=0;
 for(int i=0;i<n;i++)for(int j=i+1;j<n;j++) pid[i][j]=pc++;
 for(int i=n-1;i>=0;i--)for(int j=i-1;j>=0;j--)for(int k=j-1;k>=0;k--){
  tri.push_back({k,j,i});
  pm.push_back((1ULL<<pid[k][j])|(1ULL<<pid[k][i])|(1ULL<<pid[j][i]));
 }
 rec(0,0);
 long long tot=0; for(int i=0;i<32;i++) tot+=cnt[i];
 cout<<"n="<<n<<" total="<<tot<<" by_m:";
 for(int i=0;i<32;i++) if(cnt[i]) cout<<" "<<i<<":"<<cnt[i];
 cout<<"\n";
}
