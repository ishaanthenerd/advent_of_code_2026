#include <bits/stdc++.h>
using namespace std;
using ll = __int128_t;
using pii = pair<int, int>;

int REC_COUNT = 8;
int GRID_SIZE = 19;

bool in_bounds(int x, int y, int r, int c) { return x >= 0 && x < r && y >= 0 && y < c; };

string convert_to_string(__int128_t a) {
    string ans = "";
    if (a < 0) {
        ans += "-";
        a *= -1;
    }
    vector<int> digits;
    do {
        digits.push_back(a % 10);
        a /= 10;
    } while (a > 0);
    for (int i = digits.size() - 1; i >= 0; i--) ans += to_string(digits[i]);
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    vector<string> room_types;
    map<string, vector<string>> recursive;
    map<string, vector<string>> mundane;
    vector<string> input_lines;
    string s;
    while (getline(cin, s)) if (s != "") input_lines.push_back(s);

    for (int i = 0; i < input_lines.size(); i += (2 * GRID_SIZE + 1)) {
        string tp = input_lines[i].substr(6, 1);
        vector<string> r, m;
        for (int j = i + 1; j <= i + GRID_SIZE; j++) r.push_back(input_lines[j]);
        for (int j = i + GRID_SIZE + 1; j <= i + 2 * GRID_SIZE; j++) m.push_back(input_lines[j]);
        room_types.push_back(tp);
        recursive[tp] = r;
        mundane[tp] = m;
    }
    sort(room_types.begin(), room_types.end());

    vector<pii> pts = {
        {GRID_SIZE / 2, 0},             // left
        {0, GRID_SIZE / 2},             // up
        {GRID_SIZE - 1, GRID_SIZE / 2}, // down
        {GRID_SIZE / 2, GRID_SIZE - 1}  // right
    };
    vector<vector<int>> index_conversion = {{-1, 0, 1, 2}, {-1, -1, 3, 4}, {-1, -1, -1, 5}};
    map<string, vector<ll>> status;

    for (string st : room_types) {
        status[st].resize(6);
        for (int i = 0; i < 4; i++) {
            vector<vector<ll>> dist(GRID_SIZE, vector<ll>(GRID_SIZE, numeric_limits<__int128_t>::max()));
            dist[pts[i].first][pts[i].second] = 0;
            queue<pii> q;
            q.push(pts[i]);
            
            while (!q.empty()) {
                pii p = q.front();
                q.pop();
                for (int k = -2; k < 2; k++) {
                    int dx = k % 2, dy = (k + 1) % 2;
                    if (in_bounds(p.first + dx, p.second + dy, GRID_SIZE, GRID_SIZE) && 
                    mundane[st][p.first + dx][p.second + dy] == '.' && 
                    dist[p.first + dx][p.second + dy] == numeric_limits<__int128_t>::max()) {
                        dist[p.first + dx][p.second + dy] = dist[p.first][p.second] + 1;
                        q.push({p.first + dx, p.second + dy});
                    }
                }
            }

            for (int j = i + 1; j < 4; j++) {
                status[st][index_conversion[i][j]] = dist[pts[j].first][pts[j].second];
            }
        }
    }

    // observation: no Dijkstra's is needed, as no three distances can be less than one
    // i.e. 26 + 26 + 26 > 38 --> there will never be an "overtaking" that requires PQ --> standard BFS works

    cout << "1 layer of recursion" << endl;
    vector<pii> delta = {{0, -1}, {-1, 0}, {1, 0}, {0, 1}};

    for (string st : room_types) {
        cout << "handling from left of " << st << endl;

        vector<string> new_grid(GRID_SIZE * GRID_SIZE, "");
        int insert_idx = 0;
        for (string v : recursive[st]) {
            for (int i = 0; i < GRID_SIZE; i++) {
                string w = v.substr(i, 1);
                for (int j = 0; j < GRID_SIZE; j++) {
                    new_grid[insert_idx + j] += mundane[w][j];
                }
            }
            insert_idx += GRID_SIZE;
        }

        vector<vector<ll>> dist(GRID_SIZE * GRID_SIZE, vector<ll>(GRID_SIZE * GRID_SIZE, numeric_limits<__int128_t>::max()));
        queue<pii> q;
        for (int i = GRID_SIZE / 2; i < GRID_SIZE * GRID_SIZE; i += GRID_SIZE) {
            q.push({i, 0});
            dist[i][0] = 0;
        }
        while (!q.empty()) {
            pii p = q.front();
            q.pop();
            for (int k = -2; k < 2; k++) {
                int dx = k % 2, dy = (k + 1) % 2;
                if (p.first + dx >= 0 && p.first + dx < GRID_SIZE * GRID_SIZE &&
                    p.second + dy >= 0 && p.second + dy < GRID_SIZE * GRID_SIZE &&
                    new_grid[p.first + dx][p.second + dy] == '.' && 
                    dist[p.first + dx][p.second + dy] == numeric_limits<__int128_t>::max()) {
                        dist[p.first + dx][p.second + dy] = dist[p.first][p.second] + 1;
                        q.push({p.first + dx, p.second + dy});
                }
            }
        }

        cout << "up" << endl;
        bool found = false;
        for (int i = GRID_SIZE / 2; i < GRID_SIZE * GRID_SIZE; i += GRID_SIZE) {
            if (dist[0][i] != numeric_limits<__int128_t>::max()) {
                found = true;
                cout << "i = " << i << " | ";
                cout << "dist = " << convert_to_string(dist[0][i]) << endl;
            }
        }
        if (!found) cout << "> NONE" << endl;

        cout << "down" << endl;
        found = false;
        for (int i = GRID_SIZE / 2; i < GRID_SIZE * GRID_SIZE; i += GRID_SIZE) {
            if (dist[GRID_SIZE * GRID_SIZE - 1][i] != numeric_limits<__int128_t>::max()) {
                found = true;
                cout << "i = " << i << " | ";
                cout << "dist = " << convert_to_string(dist[GRID_SIZE * GRID_SIZE - 1][i]) << endl;
            }
        }
        if (!found) cout << "> NONE" << endl;

        cout << "right" << endl;
        found = false;
        for (int i = GRID_SIZE / 2; i < GRID_SIZE * GRID_SIZE; i += GRID_SIZE) {
            if (dist[i][GRID_SIZE * GRID_SIZE - 1] != numeric_limits<__int128_t>::max()) {
                found = true;
                cout << "i = " << i << " | ";
                cout << "dist = " << convert_to_string(dist[i][GRID_SIZE * GRID_SIZE - 1]) << endl;
            }
        }
        if (!found) cout << "> NONE" << endl;
        cout << endl;
    }

    // observation: every single exit is at i = 180... why??
    // this gives me an idea for a naive solution - compute steps to get JUST to the center exit(s)

    vector<map<string, vector<ll>>> long_status;
    long_status.push_back(status);

    for (int rec = 1; rec <= REC_COUNT + 1; rec++) {
        map<string, vector<ll>> new_status;

        for (string st : room_types) {
            new_status[st].resize(6);
            for (int i = 0; i < 4; i++) {
                
                // TODO: use a PQ, probs Dijkstra's is needed

                vector<vector<vector<ll>>> dist(GRID_SIZE, vector<vector<ll>>(GRID_SIZE, vector<ll>(4, numeric_limits<__int128_t>::max())));
                dist[pts[i].first][pts[i].second][i] = 0;
                queue<vector<int>> q;
                q.push({pts[i].first, pts[i].second, i});
                
                while (!q.empty()) {
                    vector<int> v = q.front();
                    q.pop();
                    int x = v[0], y = v[1], side = v[2];
                    
                    // iterate in each of four directions (1x outside, 3x within)
                    for (int new_side = 0; new_side < 4; new_side++) {
                        if (new_side == side) {
                            int new_x = x + delta[side].first, new_y = y + delta[side].second;
                            int actual_side = 3 - side;
                            if (in_bounds(new_x, new_y, GRID_SIZE, GRID_SIZE) &&
                            dist[new_x][new_y][actual_side] == numeric_limits<__int128_t>::max()) {
                                dist[new_x][new_y][actual_side] = dist[x][y][side] + 1;
                                q.push({new_x, new_y, actual_side});
                            }
                        }
                        else if (dist[x][y][new_side] == numeric_limits<__int128_t>::max()) {
                            string grab = recursive[st][x].substr(y, 1);
                            ll added = long_status.back()[grab][index_conversion[min(side, new_side)][max(side, new_side)]];
                            if (added == numeric_limits<__int128_t>::max()) continue;
                            dist[x][y][new_side] = dist[x][y][side] + added;
                            q.push({x, y, new_side});
                        }
                    }
                }
                
                for (int j = i + 1; j < 4; j++) {
                    new_status[st][index_conversion[i][j]] = dist[pts[j].first][pts[j].second][j];
                }
            }
        }

        long_status.push_back(new_status);
    }

    cout << endl;
    cout << "ANSWER:" << endl;
    cout << convert_to_string(long_status[REC_COUNT + 1]["T"][2]) << endl;;

    return 0;
}
