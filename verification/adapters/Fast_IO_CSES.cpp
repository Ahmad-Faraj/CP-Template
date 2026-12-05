// CSES1646: buffered reads and writes of integer range sums.
#include "../../10_Misc/Fast_IO.cpp"
signed main(){long long n,q;fast_io::read(n);fast_io::read(q);std::vector<long long>p(n+1);for(long long i=1,x;i<=n;i++){fast_io::read(x);p[i]=p[i-1]+x;}while(q--){long long l,r;fast_io::read(l);fast_io::read(r);fast_io::write(p[r]-p[l-1]);}}
