#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int ans = 0;
    string s;
    string final = "";
    
    while (cin >> s) {
        final += s;
        int len = 1;
        do {
            bool works = true;
            vector<char> check(len, '?');
            for (int i = 0; i < s.length(); i++) {
                if (s[i] != '?') {
                    if (check[i % len] != '?' && check[i % len] != s[i]) {
                        works = false;
                        break;
                    }
                    else {
                        check[i % len] = s[i];
                    }
                }
            }
            if (works) break;
            else len += 1;
        } while (true);
        ans += len;
    }
    cout << ans << endl;

    int len = 1;
    do {
        bool works = true;
        vector<char> check(len, '?');
        for (int i = 0; i < final.length(); i++) {
            if (final[i] != '?') {
                if (check[i % len] != '?' && check[i % len] != final[i]) {
                    works = false;
                    break;
                }
                else {
                    check[i % len] = final[i];
                }
            }
        }
        if (works) break;
        else len += 1;
    } while (true);
    cout << len << endl;
    
    return 0;
}
