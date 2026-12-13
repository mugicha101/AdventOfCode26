#include "./setup.h"

int solve(const string &s) {
    string t;

    auto checkLen = [&](int l) {
        for (int i = 0; i < s.size(); ++i) {
            int j = i % l;
            char c = s[i];
            if (c == '?') continue;
            if (t[j] == '?') t[j] = c;
            else if (t[j] != c) return false;
        }
        return true;
    };
    for (int l = 1; l < s.size(); ++l) {
        t += ' ';
        for (int i = 0; i < l; ++i) t[i] = s[i];
        if (checkLen(l)) {
            return l;
        }
    }
    return s.size();
}

void solveA(const vector<string> &input) {
    START_A
    int res = 0;
    for (auto &s : input) {
        res += solve(s);
    }
    END_A

    cout << res << "\n";
}

void solveB(const vector<string> &input) {
    START_B
    string s;
    for (const string &t : input) s += t;
    int res = solve(s);
    END_B

    cout << res << "\n";
}

int main() {
    cin.tie(0)->sync_with_stdio(0);
    cout << fixed << setprecision(9);

    START_SETUP
    vector<string> input(1);
    while (cin >> input.back()) input.emplace_back();
    input.pop_back();
    END_SETUP

    solveA(input);
    solveB(input);
}
