#include "pre.h"
#include "05_DP/Slope_Trick.cpp"
mt19937_64 rng(14);
ll R(ll a, ll b){return a+rng()%(b-a+1);}
const int OFF=400, SZ=801;
signed main(){
    int cases=0;
    for(int it=0;it<3000;it++){
        Slope_Trick st; vector<ll> f(SZ,0);
        int ops=R(0,12);
        for(int o=0;o<ops;o++){
            int t=R(0,7); ll a=R(-5,5), b=a+R(0,3);
            vector<ll> g=f;
            if(t==0){ll c=R(-5,5); st.add_const(c); for(auto&v:g)v+=c;}
            if(t==1){st.add_x_minus_a(a); for(int i=0;i<SZ;i++)g[i]+=max(0LL,i-OFF-a);}
            if(t==2){st.add_a_minus_x(a); for(int i=0;i<SZ;i++)g[i]+=max(0LL,a-(i-OFF));}
            if(t==3){st.add_abs(a); for(int i=0;i<SZ;i++)g[i]+=llabs(i-OFF-a);}
            if(t==4){st.prefix_min(); for(int i=1;i<SZ;i++)g[i]=min(g[i],g[i-1]);}
            if(t==5){st.suffix_min(); for(int i=SZ-2;i>=0;i--)g[i]=min(g[i],g[i+1]);}
            if(t==6){st.shift(a); for(int i=0;i<SZ;i++){int j=i-a; g[i]= (j>=0&&j<SZ)?f[j]:LLONG_MAX/4;}}
            if(t==7){st.shift(a,b); for(int i=0;i<SZ;i++){ll m=LLONG_MAX/4; for(int j=i-b;j<=i-a;j++) if(j>=0&&j<SZ)m=min(m,f[j]); g[i]=m;}}
            f=g;
        }
        // compare in the middle range
        ll mn=LLONG_MAX; for(int i=100;i<SZ-100;i++)mn=min(mn,f[i]);
        if(st.get_min()!=mn){printf("FAIL min it=%lld got %lld exp %lld\n",it,st.get_min(),mn);return 1;}
        for(ll x=-50;x<=50;x++) if(st.eval(x)!=f[x+OFF]){printf("FAIL eval x=%lld\n",x);return 1;}
        ll lo=LLONG_MAX,hi=LLONG_MIN; for(int i=100;i<SZ-100;i++) if(f[i]==mn){lo=min(lo,(ll)i-OFF);hi=max(hi,(ll)i-OFF);}
        ll glo=st.argmin_lo(),ghi=st.argmin_hi();
        if(lo==-300) { if(glo!=-Slope_Trick::INF){puts("FAIL lo inf");return 1;} } else if(glo!=lo){printf("FAIL lo got %lld exp %lld\n",glo,lo);return 1;}
        if(hi==300) { if(ghi!=Slope_Trick::INF){puts("FAIL hi inf");return 1;} } else if(ghi!=hi){printf("FAIL hi got %lld exp %lld\n",ghi,hi);return 1;}
        cases++;
    }
    printf("Slope_Trick OK %lld cases\n",cases);
}
