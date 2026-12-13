#include "./setup.h"

int solve(unordered_map<int,int> &cnt, bool p2) {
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
    return res;
}

void solveA(unordered_map<int,int> &cnt) {
    START_A
    int res = solve(cnt, false);
    END_A

    cout << res << "\n";
}

void solveB(unordered_map<int,int> &cnt) {
    START_B
    int res = solve(cnt, true);
    END_B

    cout << res << "\n";
}

int main() {
    cin.tie(0)->sync_with_stdio(0);
    cout << fixed << setprecision(9);

    START_SETUP
    unordered_map<int,int> cnt;
    int x;
    while (cin >> x) ++cnt[x];
    END_SETUP

    solveA(cnt);
    solveB(cnt);
}
