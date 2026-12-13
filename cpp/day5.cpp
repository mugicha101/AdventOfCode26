#include "./setup.h"

bool partB;

void dfs(unordered_set<int> &seen, const vector<array<char,3>> &ops, int curr, int d) {
    if (partB && curr > 9999) return;
    if (seen.find(curr) != seen.end()) return;
    seen.insert(curr);
    if (!partB && d == 3) return;
    for (int i = 0; i < ops.size(); ++i) {
        auto [t,a,b] = ops[i];
        switch (t) {
            case 0:
                dfs(seen, ops, curr * 10 + a, d+1);
                break;
            case 1:
                dfs(seen, ops, curr * a, d+1);
                break;
            case 2:
                dfs(seen, ops, curr / a, d+1);
                break;
            case 3: {
                string s = to_string(curr);
                for (char &c : s) if (c == a) c = b;
                dfs(seen, ops, stoi(s), d+1);
            } break;
            case 4: {
                std::stringstream ss;
                ss << oct << curr;
                dfs(seen, ops, stoi(ss.str()), d+1);
            } break;
            case 5:
                dfs(seen, ops, curr / 10, d+1);
                break;
        }
    }
}

int solve(const vector<array<char,3>> &ops) {
    unordered_set<int> seen;
    dfs(seen, ops, 0, 0);
    int res = 0;
    for (int x : seen) res += x;
    return res;
}

void solveA(const vector<array<char,3>> &ops) {
    START_A
    partB = false;
    int res = solve(ops);
    END_A
    
    cout << res << "\n";
}

void solveB(const vector<array<char,3>> &ops) {
    START_B
    partB = true;
    int res = solve(ops);
    END_B

    cout << res << "\n";
}

int main() {
    cin.tie(0)->sync_with_stdio(0);
    cout << fixed << setprecision(9);

    START_SETUP
    string s;
    vector<array<char,3>> ops; // 0: push, 1: mult, 2: div, 3: replace, 4: oct, 5: back
    string::iterator it;
    while (cin >> s) {
        s = s.substr(1, s.size()-2);
        if (s.size() == 1) {
            ops.push_back({0, (char)(s[0]-'0'), 0});
        } else if (s[0] == '*') {
            ops.push_back({1, (char)(s[1]-'0'),0});
        } else if (s[0] == '/') {
            ops.push_back({2, (char)(s[1]-'0'), 0});
        } else if (s.size() == 4 && s[1] == '-') {
            ops.push_back({3, s[0], s[3]});
        } else if (s == "oct") {
            ops.push_back({4, 0, 0});
        } else if (s == "bksp") {
            ops.push_back({5, 0, 0});
        } else {
            assert(false);
        }
    }
    END_SETUP

    solveA(ops);
    solveB(ops);
}
