#include "./setup.h"

void solve(unordered_map<int,int> &cnt, bool p2) {
    priority_queue<pair<int,int>> amt;
    for (auto &[x,c] : cnt) {
        amt.emplace(p2 ? c : -c, x);
        if (amt.size() == 4) amt.pop();
    }
    int res = 1;
    while (!amt.empty()) {
        res *= amt.top().second;
        amt.pop();
    }
    cout << res << endl;
}

int main() {
    cin.tie(0)->sync_with_stdio(0);
    cout << fixed << setprecision(9);

    unordered_map<int,int> cnt;
    int x;
    while (cin >> x) ++cnt[x];

    solve(cnt, false);
    solve(cnt, true);
}
