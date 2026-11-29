// Dates: leap years, day of week, days between two dates, the date k days later (Gregorian).
// Use when: "what weekday is d/m/y", "how many days between two dates", "date after n days",
//           calendars, counting Fridays the 13th, ages in days.
// Usage: is_leap(y); days_in_month(y, m); day_number(y, m, d);      // days since 1970-01-01
//        days_between(y1, m1, d1, y2, m2, d2);                       // signed, 2nd minus 1st
//        day_of_week(y, m, d);                                       // 0 = Sunday .. 6 = Saturday
//        auto [y, m, d] = from_day_number(day_number(y0, m0, d0) + k);
// Handles: negative years and dates before 1970 (proleptic Gregorian), Feb 29, century rules.
// Time: O(1)
// Indexing: month 1..12, day 1..31
// Note: proleptic Gregorian: dates before 1582-10-15 are NOT the historical (Julian) calendar.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

bool is_leap(ll y) { return (y % 4 == 0 && y % 100 != 0) || y % 400 == 0; }

int days_in_month(ll y, int m) {
    static const int D[13] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    return m == 2 && is_leap(y) ? 29 : D[m];
}

ll day_number(ll y, ll m, ll d) { // 1970-01-01 -> 0
    y -= m <= 2;
    ll era = (y >= 0 ? y : y - 399) / 400;
    ll yoe = y - era * 400;
    ll doy = (153 * (m > 2 ? m - 3 : m + 9) + 2) / 5 + d - 1;
    ll doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
    return era * 146097 + doe - 719468;
}

array<ll, 3> from_day_number(ll z) { // {year, month, day}
    z += 719468;
    ll era = (z >= 0 ? z : z - 146096) / 146097;
    ll doe = z - era * 146097;
    ll yoe = (doe - doe / 1460 + doe / 36524 - doe / 146096) / 365;
    ll y = yoe + era * 400;
    ll doy = doe - (365 * yoe + yoe / 4 - yoe / 100);
    ll mp = (5 * doy + 2) / 153;
    ll d = doy - (153 * mp + 2) / 5 + 1;
    ll m = mp < 10 ? mp + 3 : mp - 9;
    return {y + (m <= 2), m, d};
}

ll days_between(ll y1, ll m1, ll d1, ll y2, ll m2, ll d2) {
    return day_number(y2, m2, d2) - day_number(y1, m1, d1);
}

int day_of_week(ll y, ll m, ll d) { // 1970-01-01 was a Thursday
    return (int)(((day_number(y, m, d) + 4) % 7 + 7) % 7);
}
