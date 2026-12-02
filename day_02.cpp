#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    map<char, int> temp;
    temp['r'] = 0;
    temp['o'] = 1;
    temp['y'] = 2;
    temp['g'] = 3;
    temp['b'] = 4;
    temp['v'] = 5;
    
    vector<char> store;
    
    int travelled = 0;
    char current = 'r', next;
    while (cin >> next) {
        store.push_back(next);
        int delta = temp[next] - temp[current];
        if (delta <= 0) delta += 6;
        travelled += delta;
        current = next;
    }
    cout << travelled << endl;
    
    travelled = 0;
    temp['r'] = 6;
    sort(store.begin(), store.end(), [&](const char p, const char q) { return temp[p] > temp[q]; });
    temp['r'] = 0;
    current = 'r';
    for (char following : store) {
        int delta = temp[following] - temp[current];
        if (delta <= 0) delta += 6;
        travelled += delta;
        current = following;
    }
    cout << travelled << endl;
    
    return 0;
}
