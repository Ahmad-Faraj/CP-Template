#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "../../../10_Misc/Knight_Moves.cpp"
mt19937_64 R(12); int rnd(int a,int b){return uniform_int_distribution<long long>(a,b)(R);}
signed main(){ long long cases=0;
  int N=201, C=100; auto d=Knight_Moves::bfs(N,N,C,C);
  for(int i=0;i<N;i++) for(int j=0;j<N;j++) if(abs(i-C)<=40&&abs(j-C)<=40){ assert(Knight_Moves::infinite(C,C,i,j)==d[i][j]); assert(Knight_Moves::infinite(i-C+(ll)1e18-100,j-C,(ll)1e18-100,0)==d[i][j]); cases++; }
  // bounded boards: bfs vs brute bellman-like
  for(int it=0;it<3000;it++){ int n=rnd(1,6),m=rnd(1,6); vector<string> g(n,string(m,'.')); bool walls=rnd(0,1); if(walls) for(auto&s:g) for(auto&c:s) if(rnd(0,3)==0) c='#';
    int r=rnd(0,n-1),c=rnd(0,m-1); auto D= walls? Knight_Moves::bfs(n,m,r,c,g) : Knight_Moves::bfs(n,m,r,c);
    vector<vector<int>> E(n,vector<int>(m,-1)); if(g[r][c]!='#'||!walls){ E[r][c]=0; bool ch=true; while(ch){ ch=false; for(int i=0;i<n;i++) for(int j=0;j<m;j++) if(E[i][j]>=0) for(int a=-2;a<=2;a++) for(int b=-2;b<=2;b++) if(abs(a*b)==2){ int x=i+a,y=j+b; if(x<0||y<0||x>=n||y>=m) continue; if(walls&&g[x][y]=='#') continue; if(E[x][y]<0||E[x][y]>E[i][j]+1){E[x][y]=E[i][j]+1; ch=true;} } } }
    assert(D==E); cases++; }
  printf("cases %lld OK\n",cases); }
