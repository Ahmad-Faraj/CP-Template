#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "../../../04_Graphs/Stable_Marriage.cpp"
mt19937 rng(6);
int R(int a,int b){return rng()%(b-a+1)+a;}
int n,m; vector<vector<int>> rp,rr; // rank, big = unacceptable
const int BIG=1000;
bool stable(vector<int>&mp,vector<int>&mr){
    for(int i=1;i<=n;i++) if(mp[i]&&(rp[i][mp[i]]>=BIG||rr[mp[i]][i]>=BIG)) return false;
    for(int i=1;i<=n;i++)for(int j=1;j<=m;j++){
        if(rp[i][j]>=BIG||rr[j][i]>=BIG||mp[i]==j) continue;
        bool pi = !mp[i] || rp[i][j]<rp[i][mp[i]];
        bool pj = !mr[j] || rr[j][i]<rr[j][mr[j]];
        if(pi&&pj) return false;
    }
    return true;
}
vector<int> bestp; vector<int> mp,mr;
void rec(int i){
    if(i>n){ if(stable(mp,mr)) for(int k=1;k<=n;k++){int v=mp[k]?rp[k][mp[k]]:BIG; bestp[k]=min(bestp[k],v);} return;}
    mp[i]=0; rec(i+1);
    for(int j=1;j<=m;j++) if(!mr[j]&&rp[i][j]<BIG&&rr[j][i]<BIG){mp[i]=j;mr[j]=i;rec(i+1);mr[j]=0;mp[i]=0;}
}
signed main(){
    int cases=0;
    for(int it=0;it<20000;it++){
        n=R(0,5); m=R(0,5); bool full=it%2;
        Stable_Marriage sm(n,m); rp.assign(n+1,vector<int>(m+1,BIG)); rr.assign(m+1,vector<int>(n+1,BIG));
        for(int i=1;i<=n;i++){vector<int> l(m); iota(l.begin(),l.end(),1); shuffle(l.begin(),l.end(),rng); if(!full) l.resize(R(0,m));
            sm.pref_p[i].assign(l.begin(),l.end()); for(int k=0;k<(int)l.size();k++) rp[i][l[k]]=k;}
        for(int j=1;j<=m;j++){vector<int> l(n); iota(l.begin(),l.end(),1); shuffle(l.begin(),l.end(),rng); if(!full) l.resize(R(0,n));
            sm.pref_r[j].assign(l.begin(),l.end()); for(int k=0;k<(int)l.size();k++) rr[j][l[k]]=k;}
        sm.solve();
        vector<int> MP(sm.match_p.begin(),sm.match_p.end()), MR(sm.match_r.begin(),sm.match_r.end());
        bool bad=(int)MP.size()!=n+1||(int)MR.size()!=m+1;
        if(!bad){ for(int i=1;i<=n;i++) if(MP[i]&&MR[MP[i]]!=i) bad=true;
            for(int j=1;j<=m;j++) if(MR[j]&&MP[MR[j]]!=j) bad=true;
            if(!bad&&!stable(MP,MR)) bad=true;
            bestp.assign(n+1,BIG); mp.assign(n+1,0); mr.assign(m+1,0); rec(1);
            for(int i=1;i<=n&&!bad;i++){int v=MP[i]?rp[i][MP[i]]:BIG; if(v!=bestp[i]) bad=true;}
        }
        if(bad){printf("FAIL n=%lld m=%lld\n",n,m);return 1;}
        cases++;
    }
    printf("OK %lld\n",cases);
}
