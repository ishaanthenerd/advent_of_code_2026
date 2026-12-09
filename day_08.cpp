#include <bits/stdc++.h>
using namespace std;
using ll = long long;
constexpr ll MOD = 1e9 + 7;
constexpr ll ADD = 1e14;

string s;
vector<ll> breaks;

// [start, end]
string solve(ll start, ll end) {
    // base case
    if (end < s.length()) return s.substr(start, end - start + 1);

    // find last break point that is <= start
    ll low = 0, high = breaks.size() - 1;
    while (low < high) {
        ll mid = (low + high + 1) / 2;
        if (breaks[mid] <= start) low = mid;
        else high = mid - 1;
    }
    ll first_break_idx = low;

    // find first break point that is >= end
    ll last_break_idx = low;
    while (breaks[last_break_idx] < end) last_break_idx++;

    // divide into cases by paired break points
    string ans = "";
    for (ll i = first_break_idx; i + 1 <= last_break_idx; i++) {
        ll int_start = breaks[i], int_end = breaks[i + 1] - 1, int_len = int_end - int_start + 1;
        string temp = s.substr(int_len - 1, int_len);
        temp = temp.substr(
            max(0LL, int_end - end),
            temp.length() - max(0LL, int_end - end) - max(0LL, start - int_start)
        );
        reverse(temp.begin(), temp.end());
        ans += temp;
    }
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    string yeet, num1, num2;
    cin >> yeet >> s >> yeet >> yeet >> num1 >> yeet >> yeet >> num2;
    ll n = stoi(num1) - 1, len = stoi(num2);
    breaks = {0LL, (ll)s.length()};
    for (ll i = 1; i <= MOD / 10; i++) breaks.push_back(breaks.back() + i);
    for (ll i = 1; i <= 10000; i++) { // precomputation
        string temp = s.substr(i - 1, i);
        reverse(temp.begin(), temp.end());
        s += temp;
    }
    cout << solve(n, n + len - 1) << endl;
    cout << solve(n + ADD, n + ADD + len - 1) << endl;
    
    return 0;
}
