#include <bits/stdc++.h>
using namespace std;
using pii = pair<int, int>;
using pdd = pair<double, double>;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    vector<set<int>> adj;
    string s;
    while (cin >> s) {
        int l = stoi(s.substr(0, s.find('-')));
        string right = s.substr(s.find('-') + 1, s.length() - (s.find('-') + 1));
        int comma_idx = right.find(',');
        while (true) {
            int r = stoi(right.substr(0, comma_idx));
            while (adj.size() <= l || adj.size() <= r) adj.push_back({});
            adj[l].insert(r);
            adj[r].insert(l);
            right = right.substr(comma_idx + 1, right.length() - (comma_idx + 1));
            comma_idx = right.find(',');
            if (comma_idx == string::npos) {
                int r = stoi(right);
                while (adj.size() <= l || adj.size() <= r) adj.push_back({});
                adj[l].insert(r);
                adj[r].insert(l);
                break;
            }
        }
    }
    
    int n = adj.size();
    vector<int> corners;
    for (int i = 0; i < n; i++) if (adj[i].size() == 2) corners.push_back(i);
    
    vector<vector<int>> dist(n, vector<int>(4, -1)); // label, corner
    for (int c = 0; c < 4; c++) {
        dist[corners[c]][c] = 0;
        queue<int> q;
        q.push(corners[c]);
        while (!q.empty()) {
            int x = q.front();
            q.pop();
            for (int y : adj[x]) {
                if (dist[y][c] == -1) {
                    dist[y][c] = dist[x][c] + 1;
                    q.push(y);
                }
            }
        }
    }
    
    for (int i = 0; i < n; i++) {
        if (dist[i][0] == -1) continue;
        if (dist[i][0] == dist[i][1] && dist[i][1] == dist[i][2] && dist[i][2] == dist[i][3]) {
            cout << i << endl;
            break;
        }
    }
    
    // inputs to part 2
    
    int TARGET_IDX = 2026;
    pdd ANSWER_ID1 = {47, 30};
    pdd ANSWER_ID2 = {29, 59};
    pdd ANSWER_ID3 = {56, 35};

    // int TARGET_IDX = 7;
    // pdd ANSWER_ID1 = {11, 20};
    // pdd ANSWER_ID2 = {10, 22};
    // pdd ANSWER_ID3 = {12, 20};
    
    // these are temporary; we'll shift them with linear algebra later :)
    map<int, pdd> coords;
    coords[corners[0]] = {0, 0};
    vector<int> reached;
    reached.push_back(corners[0]);
    
    while (reached.size() > 0) {
        set<int> frontier;
        for (int x : reached) for (int y : adj[x]) if (!coords.count(y)) frontier.insert(y);
        if (reached[0] == corners[0]) {
            coords[*frontier.begin()] = {1, 0};
            coords[*frontier.rbegin()] = {0, 1};
            reached = {*frontier.begin(), *frontier.rbegin()};
        }
        else {
            vector<int> new_reached;
            for (int y : frontier) {
                double max_first = 0, max_second = 0;
                for (int x : adj[y]) {
                    if (coords.count(x)) {
                        max_first = max(max_first, coords[x].first);
                        max_second = max(max_second, coords[x].second);
                    }
                }
                if (max_first == 0) max_second++;
                if (max_second == 0) max_first++;
                coords[y] = {max_first, max_second};
                new_reached.push_back(y);
            }
            reached = new_reached;
        }
    }
    
    // shift id1 to the origin
    pdd id1 = coords[1];
    for (auto &p : coords) p.second = {p.second.first - id1.first, p.second.second - id1.second};
    
    // set id2 to {1, 0} and id3 to {0, 1} with an inverse matrix
    pdd id2 = coords[2];
    pdd id3 = coords[3];
    double determinant = id2.first * id3.second - id3.first * id2.second;
    pdd undo_id2 = {id3.second / determinant, -id2.second / determinant};
    pdd undo_id3 = {-id3.first / determinant, id2.first / determinant};
    for (auto &p : coords) {
        p.second = {
            undo_id2.first * p.second.first + undo_id3.first * p.second.second,
            undo_id2.second * p.second.first + undo_id3.second * p.second.second
        };
    }
    
    // set id2 and id3 with another matrix
    for (auto &p : coords) {
        p.second = {
            (ANSWER_ID2.first - ANSWER_ID1.first) * p.second.first + (ANSWER_ID3.first - ANSWER_ID1.first) * p.second.second,
            (ANSWER_ID2.second - ANSWER_ID1.second) * p.second.first + (ANSWER_ID3.second - ANSWER_ID1.second) * p.second.second
        };
    }
    
    // shift back to fix id1
    for (auto &p : coords) p.second = {p.second.first + ANSWER_ID1.first, p.second.second + ANSWER_ID1.second};
    cout << coords[TARGET_IDX].first << "," << coords[TARGET_IDX].second << endl;
    
    return 0;
}