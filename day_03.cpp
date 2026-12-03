#include <bits/stdc++.h>
using namespace std;

bool in_bounds(int x, int y, int r, int c) {
    return x >= 0 && x < r && y >= 0 && y < c;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    vector<string> arr;
    string s;
    while (cin >> s) arr.push_back(s);
    int n = arr.size();
    
    int cnt = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            for (int k = i + 1; k < n; k++) {
                for (int l = j + 1; l < n; l++) {
                    if (k - i != l - j) continue;
                    
                    // this can be optimized; check arr[i][j] way earlier
                    if (arr[i][j] == '#' && arr[i][l] == '#' && arr[k][j] == '#' && arr[k][l] == '#') {
                        cnt++;
                    }
                }
            }
        }
    }
    cout << cnt << endl;
    
    int cnt = 0;
    for (int x = 0; x < n; x++) {
        for (int y = 0; y < n; y++) {
            if (arr[x][y] != '#') continue;
            for (int dx = -x; x + dx < n; dx++) {
                for (int dy = -y; y + dy < n; dy++) {
                    if (dx == 0 && dy == 0) continue;
                    if (in_bounds(x + dx, y + dy, n, n) && arr[x + dx][y + dy] == '#') {
                        if (in_bounds(x - dy, y + dx, n, n) && arr[x - dy][y + dx] == '#') {
                            if (in_bounds(x + dx - dy, y + dx + dy, n, n) && arr[x + dx - dy][y + dx + dy] == '#') {
                                cnt++;
                                // cout << x << " " << y << " " << dx << " " << dy << endl;
                            }
                        }
                    }
                }
            }
        }
    }
    cout << cnt / 4 << endl;
    
    return 0;
}
