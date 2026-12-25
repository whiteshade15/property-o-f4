// Search program used to find f4_52.txt (n=8, m=52, seed 603, tenure 15):  g++ -O3 -o search search.cpp && ./search 8 52 603 120 15
// cover all n! linear orders by m oriented 4-tuples (one orientation per 4-set). weighted swap local search.
#include <bits/stdc++.h>
using namespace std;
int n,k=4,m; mt19937_64 rng;
int main(int argc,char**argv){
  n=atoi(argv[1]);m=atoi(argv[2]);uint64_t seed=atoll(argv[3]);double secs=atof(argv[4]);int ten=atoi(argv[5]); if(argc>6)k=atoi(argv[6]);
  rng.seed(seed);
  vector<int> p(n); iota(p.begin(),p.end(),0); vector<vector<int>> perms; do perms.push_back(p); while(next_permutation(p.begin(),p.end()));
  int P=perms.size();
  // position of each vertex in each perm
  vector<array<int,12>> posn(P); for(int i=0;i<P;i++) for(int j=0;j<n;j++) posn[i][perms[i][j]]=j;
  // edges: ordered k-tuples of distinct vertices; set id = bitmask
  vector<vector<int>> E; vector<int> setid; map<int,int> sid;
  vector<int> t(k);
  function<void(int,int)> gen=[&](int d,int used){ if(d==k){E.push_back(t);int s=used; if(!sid.count(s)){int c=sid.size();sid[s]=c;} setid.push_back(sid[s]); return;} for(int v=0;v<n;v++) if(!(used>>v&1)){t[d]=v;gen(d+1,used|1<<v);} };
  gen(0,0); int NE=E.size(), NS=sid.size();
  vector<vector<int>> cov(NE);
  for(int e=0;e<NE;e++) for(int i=0;i<P;i++){bool ok=true;for(int j=0;j+1<k;j++) if(posn[i][E[e][j]]>posn[i][E[e][j+1]]){ok=false;break;} if(ok) cov[e].push_back(i);}
  // map: for perm i and set s, the edge consistent = orientation by perm
  fprintf(stderr,"n=%d P=%d NE=%d NS=%d per-edge %zu\n",n,P,NE,NS,cov[0].size());
  vector<int> c(P,0); vector<long long> w(P,1); vector<int> sol; vector<int> setused(NS,-1); vector<long long> tabu(NE,0);
  auto addE=[&](int e){sol.push_back(e);setused[setid[e]]=e;for(int i:cov[e])c[i]++;};
  auto remE=[&](int idx){int e=sol[idx];sol[idx]=sol.back();sol.pop_back();setused[setid[e]]=-1;for(int i:cov[e])c[i]--;};
  while((int)sol.size()<m){int e=rng()%NE; if(setused[setid[e]]<0) addE(e);}
  int best=INT_MAX; auto t0=chrono::steady_clock::now(); vector<int> unc;
  for(long long it=1;;it++){
    if((it&63)==0&&chrono::duration<double>(chrono::steady_clock::now()-t0).count()>secs)break;
    unc.clear(); for(int i=0;i<P;i++) if(!c[i]) unc.push_back(i);
    if((int)unc.size()<best){best=unc.size();fprintf(stderr,"it %lld unc %d\n",it,best);}
    if(unc.empty()){printf("# FOUND n=%d k=%d m=%d seed %llu\n",n,k,m,(unsigned long long)seed);for(int e:sol){for(int j=0;j<k;j++)printf("%d ",E[e][j]+1);printf("\n");}return 0;}
    int pi=unc[rng()%unc.size()];
    // candidates: edges consistent with perm pi = each k-subset in perm order
    vector<int> cands; for(int e=0;e<NE;e++){bool ok=true;for(int j=0;j+1<k;j++) if(posn[pi][E[e][j]]>posn[pi][E[e][j+1]]){ok=false;break;} if(ok) cands.push_back(e);}
    // loss of each sol edge
    vector<long long> loss(sol.size()); for(size_t r=0;r<sol.size();r++){long long L=0;for(int i:cov[sol[r]]) if(c[i]==1)L+=w[i];loss[r]=L;}
    long long bd=LLONG_MAX; int bc=-1,br=-1,nb=0;
    for(int e:cands){ if(tabu[e]>it)continue; long long g=0; for(int i:cov[e]) if(!c[i]) g+=w[i];
      int forced=setused[setid[e]]; // must remove other orientation if present
      for(size_t r=0;r<sol.size();r++){ if(forced>=0 && sol[r]!=forced) continue; long long d=loss[r]-g; // approx (ignores overlap)
        if(d<bd){bd=d;bc=e;br=r;nb=1;} else if(d==bd && rng()%(++nb)==0){bc=e;br=r;} } }
    if(bc<0)continue;
    if(bd>=0) for(int i:unc) w[i]++;
    int old=sol[br]; remE(br); tabu[old]=it+ten+rng()%ten; addE(bc);
  }
  printf("# n=%d m=%d seed %llu best uncovered %d\n",n,m,(unsigned long long)seed,best);
}
