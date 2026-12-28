#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int n, T, tri[200][3];
unsigned long long pairmask[200];
long long cnt[32]; long long sup[32]; long long nodes=0; int vmask=0;
int edges[32]; int m=0;
// Levi graph nodes: 0..n-1 points, n..n+m-1 edge-nodes
int adj[64][64], deg_[64];
int disc[64], low[64], timer_, isbridge[64][64];
void dfsb(int u,int parent){
 disc[u]=low[u]=++timer_;
 for(int i=0;i<deg_[u];i++){int v=adj[u][i]; if(v==parent) continue;
  if(disc[v]){ if(disc[v]<low[u]) low[u]=disc[v]; }
  else { dfsb(v,u); if(low[v]<low[u]) low[u]=low[v];
   if(low[v]>disc[u]){isbridge[u][v]=isbridge[v][u]=1;} } }
}
// check criterion for current edges[0..m-1] (linearity ensured by caller)
int valid(void){
 int N=n+m;
 for(int i=0;i<N;i++){deg_[i]=0; disc[i]=0; for(int j=0;j<N;j++) isbridge[i][j]=0;}
 for(int e=0;e<m;e++){int en=n+e;
  for(int k=0;k<3;k++){int v=tri[edges[e]][k];
   adj[en][deg_[en]++]=v; adj[v][deg_[v]++]=en;}}
 // bridges
 timer_=0;
 for(int i=0;i<N;i++) if(!disc[i]) dfsb(i,-1);
 for(int e=0;e<m;e++){int en=n+e, ok=0;
  for(int i=0;i<deg_[en];i++) if(isbridge[en][adj[en][i]]) ok=1;
  if(!ok) return 0;}
 // Berge cycles even: fundamental cycles of BFS/DFS tree divisible by 4
 int parent[64], depth[64], seen[64]={0};
 for(int s=0;s<N;s++) if(!seen[s]){
  int stack[64], sp=0; stack[sp++]=s; seen[s]=1; parent[s]=-1; depth[s]=0;
  int order[64], oc=0;
  while(sp){int u=stack[--sp]; order[oc++]=u;
   for(int i=0;i<deg_[u];i++){int v=adj[u][i];
    if(!seen[v]){seen[v]=1; parent[v]=u; depth[v]=depth[u]+1; stack[sp++]=v;}}}
  // for each adjacency, if not tree edge, compute cycle length via LCA
  for(int oi=0;oi<oc;oi++){int u=order[oi];
   for(int i=0;i<deg_[u];i++){int v=adj[u][i];
    if(parent[u]==v||parent[v]==u) continue;
    if(u>v) continue;
    int a=u,b=v, len=1;
    while(depth[a]>depth[b]){a=parent[a];len++;}
    while(depth[b]>depth[a]){b=parent[b];len++;}
    while(a!=b){a=parent[a];b=parent[b];len+=2;}
    if(len%4!=0) return 0;
   }}}
 return 1;
}
void rec(int start, unsigned long long used){
 cnt[m]++; sup[__builtin_popcount(vmask)]++; nodes++;
 for(int t=start;t<T;t++){
  if(pairmask[t]&used) continue;
  edges[m++]=t; int old=vmask; vmask|= (1<<tri[t][0])|(1<<tri[t][1])|(1<<tri[t][2]);
  if(valid()) rec(t+1, used|pairmask[t]);
  vmask=old; m--;
 }
}
int main(int argc,char**argv){
 n=atoi(argv[1]); T=0;
 int pid[16][16]; int pc=0;
 for(int i=0;i<n;i++)for(int j=i+1;j<n;j++) pid[i][j]=pc++;
 for(int i=0;i<n;i++)for(int j=i+1;j<n;j++)for(int k=j+1;k<n;k++){
  tri[T][0]=i;tri[T][1]=j;tri[T][2]=k;
  pairmask[T]=(1ULL<<pid[i][j])|(1ULL<<pid[i][k])|(1ULL<<pid[j][k]);
  T++;}
 if(pc>63){fprintf(stderr,"too many pairs\n");return 1;}
 rec(0,0);
 long long tot=0; for(int i=0;i<32;i++) tot+=cnt[i];
 printf("n=%d total=%lld nodes=%lld by_m:",n,tot,nodes);
 for(int i=0;i<32;i++) if(cnt[i]) printf(" %d:%lld",i,cnt[i]);
 printf("\nby_support:"); for(int i=0;i<32;i++) if(sup[i]) printf(" %d:%lld",i,sup[i]); printf("\n");
 return 0;
}
