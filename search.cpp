// Search for graphs on 19 vertices whose cycle-length set contains 19.
// Each new mask is appended to witnesses.tsv with an explicit witness graph.
// Usage: ./search SEED TRIALS [witnesses.tsv]
#include <bits/stdc++.h>
using namespace std;
const int N=19;
uint32_t adjm[N]; uint32_t cycmask; long long nodes; const long long CAP=300000; bool aborted;
void dfs(int s,int v,int depth,uint32_t vis){
  if(aborted) return;
  if(++nodes>CAP){aborted=true;return;}
  if(depth>=3 && (adjm[v]>>s &1u)) cycmask |= 1u<<(depth-3);
  if(cycmask==(1u<<17)-1){aborted=true;return;}
  uint32_t cand = adjm[v] & ~vis & (~0u << (s+1));
  while(cand){ int u=__builtin_ctz(cand); cand&=cand-1; dfs(s,u,depth+1,vis|(1u<<u)); if(aborted) return; }
}
bool cycle_mask(const vector<pair<int,int>>& edges, uint32_t &mask){
  memset(adjm,0,sizeof(adjm));
  for(auto [u,v]:edges){ adjm[u]|=1u<<v; adjm[v]|=1u<<u; }
  cycmask=0; nodes=0; aborted=false;
  for(int s=0;s<N && !aborted;s++) dfs(s,s,1,1u<<s);
  mask=cycmask;
  return !aborted || cycmask==(1u<<17)-1;
}
unordered_set<uint32_t> seen;
vector<vector<pair<int,int>>> pool;
ofstream out;
long long tried=0, skipped=0;
void consider(vector<pair<int,int>> edges, const string& src){
  for(auto &e:edges) if(e.first>e.second) swap(e.first,e.second);
  sort(edges.begin(),edges.end());
  edges.erase(unique(edges.begin(),edges.end()),edges.end());
  uint32_t mask; tried++;
  if(!cycle_mask(edges,mask)){skipped++;return;}
  if(!(mask>>16 & 1u)) return;
  if(seen.insert(mask).second){
    pool.push_back(edges);
    out<<hex<<mask<<dec<<"\t"<<src<<"\t";
    for(size_t i=0;i<edges.size();i++){ if(i) out<<","; out<<edges[i].first<<"-"<<edges[i].second; }
    out<<"\n"; out.flush();
  }
}
int main(int argc,char**argv){
  uint64_t seed = argc>1? stoull(argv[1]) : 1;
  long long trials = argc>2? stoll(argv[2]) : 100000;
  string path = argc>3? argv[3] : "witnesses.tsv";
  // load existing
  { ifstream in(path); string line;
    while(getline(in,line)){ if(line.empty()) continue;
      auto t1=line.find('\t'); uint32_t mask=stoul(line.substr(0,t1),nullptr,16); seen.insert(mask);
      auto t2=line.find('\t',t1+1); string es=line.substr(t2+1);
      vector<pair<int,int>> edges; stringstream ss(es); string tok;
      while(getline(ss,tok,',')){ auto d=tok.find('-'); edges.emplace_back(stoi(tok.substr(0,d)),stoi(tok.substr(d+1))); }
      pool.push_back(edges);
    } }
  cerr<<"loaded "<<seen.size()<<" masks\n";
  out.open(path, ios::app);
  mt19937_64 rng(seed);
  // exhaustive fan
  for(int sub=0;sub<(1<<16);sub++){
    vector<pair<int,int>> e;
    for(int i=0;i<17;i++) e.emplace_back(i,i+1);
    e.emplace_back(18,0); e.emplace_back(17,18);
    for(int i=0;i<16;i++) if(sub>>i&1) e.emplace_back(i+1,18);
    consider(e,"fan");
  }
  // exhaustive theta (hubs 0,1, disjoint paths)
  function<void(int,int,vector<int>&)> gen=[&](int rem,int minl,vector<int>& cur){
    if(rem==0){
      if(cur.size()>=2){
        vector<pair<int,int>> e; int nxt=2;
        for(int l:cur){
          if(l==1){ e.emplace_back(0,1); }
          else { int prev=0; for(int i=0;i<l-1;i++){ e.emplace_back(prev,nxt); prev=nxt++; } e.emplace_back(prev,1); }
        }
        if(nxt==N) consider(e,"theta");
      }
      return;
    }
    for(int l=minl;l-1<=rem;l++){
      if(l==1 && !cur.empty() && cur.back()==1) continue;
      cur.push_back(l); gen(rem-(l-1),l,cur); cur.pop_back();
    }
  };
  { vector<int> cur; gen(17,1,cur); }
  // exhaustive circulant C19(1,S), S subset of {2..9}
  for(int sub=0;sub<256;sub++){
    vector<pair<int,int>> e;
    vector<int> dist={1}; for(int d=2;d<=9;d++) if(sub>>(d-2)&1) dist.push_back(d);
    for(int d:dist) for(int i=0;i<N;i++){int j=(i+d)%N; e.emplace_back(min(i,j),max(i,j));}
    consider(e,"circulant");
  }
  cerr<<"after exhaustive: "<<seen.size()<<" masks, tried "<<tried<<"\n";
  vector<pair<int,int>> allchords;
  for(int i=0;i<N;i++) for(int j=i+2;j<N;j++){ if(i==0&&j==N-1) continue; allchords.emplace_back(i,j); }
  vector<pair<int,int>> alledges;
  for(int i=0;i<N;i++) for(int j=i+1;j<N;j++) alledges.emplace_back(i,j);
  auto rnd=[&](int m){ return (int)(rng()%m); };
  for(long long t=0;t<trials;t++){
    int mode=rnd(100);
    vector<pair<int,int>> e;
    string src;
    if(mode<45){ // Hamiltonian cycle + chords, varied count/bias
      src="ham";
      for(int i=0;i<N;i++){int j=(i+1)%N; e.emplace_back(min(i,j),max(i,j));}
      int k; int r=rnd(100);
      if(r<60) k=rnd(13); else if(r<90) k=6+rnd(9); else k=13+rnd(7);
      int bias=rnd(4);
      vector<pair<int,int>> cand=allchords;
      if(bias==1) sort(cand.begin(),cand.end(),[](auto&a,auto&b){return a.second-a.first<b.second-b.first;});
      if(bias==2) sort(cand.begin(),cand.end(),[](auto&a,auto&b){return a.second-a.first>b.second-b.first;});
      // sample k with/without bias: shuffle within prefix weighting by repeated shuffle of first part
      if(bias==0 || bias==3) shuffle(cand.begin(),cand.end(),rng);
      else { // take random from first 2/3 mostly
        shuffle(cand.begin(),cand.begin()+cand.size()*2/3,rng);
        shuffle(cand.begin()+cand.size()*2/3,cand.end(),rng);
      }
      for(int i=0;i<k && i<(int)cand.size();i++) e.push_back(cand[i]);
    } else if(mode<60){ // subdivided core
      src="subdiv";
      int c=5+rnd(7); // 5..11 core vertices 0..c-1
      vector<pair<int,int>> core;
      for(int i=0;i<c;i++){int j=(i+1)%c; core.emplace_back(min(i,j),max(i,j));}
      vector<pair<int,int>> cc;
      for(int i=0;i<c;i++) for(int j=i+2;j<c;j++){ if(i==0&&j==c-1) continue; cc.emplace_back(i,j); }
      shuffle(cc.begin(),cc.end(),rng);
      int extra=rnd(min<int>(cc.size(),8)+1);
      for(int i=0;i<extra;i++) core.push_back(cc[i]);
      int m=core.size(); int budget=N-c; // sum(len-1)
      vector<int> sub(m,0);
      for(int i=0;i<budget;i++) sub[rnd(m)]++;
      int nxt=c;
      for(int i=0;i<m;i++){
        int prev=core[i].first;
        for(int s=0;s<sub[i];s++){ e.emplace_back(min(prev,nxt),max(prev,nxt)); prev=nxt++; }
        e.emplace_back(min(prev,core[i].second),max(prev,core[i].second));
      }
      if(nxt!=N) continue;
    } else if(mode<72){ // two-apex fan
      src="fan2";
      for(int i=0;i<16;i++) e.emplace_back(i,i+1); // path 0..16
      for(int apex=17;apex<=18;apex++){
        e.emplace_back(0,apex); e.emplace_back(16,apex);
        for(int i=1;i<16;i++) if(rng()&1) e.emplace_back(i,apex);
      }
      if(rng()&1) e.emplace_back(17,18);
    } else if(mode<82){ // bipartite Hamiltonian + extra
      src="bip";
      vector<int> order;
      for(int i=0;i<9;i++){order.push_back(i); order.push_back(9+i);}
      order.push_back(18);
      for(int i=0;i<N;i++){int u=order[i],v=order[(i+1)%N]; e.emplace_back(min(u,v),max(u,v));}
      int k=rnd(11); auto cand=alledges; shuffle(cand.begin(),cand.end(),rng);
      for(int i=0;i<k;i++) e.push_back(cand[i]);
    } else if(mode<92 && !pool.empty()){ // mutation of a witness
      src="mut";
      e=pool[rnd(pool.size())];
      int flips=1+rnd(3);
      for(int f=0;f<flips;f++){
        auto ed=alledges[rnd(alledges.size())];
        auto it=find(e.begin(),e.end(),ed);
        if(it==e.end()) e.push_back(ed); else e.erase(it);
      }
    } else { // random sparse graph (may still be Hamiltonian)
      src="rand";
      int m=19+rnd(12); auto cand=alledges; shuffle(cand.begin(),cand.end(),rng);
      for(int i=0;i<m;i++) e.push_back(cand[i]);
    }
    consider(e,src);
    if((t+1)%50000==0) cerr<<t+1<<"/"<<trials<<" masks="<<seen.size()<<" skipped="<<skipped<<"\n";
  }
  cerr<<"done masks="<<seen.size()<<" tried="<<tried<<" skipped="<<skipped<<"\n";
  cout<<seen.size()<<"\n";
}
