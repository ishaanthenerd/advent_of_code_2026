#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using pii = pair<int, int>;

map<vector<pii>, int> store; // positions --> number of moves
vector<vector<int>> distances; // running BFS from each shelter

pii heuristic(vector<pii> positions) {
    int h_dist = 0;
    for (pii p : positions) h_dist = max(h_dist, distances[p.first][p.second]);
    int c_dist = ((store.count(positions) > 0) ? store[positions] : 1000);
    return {h_dist + c_dist, c_dist};
}

struct Heuristic {
    bool operator()(vector<pii> a, vector<pii> b) const {
        return heuristic(a) < heuristic(b);
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    vector<string> grids;
    string ln;
    while (cin >> ln) grids.push_back(ln);
    
    vector<int> starts = {0};
    do {
        int dup = starts.back() + 1;
        while (grids[starts.back()] != grids[dup]) dup++;
        starts.push_back(dup + 1);
    } while (starts.back() < grids.size());
    
    ll ans = 1;
    for (int i = 0; i + 1 < starts.size(); i++) {
        int start_idx = starts[i], end_idx = starts[i + 1] - 1;
        ll cur_ans = 0;
        
        for (int r = start_idx + 1; r < end_idx; r++) {
            for (int c = 0; c < grids[r].size(); c++) {
                if (grids[r][c] == '@') {
                    map<pii, int> dist;
                    dist[{r, c}] = 0;
                    queue<pii> q;
                    q.push({r, c});
                    
                    while (!q.empty()) {
                        pii p = q.front();
                        q.pop();
                        
                        if (grids[p.first][p.second] == 'S') {
                            cur_ans += dist[p];
                            break;
                        }
                        
                        for (int k = -2; k < 2; k++) {
                            pii new_p = {p.first + k % 2, p.second + (k + 1) % 2};
                            if (dist.count(new_p)) continue;
                            if (grids[new_p.first][new_p.second] == '#') continue;
                            if (new_p.first >= start_idx + 1 && new_p.first < end_idx && new_p.second >= 0 && new_p.second < grids[r].size()) {
                                dist[new_p] = dist[p] + 1;
                                q.push(new_p);
                            }
                        }
                    }
                }
            }
        }
        
        ans *= cur_ans;
    }
    cout << ans << endl;
    
    ans = 1;
    for (int i = 0; i + 1 < starts.size(); i++) {
        int start_idx = starts[i], end_idx = starts[i + 1] - 1;
        vector<pii> robot_pos, shelter_pos;
        for (int r = start_idx + 1; r < end_idx; r++) {
            for (int c = 0; c < grids[r].size(); c++) {
                if (grids[r][c] == '@') {
                    robot_pos.push_back({r, c});
                }
                if (grids[r][c] == 'S') {
                    shelter_pos.push_back({r, c});
                }
            }
        }

        distances.clear();
        distances.assign(end_idx + 1, vector<int>(grids[start_idx].size(), INT_MAX));
        for (int r = start_idx + 1; r < end_idx; r++) {
            for (int c = 0; c < grids[r].size(); c++) {
                if (grids[r][c] == 'S') {
                    distances[r][c] = 0;
                    queue<pii> q;
                    q.push({r, c});
                    while (!q.empty()) {
                        pii p = q.front();
                        q.pop();
                        for (int k = -2; k < 2; k++) {
                            int dx = k % 2, dy = (k + 1) % 2;
                            if (p.first + dx >= start_idx && p.first + dx <= end_idx &&
                                p.second + dy >= 0 && p.second + dy < grids[start_idx].size() &&
                                grids[p.first + dx][p.second + dy] != '#' &&
                                distances[p.first + dx][p.second + dy] == INT_MAX) {
                                    distances[p.first + dx][p.second + dy] = distances[p.first][p.second] + 1;
                                    q.push({p.first + dx, p.second + dy});
                            }
                        }
                    }
                }
            }
        }

        store.clear();
        store[robot_pos] = 0;
        multiset<vector<pii>, Heuristic> unprocessed;
        unprocessed.insert(robot_pos);

        while (!unprocessed.empty()) {
            vector<pii> cur_pos = *unprocessed.begin();
            unprocessed.erase(unprocessed.begin());
            if (cur_pos == shelter_pos) break;

            for (int k = -2; k < 2; k++) {
                int dx = k % 2, dy = (k + 1) % 2;
                vector<pii> new_pos;
                for (pii p : cur_pos) {
                    if (grids[p.first + dx][p.second + dy] == '#') new_pos.push_back({p.first, p.second});
                    else new_pos.push_back({p.first + dx, p.second + dy});
                }

                // check if duplicated; if not, update both data structures
                if (store.count(new_pos) > 0) continue;
                store[new_pos] = store[cur_pos] + 1;
                unprocessed.insert(new_pos);
            }
        }

        ans *= store[shelter_pos];
    }
    cout << ans << endl;
    
    return 0;
}
