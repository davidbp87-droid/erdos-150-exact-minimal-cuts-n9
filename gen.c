// Erdős #150: exact c(n) = max number of minimal vertex cuts (FormalConjectures definition:
// T minimal cut iff G-T not preconnected and G-S preconnected for all proper S<T;
// equivalently G-T disconnected and G-(T-t) connected for every t in T, with empty/singleton
// remainder preconnected) over all graphs on n vertices, by exhaustive unlabeled enumeration.
// Generation: from each unlabeled representative on n vertices add a vertex with every
// neighbor subset; dedupe by canonical form (individualization-refinement, max adjacency
// encoding over leaf orderings). Unlabeled counts must match OEIS A000088:
// n=1..10: 1,2,4,11,34,156,1044,12346,274668,12005168 -- checked in verify.py.
// Usage: ./gen MAXN   (MAXN=9 takes ~20s; MAXN=10 is a long run, see gen10.log)
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <time.h>

static int N; // current graph order for canonical form
static uint32_t ADJ[16];
static uint64_t BESTENC;

// signature compare for refinement
static int sigcmp(int a,int b,int *color){
  if(color[a]!=color[b]) return color[a]-color[b];
  int na[16],nb[16],ca=0,cb=0;
  for(int v=0;v<N;v++){ if(ADJ[a]>>v&1) na[ca++]=color[v]; if(ADJ[b]>>v&1) nb[cb++]=color[v]; }
  // sort na,nb insertion
  for(int i=1;i<ca;i++){int x=na[i],j=i-1;while(j>=0&&na[j]>x){na[j+1]=na[j];j--;}na[j+1]=x;}
  for(int i=1;i<cb;i++){int x=nb[i],j=i-1;while(j>=0&&nb[j]>x){nb[j+1]=nb[j];j--;}nb[j+1]=x;}
  int m=ca<cb?ca:cb;
  for(int i=0;i<m;i++) if(na[i]!=nb[i]) return na[i]-nb[i];
  return ca-cb;
}
static int refine(int *color){ // returns number of cells; color updated to ranks
  while(1){
    int order[16]; for(int i=0;i<N;i++)order[i]=i;
    // insertion sort by signature
    for(int i=1;i<N;i++){int x=order[i],j=i-1;while(j>=0&&sigcmp(order[j],x,color)>0){order[j+1]=order[j];j--;}order[j+1]=x;}
    int newcolor[16],rank=0;
    newcolor[order[0]]=0;
    for(int i=1;i<N;i++){ if(sigcmp(order[i-1],order[i],color)!=0) rank++; newcolor[order[i]]=rank; }
    int cells=rank+1;
    int oldcells=0; {int seen[32]={0}; for(int i=0;i<N;i++) if(!seen[color[i]]){seen[color[i]]=1;oldcells++;}}
    memcpy(color,newcolor,sizeof(int)*N);
    if(cells==oldcells) return cells;
  }
}
static void branch(int *color){
  int cells=refine(color);
  if(cells==N){
    int perm[16]; for(int v=0;v<N;v++) perm[color[v]]=v;
    uint64_t enc=0; int bit=0;
    for(int i=0;i<N;i++) for(int j=i+1;j<N;j++){ if(ADJ[perm[i]]>>perm[j]&1) enc|=1ULL<<bit; bit++; }
    if(enc>BESTENC) BESTENC=enc;
    return;
  }
  // choose smallest nonsingleton cell, tie lowest color
  int cnt[16]={0}; for(int v=0;v<N;v++)cnt[color[v]]++;
  int bestc=-1,bestsz=100;
  for(int c=0;c<cells;c++) if(cnt[c]>1&&cnt[c]<bestsz){bestsz=cnt[c];bestc=c;}
  for(int v=0;v<N;v++) if(color[v]==bestc){
    int c2[16]; memcpy(c2,color,sizeof(int)*N); c2[v]=cells; // unique new color
    branch(c2);
  }
}
static uint64_t canonical(int n,uint32_t *adj){
  N=n; memcpy(ADJ,adj,sizeof(uint32_t)*n); BESTENC=0;
  int color[16]; for(int v=0;v<n;v++) color[v]=__builtin_popcount(adj[v]);
  // compress degree to ranks via refine (sigcmp uses color values, fine)
  branch(color);
  return BESTENC;
}
static int count_cuts(int n,uint32_t *adj){
  int cnt=0,NN=1<<n;
  // conn[S] for all S: flood from lsb
  static unsigned char conn[1<<12];
  conn[0]=1;
  for(int S=1;S<NN;S++){
    int s=__builtin_ctz(S); uint32_t reach=1u<<s;
    while(1){ uint32_t nb=0; uint32_t r=reach; while(r){int u=__builtin_ctz(r);r&=r-1;nb|=adj[u];}
      uint32_t nr=reach|(nb&(uint32_t)S); if(nr==reach)break; reach=nr; }
    conn[S]=(reach==(uint32_t)S);
  }
  for(int T=0;T<NN;T++){
    int rem=(NN-1)^T;
    if(conn[rem]) continue;
    int ok=1;
    for(int t=0;t<n;t++) if(T>>t&1){ if(!conn[rem|(1<<t)]){ok=0;break;} }
    if(ok)cnt++;
  }
  return cnt;
}
// hash set of uint64 with empty sentinel UINT64_MAX (encodings <2^45)
static uint64_t *table; static size_t tmask;
static int insert_enc(uint64_t e){
  size_t h=(e*11400714819323198485ULL)>>(64-21); // will mask below generically
  h&=tmask;
  while(1){ if(table[h]==UINT64_MAX){table[h]=e;return 1;} if(table[h]==e)return 0; h=(h+1)&tmask; }
}
int main(int argc,char**argv){
  int maxn=atoi(argv[1]);
  // representatives for current n: adjacency masks flattened, cap dynamic
  size_t cap=1024, nrep=1;
  uint32_t *reps=malloc(cap*16*sizeof(uint32_t)); memset(reps,0,cap*16*sizeof(uint32_t));
  for(int n=1;n<=maxn;n++){
    // evaluate c(n)
    int best=-1; long long nbest=0; size_t besti=0;
    for(size_t i=0;i<nrep;i++){ int c=count_cuts(n,reps+i*16); if(c>best){best=c;nbest=1;besti=i;} else if(c==best)nbest++; }
    printf("n=%d unlabeled=%zu c=%d maximizers=%lld example_edges:",n,nrep,best,nbest);
    for(int i=0;i<n;i++)for(int j=i+1;j<n;j++) if(reps[besti*16+i]>>j&1) printf(" %d-%d",i,j);
    printf("\n"); fflush(stdout);
    if(n==maxn) break;
    // generate n+1
    size_t tsize=1; while(tsize < nrep*64) tsize<<=1; if(tsize<1<<16)tsize=1<<16;
    table=malloc(tsize*sizeof(uint64_t)); for(size_t i=0;i<tsize;i++)table[i]=UINT64_MAX; tmask=tsize-1;
    size_t cap2=1024,nrep2=0; uint32_t *reps2=malloc(cap2*16*sizeof(uint32_t));
    struct timespec ts0,ts1; clock_gettime(CLOCK_MONOTONIC,&ts0);
    long long cand=0;
    for(size_t i=0;i<nrep;i++){
      uint32_t *adj=reps+i*16;
      for(int S=0;S<(1<<n);S++){
        uint32_t adj2[16]={0};
        for(int v=0;v<n;v++){ adj2[v]=adj[v]; if(S>>v&1){adj2[v]|=1u<<n; adj2[n]|=1u<<v;} }
        uint64_t enc=canonical(n+1,adj2); cand++;
        if(insert_enc(enc)){
          if(nrep2==cap2){cap2*=2;reps2=realloc(reps2,cap2*16*sizeof(uint32_t));}
          uint32_t *dst=reps2+nrep2*16; memset(dst,0,16*sizeof(uint32_t));
          int bit=0; for(int a=0;a<n+1;a++)for(int b=a+1;b<n+1;b++){ if(enc>>bit&1){dst[a]|=1u<<b;dst[b]|=1u<<a;} bit++; }
          nrep2++;
        }
      }
    }
    clock_gettime(CLOCK_MONOTONIC,&ts1);
    double dt=(ts1.tv_sec-ts0.tv_sec)+(ts1.tv_nsec-ts0.tv_nsec)/1e9;
    printf("  gen n=%d candidates=%lld reps=%zu time=%.1fs\n",n+1,cand,nrep2,dt); fflush(stdout);
    free(table); free(reps); reps=reps2; nrep=nrep2; cap=cap2;
  }
  return 0;
}
