#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "../../../08_Game_Theory/Alpha_Beta.cpp"
mt19937_64 R(5); int rnd(int a,int b){return uniform_int_distribution<long long>(a,b)(R);}
signed main(){ long long cases=0;
  // ends game: a[], state (l,r); diff = mine - theirs
  for(int it=0;it<3000;it++){ int n=rnd(1,9); vector<ll> a(n); for(auto&x:a) x=rnd(-5,5);
    vector<vector<ll>> dp(n+1,vector<ll>(n+1,0)); for(int len=1;len<=n;len++) for(int l=0;l+len<=n;l++){int r=l+len; dp[l][r]=max(a[l]-dp[l+1][r],a[r-1]-dp[l][r-1]);}
    using S=pair<int,int>;
    for(int memo=0;memo<2;memo++){ Alpha_Beta<S> ab;
      ab.moves=[&](const S&s){ vector<S> v; if(s.first<s.second){ v.push_back({s.first+1,s.second}); v.push_back({s.first,s.second-1}); } return v; };
      ab.eval=[&](const S&s)->ll{return 0;};
      ab.gain=[&](const S&s,const S&c)->ll{ return c.first!=s.first? a[s.first] : a[s.second-1]; };
      if(memo) ab.key=[&](const S&s)->unsigned long long{return s.first*100+s.second;};
      assert(ab.search({0,n})==dp[0][n]);
      // depth-limited, eval 0 at horizon: compare with dp limited
      int D=rnd(0,n); function<ll(int,int,int)> lim=[&](int l,int r,int d)->ll{ if(l==r||d==0) return 0; return max(a[l]-lim(l+1,r,d-1),a[r-1]-lim(l,r-1,d-1)); };
      if(!memo) assert(ab.search({0,n},D)==lim(0,n,D));
      else { auto kk=ab.key; ab.key=[&](const S&s)->unsigned long long{return 0;}; ab.key=nullptr; ab.key=[&,D](const S&s)->unsigned long long{return s.first*100+s.second;}; assert(ab.search({0,n},D)==lim(0,n,D)); }
    } cases++; }
  // tic-tac-toe random positions: plain minimax vs alpha-beta with memo
  for(int it=0;it<300;it++){ string b(9,'.'); int moves=rnd(0,5); char p='X'; 
    auto win=[&](const string&s,char c){ int L[8][3]={{0,1,2},{3,4,5},{6,7,8},{0,3,6},{1,4,7},{2,5,8},{0,4,8},{2,4,6}}; for(auto&l:L) if(s[l[0]]==c&&s[l[1]]==c&&s[l[2]]==c) return true; return false;};
    for(int i=0;i<moves;i++){ vector<int> e; for(int j=0;j<9;j++) if(b[j]=='.') e.push_back(j); if(win(b,'X')||win(b,'O')) break; b[e[rnd(0,e.size()-1)]]=p; p=p=='X'?'O':'X'; }
    struct St{string s; char p;};
    function<ll(string,char)> mm=[&](string s,char c)->ll{ char o=c=='X'?'O':'X'; if(win(s,o)) return -1; ll best=-2; bool any=false; for(int j=0;j<9;j++) if(s[j]=='.'){ any=true; s[j]=c; best=max(best,-mm(s,o)); s[j]='.'; } return any?best:0; };
    Alpha_Beta<St> ab; ab.moves=[&](const St&s){ vector<St> v; char o=s.p=='X'?'O':'X'; if(win(s.s,o)) return v; for(int j=0;j<9;j++) if(s.s[j]=='.'){ St t=s; t.s[j]=s.p; t.p=o; v.push_back(t);} return v; };
    ab.eval=[&](const St&s)->ll{ char o=s.p=='X'?'O':'X'; return win(s.s,o)?-1:0; };
    ab.key=[&](const St&s)->unsigned long long{ unsigned long long h=s.p; for(char c:s.s) h=h*3+(c=='.'?0:c=='X'?1:2); return h; };
    assert(ab.search({b,p})==mm(b,p)); cases++; }
  printf("cases %lld OK\n",cases); }
