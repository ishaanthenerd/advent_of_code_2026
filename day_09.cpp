#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using pii = pair<int, int>;

// has flow going in X direction
set<char> UP = {'|', 'L', 'J'};
set<char> DOWN = {'|', 'F', '7'};
set<char> LEFT = {'-', 'J', '7'};
set<char> RIGHT = {'-', 'F', 'L'};

vector<vector<char>> grid;
int n, m;

set<char> possible(int i, int j) {
    set<char> works = {'|', 'L', 'J', '-', 'F', '7'};
    
    if (grid[i - 1][j] != '.') {
        if (DOWN.find(grid[i - 1][j]) == DOWN.end()) {
            for (char c : UP) if (works.find(c) != works.end()) works.erase(c);
        }
        else {
            set<char> new_works;
            for (char c : UP) if (works.find(c) != works.end()) new_works.insert(c);
            works = new_works;
        }
    }
    
    if (grid[i + 1][j] != '.') {
        if (UP.find(grid[i + 1][j]) == UP.end()) {
            for (char c : DOWN) if (works.find(c) != works.end()) works.erase(c);
        }
        else {
            set<char> new_works;
            for (char c : DOWN) if (works.find(c) != works.end()) new_works.insert(c);
            works = new_works;
        }
    }
    
    if (grid[i][j - 1] != '.') {
        if (RIGHT.find(grid[i][j - 1]) == RIGHT.end()) {
            for (char c : LEFT) if (works.find(c) != works.end()) works.erase(c);
        }
        else {
            set<char> new_works;
            for (char c : LEFT) if (works.find(c) != works.end()) new_works.insert(c);
            works = new_works;
        }
    }
    
    if (grid[i][j + 1] != '.') {
        if (LEFT.find(grid[i][j + 1]) == LEFT.end()) {
            for (char c : RIGHT) if (works.find(c) != works.end()) works.erase(c);
        }
        else {
            set<char> new_works;
            for (char c : RIGHT) if (works.find(c) != works.end()) new_works.insert(c);
            works = new_works;
        }
    }
    
    return works;
}

struct DSU_Rollback {
    // if e[i] >= 0, e[i] = i's parent; o/w, e[i] = neg of tree size
    vector<int> e;
    vector<pii> history;
    DSU_Rollback(int sz = 0) { e.assign(sz, -1); }
    
    int find(int x) {
        while (e[x] >= 0) x = e[x];
        return x;
    }

    void join(int x, int y) {
        x = find(x);
        y = find(y);
        if (x == y) return;
        if (e[x] > e[y]) swap(x, y);

        history.push_back({x, e[x]});
        history.push_back({y, e[y]});
        e[x] += e[y];
        e[y] = x;
    }

    void rollback() {
        if (history.size() >= 2) {
            for (int i = 0; i < 2; i++) {
                e[history.back().first] = history.back().second;
                history.pop_back();
            }
        }
    }
};

DSU_Rollback d;
vector<pii> dots;

/*
idea that solves pt 2: 
make a DSU w/ rollback and use backtracking
if the choice we pick attaches two things already in the *same* connected component...
if final dot:    return, we win
otherwise:       nope, invalid because of 1 complete circuit rule
*/

bool dfs(int dot_idx) {
    if (dot_idx == dots.size()) return true;

    int i = dots[dot_idx].first, j = dots[dot_idx].second;
    set<char> works = possible(i, j);
    for (char c : works) {
        // place the point
        grid[i][j] = c;
        vector<pii> connected;
        if (DOWN.find(grid[i - 1][j]) != DOWN.end() && UP.find(grid[i][j]) != UP.end()) {
            connected.push_back({i - 1, j});
        }
        if (DOWN.find(grid[i][j]) != DOWN.end() && UP.find(grid[i + 1][j]) != UP.end()) {
            connected.push_back({i + 1, j});
        }
        if (RIGHT.find(grid[i][j - 1]) != RIGHT.end() && LEFT.find(grid[i][j]) != LEFT.end()) {
            connected.push_back({i, j - 1});
        }
        if (RIGHT.find(grid[i][j]) != RIGHT.end() && LEFT.find(grid[i][j + 1]) != LEFT.end()) {
            connected.push_back({i, j + 1});
        }

        bool fails = false;
        if (connected.size() == 2) {
            int f1 = d.find(connected[0].first * m + connected[0].second);
            int f2 = d.find(connected[1].first * m + connected[1].second);;
            if (f1 == f2) fails = true;
        }
        if (fails && (dot_idx != dots.size() - 1)) {
            grid[i][j] = '.';
            continue;
        }

        // add connections
        for (pii p : connected) d.join(i * m + j, p.first * m + p.second);

        // recurse
        bool complete = dfs(dot_idx + 1);
        if (complete) return true;

        // backtrack; remove connections
        grid[i][j] = '.';
        for (pii p : connected) d.rollback();
    }

    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    string s;
    while (cin >> s) {
        vector<char> temp;
        for (char c : s) temp.push_back(c);
        grid.push_back(temp);
    }
    n = grid.size();
    m = grid[0].size();
    vector<char> temp(m + 2, '#');
    grid.insert(grid.begin(), temp);
    grid.push_back(temp);
    for (int i = 1; i <= n; i++) {
        grid[i].insert(grid[i].begin(), '#');
        grid[i].push_back('#');
    }
    
    while (true) {
        int modified_count = 0;
        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= m; j++) {
                if (grid[i][j] != '.') continue;
                set<char> works = possible(i, j);
                if (works.size() == 1) {
                    grid[i][j] = *works.begin();
                    modified_count++;
                }
            }
        }
        if (modified_count == 0) break;
    }
    
    map<char, ll> cost;
    cost['|'] = 2;
    cost['-'] = 3;
    cost['F'] = 5;
    cost['7'] = 7;
    cost['L'] = 11;
    cost['J'] = 13;
    
    ll ans = 0;
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            if (grid[i][j] != '.') {
                ans += (1 + (i - 1) + 1000 * (j - 1)) * cost[grid[i][j]];
            }
        }
    }
    cout << ans << endl;
    
    d.e.assign((n + 1) * (m + 1), -1);
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            if (DOWN.find(grid[i - 1][j]) != DOWN.end() && UP.find(grid[i][j]) != UP.end()) {
                d.join((i - 1) * m + j, i * m + j);
            }
            if (DOWN.find(grid[i][j]) != DOWN.end() && UP.find(grid[i + 1][j]) != UP.end()) {
                d.join(i * m + j, (i + 1) * m + j);
            }
            if (RIGHT.find(grid[i][j - 1]) != RIGHT.end() && LEFT.find(grid[i][j]) != LEFT.end()) {
                d.join(i * m + j - 1, i * m + j);
            }
            if (RIGHT.find(grid[i][j]) != RIGHT.end() && LEFT.find(grid[i][j + 1]) != LEFT.end()) {
                d.join(i * m + j, i * m + j + 1);
            }
        }
    }

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            if (grid[i][j] == '.') dots.push_back({i, j});
        }
    }
    bool confirm = dfs(0);
    
    ans = 0;
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            if (grid[i][j] != '.') {
                ans += (1 + (i - 1) + 1000 * (j - 1)) * cost[grid[i][j]];
            }
        }
    }
    cout << ans << endl;
    
    return 0;
}