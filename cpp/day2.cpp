#include "./setup.h"

const string p = "roygbv";
char val[256];

void solveA(const string &s) {
    int x = 0;
    int res = 0;
    for (char c : s) {
        res += c <= x ? p.size()+c-x : c-x;
        x = c;
    }
    cout << res << "\n";
}

void solveB(const string &s) {
    int cnt[6] = {};
    for (char c : s) ++cnt[c];
    int curr = 0;
    int res = 0;
    for (int i = 0; i < s.size(); ++i) {
        int dist = 6;
        while (cnt[(curr + dist) % 6] == 0) --dist;
        res += dist;
        curr = (curr + dist) % 6;
        --cnt[curr];
    }
    cout << res << "\n";
}

int main() {
    cin.tie(0)->sync_with_stdio(0);
    cout << fixed << setprecision(9);

    for (int i = 0; i < p.size(); ++i) {
        val[p[i]] = i;
    }

    string s; cin >> s;
    for (char &c : s) c = val[c];
    solveA(s);
    solveB(s);
}
