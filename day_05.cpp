#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// my inputs: [0->4] [/2] [oct] [8] [*7] [1->9] [*6] [bksp] [9]
// adapt the following function to fit your given inputs by swapping numbers as needed

ll convert(ll x, ll op, ll limiter = false) {
    if (op == 0) {
        vector<ll> digits;
        ll copy = x;
        do {
            digits.push_back(copy % 10);
            copy /= 10;
        } while (copy > 0);
        for (ll i = 0; i < digits.size(); i++) if (digits[i] == 0) digits[i] = 4;
        ll ans = 0, temp = 1;
        for (ll i = 0; i < digits.size(); i++) {
            ans += temp * digits[i];
            temp *= 10;
        }
        return ans;
    }
    if (op == 1) {
        return x / 2;
    }
    if (op == 2) {
        vector<ll> digits;
        ll copy = x;
        do {
            digits.push_back(copy % 8);
            copy /= 8;
        } while (copy > 0);
        ll ans = 0, temp = 1;
        for (ll i = 0; i < digits.size(); i++) {
            ans += temp * digits[i];
            temp *= 10;
        }
        if (limiter) return (ans > 9999 ? x : ans);
        return ans;
    }
    if (op == 3) {
        if (limiter) return ((10 * x + 8) > 9999 ? x : (10 * x + 8));
        return 10 * x + 8;
    }
    if (op == 4) {
        if (limiter) return ((7 * x) > 9999 ? x : (7 * x));
        return 7 * x;
    }
    if (op == 5) {
        vector<ll> digits;
        ll copy = x;
        do {
            digits.push_back(copy % 10);
            copy /= 10;
        } while (copy > 0);
        for (ll i = 0; i < digits.size(); i++) if (digits[i] == 1) digits[i] = 9;
        ll ans = 0, temp = 1;
        for (ll i = 0; i < digits.size(); i++) {
            ans += temp * digits[i];
            temp *= 10;
        }
        return ans;
    }
    if (op == 6) {
        if (limiter) return ((6 * x) > 9999 ? x : (6 * x));
        return 6 * x;
    }
    if (op == 7) {
        return x / 10;
    }
    if (op == 8) {
        if (limiter) return ((10 * x + 9) > 9999 ? x : (10 * x + 9));
        return 10 * x + 9;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    vector<ll> reached = {0}, presses = {0};
    set<ll> reachable;
    reachable.insert(0);
    ll q_end = 0;
    
    while (q_end < reached.size()) {
        // turned off for part 2; uncomment for part 1
        // if (presses[q_end] == 3) {
        //     q_end++;
        //     continue;
        // }
        
        ll x = reached[q_end];
        for (ll op = 0; op < 9; op++) {
            // set to true for part 2; remove true for part 1
            ll y = convert(x, op, true);
            if (reachable.find(y) == reachable.end()) {
                reachable.insert(y);
                reached.push_back(y);
                presses.push_back(presses[q_end] + 1);
            }
        }
        q_end++;
    }
    
    ll ans = 0;
    for (ll x : reachable) ans += x;
    cout << ans << endl;
    
    return 0;
}
