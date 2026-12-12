#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using pll = pair<ll, ll>;

vector<string> tokens;
vector<ll> starts;

ll apply(ll acc) {
    for (ll idx = 0; idx < starts.size(); idx++) {
        ll st = starts[idx];
        if (tokens[st + 2] == "acc") {
            // plus
            ll addend = stoll(tokens[st + 4]);
            if (st + 5 < tokens.size() && tokens[st + 5] == "if") {
                ll other = stoll(tokens[st + 8]);
                ll sign = (tokens[st + 7] == ">") ? 1 : -1;
                if (sign == 1 && acc > other) acc += addend;
                if (sign == -1 && acc < other) acc += addend;
            }
            else {
                acc += addend;
            }
        }
        else {
            // minus
            ll subtract_from = stoll(tokens[st + 2]);
            if (st + 5 < tokens.size() && tokens[st + 5] == "if") {
                ll other = stoll(tokens[st + 8]);
                ll sign = (tokens[st + 7] == ">") ? 1 : -1;
                if (sign == 1 && acc > other) acc = subtract_from - acc;
                if (sign == -1 && acc < other) acc = subtract_from - acc;
            }
            else {
                acc = subtract_from - acc;
            }
        }
    }
    
    return acc;
}

struct Interval {
    ll start, end, freq;
    Interval(ll start, ll end, ll freq) : start(start), end(end), freq(freq) {}
    bool operator<(const Interval other) const { return end < other.start; }
};

set<Interval> process_add(ll other, ll sign, ll addend, set<Interval> &store) {
    // turn into map
    map<pll, ll> freq_map;
    for (Interval itvl : store) {
        if (itvl.start <= other && other <= itvl.end && itvl.start <= other + sign && other + sign <= itvl.end) {
            // split interval into two pieces
            if (sign == -1) {
                freq_map[{itvl.start, other - 1}] += itvl.freq;
                freq_map[{other, itvl.end}] += itvl.freq;
            }
            else {
                freq_map[{itvl.start, other}] += itvl.freq;
                freq_map[{other + 1, itvl.end}] += itvl.freq;
            }
        }
        else {
            // no need to split interval
            freq_map[{itvl.start, itvl.end}] += itvl.freq;
        }
    }
    
    // apply operation
    map<pll, ll> removal;
    map<pll, ll> insertion;
    for (auto x : freq_map) {
        if ((sign == 1 && x.first.first > other) || (sign == -1 && x.first.second < other)) {
            removal[x.first] += x.second;
            insertion[{x.first.first + addend, x.first.second + addend}] += x.second;
        }
    }
    for (auto x : insertion) {
        freq_map[x.first] += x.second;
    }
    for (auto x : removal) {
        freq_map[x.first] -= x.second;
        if (freq_map[x.first] == 0) freq_map.erase(x.first);
    }
    
    // turn into set<Interval>
    map<ll, ll> freq_ps;
    for (auto x : freq_map) {
        freq_ps[x.first.first] += x.second;
        freq_ps[x.first.second + 1] -= x.second;
    }
    
    ll cur_freq = 0;
    set<Interval> ans;
    for (auto it = freq_ps.begin(); next(it) != freq_ps.end(); it++) {
        cur_freq += it->second;
        ans.insert(Interval(it->first, next(it)->first - 1, cur_freq));
    }
    return ans;
}

set<Interval> process_subtract(ll other, ll sign, ll subtract_from, set<Interval> &store) {
    // turn into map
    map<pll, ll> freq_map;
    for (Interval itvl : store) {
        if (itvl.start <= other && other <= itvl.end && itvl.start <= other + sign && other + sign <= itvl.end) {
            // split interval into two pieces
            if (sign == -1) {
                freq_map[{itvl.start, other - 1}] += itvl.freq;
                freq_map[{other, itvl.end}] += itvl.freq;
            }
            else {
                freq_map[{itvl.start, other}] += itvl.freq;
                freq_map[{other + 1, itvl.end}] += itvl.freq;
            }
        }
        else {
            // no need to split interval
            freq_map[{itvl.start, itvl.end}] += itvl.freq;
        }
    }
    
    // apply operation
    map<pll, ll> removal;
    map<pll, ll> insertion;
    for (auto x : freq_map) {
        if ((sign == 1 && x.first.first > other) || (sign == -1 && x.first.second < other)) {
            removal[x.first] += x.second;
            insertion[{subtract_from - x.first.second, subtract_from - x.first.first}] += x.second;
        }
    }
    for (auto x : insertion) {
        freq_map[x.first] += x.second;
    }
    for (auto x : removal) {
        freq_map[x.first] -= x.second;
        if (freq_map[x.first] == 0) freq_map.erase(x.first);
    }
    
    // turn into set<Interval>
    map<ll, ll> freq_ps;
    for (auto x : freq_map) {
        freq_ps[x.first.first] += x.second;
        freq_ps[x.first.second + 1] -= x.second;
    }
    
    ll cur_freq = 0;
    set<Interval> ans;
    for (auto it = freq_ps.begin(); next(it) != freq_ps.end(); it++) {
        cur_freq += it->second;
        ans.insert(Interval(it->first, next(it)->first - 1, cur_freq));
    }
    return ans;
}

ll undo_apply(ll target) {
    set<Interval> store;
    store.insert(Interval(-1e16, 1e16, 1));
    
    for (ll idx = 0; idx < starts.size(); idx++) {
        set<Interval> new_store;
        ll st = starts[idx];
        
        if (tokens[st + 2] == "acc") {
            // plus
            ll addend = stoll(tokens[st + 4]);
            if (st + 5 < tokens.size() && tokens[st + 5] == "if") {
                ll other = stoll(tokens[st + 8]);
                ll sign = (tokens[st + 7] == ">") ? 1 : -1;
                new_store = process_add(other, sign, addend, store);
            }
            else {
                for (Interval itvl : store) {
                    new_store.insert(Interval(itvl.start + addend, itvl.end + addend, itvl.freq));
                }
            }
        }
        else {
            // minus
            ll subtract_from = stoll(tokens[st + 2]);
            if (st + 5 < tokens.size() && tokens[st + 5] == "if") {
                ll other = stoll(tokens[st + 8]);
                ll sign = (tokens[st + 7] == ">") ? 1 : -1;
                new_store = process_subtract(other, sign, subtract_from, store);
            }
            else {
                for (Interval itvl : store) {
                    new_store.insert(Interval(subtract_from - itvl.end, subtract_from - itvl.start, itvl.freq));
                }
            }
        }
        
        // debug - check intervals and their frequencies
        // for (Interval itvl : new_store) cout << itvl.start << " o---o " << itvl.end << ", freq " << itvl.freq << endl;
        // cout << "---" << endl;
        store = new_store;
    }
    
    auto it = --store.upper_bound(Interval(target, target, 1));
    return it->freq;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    string s;
    while (cin >> s) tokens.push_back(s);
    for (ll i = 0; i + 1 < tokens.size(); i++) {
        if (tokens[i] == "acc" && tokens[i + 1] == "=") {
            starts.push_back(i);
        }
    }

    cout << apply(2026) << endl;
    cout << undo_apply(2026) << endl;

    return 0;
}
