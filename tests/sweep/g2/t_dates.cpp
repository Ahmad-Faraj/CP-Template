#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "../../../10_Misc/Dates.cpp"
signed main(){ long long cases=0;
  // walk day by day from 1970-01-01 backward and forward
  auto check=[&](ll y0,int dir,ll steps){ ll y=1970,m=1,d=1,num=0,dow=4;
    for(ll s=0;s<steps;s++){
      assert(day_number(y,m,d)==num); auto a=from_day_number(num); assert(a[0]==y&&a[1]==m&&a[2]==d); assert(day_of_week(y,m,d)==dow);
      if(dir>0){ d++; if(d>days_in_month(y,m)){d=1;m++; if(m>12){m=1;y++;}} num++; dow=(dow+1)%7; }
      else { d--; if(d<1){ m--; if(m<1){m=12;y--;} d=days_in_month(y,m);} num--; dow=(dow+6)%7; }
      cases++; } };
  check(1970,1,1200000); check(1970,-1,1200000); // ~3285 years each way, includes negative years
  // leap brute
  for(ll y=-2000;y<=3000;y++){ bool L= y%400==0 || (y%4==0 && y%100!=0); assert(is_leap(y)==L); }
  assert(days_between(2000,1,1,2000,3,1)==60); assert(days_between(2000,3,1,2000,1,1)==-60);
  assert(day_of_week(2024,11,30)==6); // Saturday
  assert(day_of_week(2000,1,1)==6);
  printf("cases %lld OK\n",cases); }
