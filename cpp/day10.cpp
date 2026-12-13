#include "./setup.h"


void solveA(const vector<vector<string>> &grids) {
    START_A
    ll res = 1;
    for (vector<string> grid : grids) {
        int rows = grid.size();
        int cols = grid[0].size();
        queue<pair<int,int>> q;
        ll cost = 0;
        for (int r = 0; r < rows; ++r) {
            for (int c = 0; c < cols; ++c) {
                if (grid[r][c] != '@') continue;

                q.emplace(r,c);
                int endFound = false;
                int d = 0;
                while (!endFound) {
                    ++d;
                    assert(!q.empty());
                    for (int qi = q.size(); qi > 0; --qi) {
                        auto [r,c] = q.front();
                        q.pop();
                        auto check = [&](int nr, int nc) {
                            if (grid[nr][nc] != '.') return grid[nr][nc] == 'S';
                            grid[nr][nc] = 'X';
                            q.emplace(nr,nc);
                            return false;
                        };
                        if (check(r-1, c) || check(r+1, c) || check(r, c-1) || check(r, c+1)) {
                            endFound = true;
                            break;
                        }
                    }
                }
                cost += d;
            }
        }
        res *= cost;
    }
    END_A
    
    cout << res << "\n";
}

struct State {
    vector<array<int,2>> pos;
    uint64_t pdist; // ops to reach current pos
    uint64_t ddist; // lower bound on ops to reach goal state
    uint64_t posId;

    State(uint64_t pdist, uint64_t ddist, vector<array<int,2>> pos, uint64_t posId) : pdist(pdist), ddist(ddist), pos(pos), posId(posId) {}

    static State from(uint64_t pdist, const vector<array<int,2>> &pos, const vector<array<int,2>> &dsts, int rows, int cols) {
        uint64_t ddist = 0;
        uint64_t posId = 0;
        for (int i = 0; i < pos.size(); ++i) {
            uint64_t d = abs(pos[i][0] - dsts[i][0]) + abs(pos[i][1] - dsts[i][1]);
            ddist = max(ddist, d);
            posId = posId * rows * cols + cols * pos[i][0] + pos[i][1];
        }
        return State(pdist, ddist, pos, posId);
    }

    inline bool operator<(const State &other) const {
        return pdist + ddist > other.pdist + other.ddist;
    }
};

void solveB(const vector<vector<string>> &grids) {
    START_B
    ll res = 1;
    for (vector<string> grid : grids) {
        int rows = grid.size();
        int cols = grid[0].size();
        vector<array<int,2>> srcs;
        vector<array<int,2>> dsts;
        for (int r = 0; r < rows; ++r) {
            for (int c = 0; c < cols; ++c) {
                if (grid[r][c] != '@') continue;

                srcs.push_back({r,c});
                queue<pair<int,int>> q;
                q.emplace(r,c);
                while (true) {
                    auto [r,c] = q.front();
                    q.pop();

                    auto check = [&](int nr, int nc) {
                        if (grid[nr][nc] == '.') {
                            q.emplace(nr,nc);
                            grid[nr][nc] = 'X';
                            return false;
                        } else if (grid[nr][nc] == 'S') {
                            dsts.push_back({nr,nc});
                            return true;
                        } else {
                            return false;
                        }
                    };
                    if (check(r-1, c) || check(r+1, c) || check(r, c-1) || check(r, c+1)) {
                        break;
                    }
                }
            }
        }

        // A* search
        map<vector<array<int,2>>,int> seen;
        
        priority_queue<State> pq;
        pq.push(State::from(0, srcs, dsts, rows, cols));
        seen[srcs] = 0;
        while (!pq.empty()) {
            State curr = pq.top();
            pq.pop();
            if (curr.ddist == 0) {
                res *= curr.pdist;
                break;
            }
            if (curr.pdist != seen[curr.pos]) continue;

            auto check = [&](int dr, int dc) {
                vector<array<int,2>> pos = curr.pos;
                for (int i = 0; i < pos.size(); ++i) {
                    if (grid[pos[i][0] + dr][pos[i][1] + dc] == '#') continue;

                    pos[i][0] += dr;
                    pos[i][1] += dc;
                }
                State s = State::from(curr.pdist + 1, pos, dsts, rows, cols);
                auto it = seen.find(pos);
                if (it == seen.end()) {
                    seen[pos] = s.pdist;
                } else {
                    if (it->second <= s.pdist) return;
                    it->second = s.pdist;
                }
                pq.push(s);
            };
            check(-1,0);
            check(1,0);
            check(0,-1);
            check(0,1);
        }
    }
    END_B

    cout << res << "\n";
}

int main() {
    cin.tie(0)->sync_with_stdio(0);
    cout << fixed << setprecision(9);

    START_SETUP
    vector<vector<string>> grids(1);
    string s;
    while (getline(cin, s)) {
        if (s.size() == 0) grids.emplace_back();
        else grids.back().push_back(s);
    }
    END_SETUP

    solveA(grids);
    solveB(grids);
}