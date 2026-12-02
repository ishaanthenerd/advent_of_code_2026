#include <bits/stdc++.h>
using namespace std;
using pii = pair<int, int>;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    map<int, int> freq;
    int X;
    while (cin >> X) freq[X]++;
    
    vector<pii> s;
    for (auto p : freq) s.push_back(p);
    sort(s.begin(), s.end(), [&](pii a, pii b) {
        return a.second > b.second;
    });
    cout << s[0].first * s[1].first * s[2].first << endl;
    
    sort(s.begin(), s.end(), [&](pii a, pii b) {
        return a.second < b.second;
    });
    cout << s[0].first * s[1].first * s[2].first << endl;
    
    return 0;
}
