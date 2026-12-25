// Independent cross-check: exhaustive labeled enumeration, literal component definition.
// Usage: ./brute_labeled n   (feasible n<=7)
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <stdlib.h>
// count minimal cuts (FC def) for graph adjacency bitmasks adj[n]
int count_cuts(int n, uint32_t *adj){
 int cnt=0; int N=1<<n;
 for(int T=0;T<N;T++){
   int rem=((N-1)^T);
   if(__builtin_popcount(rem)<2) continue;
   // components of rem
   int comp[16]; for(int i=0;i<n;i++) comp[i]=-1;
   int nc=0;
   for(int s=0;s<n;s++) if((rem>>s&1)&&comp[s]<0){
     int stack[16],sp=0; stack[sp++]=s; comp[s]=nc;
     while(sp){int u=stack[--sp]; uint32_t nb=adj[u]&rem; while(nb){int v=__builtin_ctz(nb); nb&=nb-1; if(comp[v]<0){comp[v]=nc; stack[sp++]=v;}}}
     nc++;
   }
   if(nc<2) continue;
   int ok=1;
   for(int t=0;t<n&&ok;t++) if(T>>t&1){
     // t must have neighbor in every component
     int seen=0; uint32_t nb=adj[t]&rem; while(nb){int v=__builtin_ctz(nb); nb&=nb-1; seen|=1<<comp[v];}
     if(seen!= (1<<nc)-1) ok=0;
   }
   if(ok) cnt++;
 }
 return cnt;
}
int main(int argc,char**argv){
 int n=atoi(argv[1]);
 int pairs[64][2],m=0;
 for(int i=0;i<n;i++)for(int j=i+1;j<n;j++){pairs[m][0]=i;pairs[m][1]=j;m++;}
 uint64_t total=1ULL<<m; int best=-1; uint64_t bestmask=0; long long nbest=0;
 for(uint64_t mask=0;mask<total;mask++){
   uint32_t adj[16]={0};
   for(int e=0;e<m;e++) if(mask>>e&1){int i=pairs[e][0],j=pairs[e][1]; adj[i]|=1u<<j; adj[j]|=1u<<i;}
   int c=count_cuts(n,adj);
   if(c>best){best=c;bestmask=mask;nbest=1;} else if(c==best)nbest++;
 }
 printf("n=%d c=%d labeled_maximizers=%lld example_mask=%llu\n",n,best,nbest,(unsigned long long)bestmask);
 // print example edges
 for(int e=0;e<m;e++) if(bestmask>>e&1) printf("%d-%d ",pairs[e][0],pairs[e][1]);
 printf("\n");
 return 0;
}
