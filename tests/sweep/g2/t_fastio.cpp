// Self-contained I/O oracle: signed extrema, buffer boundaries, tokens, double, int128 and EOF.
#include <bits/stdc++.h>
#include <unistd.h>
using namespace std;
#define int long long
#include "../../../10_Misc/Fast_IO.cpp"
signed main() {
    string input, expected;
    vector<long long> values;
    for (int i=0;i<20000;i++) {
        long long x = i%77==0 ? LLONG_MIN : i%79==0 ? LLONG_MAX : i-10000;
        values.push_back(x);
        input += to_string(x) + (i%2 ? "\n" : " ");
        expected += to_string(x) + " ";
    }
    string token = string("token") + char(128) + char(255);
    input += token + " -1.25 -170141183460469231731687303715884105728";
    expected += "\n" + token + "\n-1.250000\n-170141183460469231731687303715884105728\n";
    FILE *in=tmpfile(), *out=tmpfile(); assert(in && out);
    assert(fwrite(input.data(),1,input.size(),in)==input.size()); rewind(in);
    int saved_in=dup(STDIN_FILENO),saved_out=dup(STDOUT_FILENO);
    assert(saved_in>=0 && saved_out>=0);
    fflush(stdout); assert(dup2(fileno(in),STDIN_FILENO)>=0); assert(dup2(fileno(out),STDOUT_FILENO)>=0);
    clearerr(stdin); clearerr(stdout);
    fast_io::ipos=fast_io::ilen=fast_io::opos=0;
    for(auto want:values) { long long got; assert(fast_io::read(got) && got==want); fast_io::write(got,' '); }
    fast_io::write_char('\n');
    string s; assert(fast_io::read(s) && s==token); fast_io::write(s);
    double d; assert(fast_io::read(d) && d==-1.25); fast_io::write_double(d,6);
    __int128 big; assert(fast_io::read(big)); fast_io::write(big);
    assert(!fast_io::read(s)); long long x; assert(!fast_io::read(x)); assert(!fast_io::read(d));
    fast_io::flush(); rewind(out);
    string got; char buf[4096]; size_t n;
    while((n=fread(buf,1,sizeof(buf),out)))got.append(buf,n);
    assert(got==expected);
    assert(dup2(saved_in,STDIN_FILENO)>=0); assert(dup2(saved_out,STDOUT_FILENO)>=0);
    close(saved_in);close(saved_out);fclose(in);fclose(out);
    clearerr(stdin);clearerr(stdout);
    puts("20000 signed integer round trips, int128 minimum, buffer boundaries and EOF: PASS");
}
