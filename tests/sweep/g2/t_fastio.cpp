#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "../../../10_Misc/Fast_IO.cpp"
using ll = long long;
// reads: n, n ll values, a string, a double, an __int128, then all remaining ints to EOF; echoes
signed main(){ ll n; fast_io::read(n); for(int i=0;i<n;i++){ ll x; fast_io::read(x); fast_io::write(x,' '); } fast_io::write_char('\n');
  string s; fast_io::read(s); fast_io::write(s); double d; fast_io::read(d); fast_io::write_double(d,6);
  __int128 b; fast_io::read(b); fast_io::write(b); int x; int c=0; while(fast_io::read(x)) c+=x; fast_io::write(c); fast_io::write("end"); fast_io::write(LLONG_MIN); string t; assert(!fast_io::read(t)); }
