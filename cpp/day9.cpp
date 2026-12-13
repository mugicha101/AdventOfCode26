#include "./setup.h"

inline bool hasSide(char curr, int side) {
    switch (curr) {
        case '|': return ((0b1100 >> side) & 1);
        case '-': return ((0b0011 >> side) & 1);
        case 'F': return ((0b1010 >> side) & 1);
        case '7': return ((0b1001 >> side) & 1);
        case 'L': return ((0b0110 >> side) & 1);
        case 'J': return ((0b0101 >> side) & 1);
        case '#': return false;
        default: assert(false);
    }
}

inline int oppSide(int side) {
    return (side < 2 ? 1 : 5) - side;
}

const int dirs[4][2] = {{0,-1},{0,1},{-1,0},{1,0}};

struct UnionFind {
    vector<int> uf;
    vector<int> rank;
    int comps;
    UnionFind(int size) : uf(size), rank(size), comps(size) {
        iota(uf.begin(), uf.end(), 0);
    }

    int find(int x) {
        if (uf[x] != x) uf[x] = find(uf[x]);
        return uf[x];
    }

    bool merge(int a, int b) {
        int ra = find(a);
        int rb = find(b);
        if (ra == rb) return false;

        --comps;
        if (ra > rb) {
            uf[rb] = ra;
        } else {
            uf[ra] = rb;
            rank[rb] += rank[ra] == rank[rb];
        }
        return true;
    }
};

void deduceBFS(vector<string> &grid, vector<vector<array<int,4>>> &stat, bool first) {
    int rows = grid.size();
    int cols = grid[0].size();
    queue<pair<int,int>> q;

    auto deduce = [&](int r, int c) -> bool {
        assert(grid[r][c] == '.');

        auto &[sl,sr,su,sd] = stat[r][c];
        int con = count(all(stat[r][c]), 1);
        int blk = count(all(stat[r][c]), 2);
        if (blk == 2) {
            for (auto &s : stat[r][c]) if (s == 0) {
                s = 1;
                ++con;
            }
        }
        // cout << r << " " << c << " " << stat[r][c] << " " << con << " " << blk << endl;
        assert(con <= 2 && blk <= 2);
        if (con < 2) return false;

        if (sl == 1) {
            if (su == 1) {
                grid[r][c] = 'J';
            } else if (sd == 1) {
                grid[r][c] = '7';
            } else {
                grid[r][c] = '-';
            }
        } else if (sr == 1) {
            if (su == 1) {
                grid[r][c] = 'L';
            } else {
                grid[r][c] = 'F';
            }
        } else {
            grid[r][c] = '|';
        }

        // cout << grid[r][c] << endl;
        // for (string &s : grid) {
        //     cout << s << "\n";
        // }
        // cout << "\n";
        q.emplace(r,c);
        return true;
    };
    auto prop = [&](int r, int c) {
        // cout << "PROP " << r << " " << c << endl;
        auto checkSide = [&](int sr, int sc, int side, bool blocked) {
            if (sr < 0 || sc < 0 || sr >= rows || sc >= cols) return;
            stat[sr][sc][side] = blocked ? 2 : 1;
            if (grid[sr][sc] == '.') deduce(sr,sc);
        };
        auto check = [&](bool leftBlocked, bool rightBlocked, bool upBlocked, bool downBlocked) {
            checkSide(r, c-1, 1, leftBlocked);
            checkSide(r, c+1, 0, rightBlocked);
            checkSide(r-1, c, 3, upBlocked);
            checkSide(r+1, c, 2, downBlocked);
        };
        switch (grid[r][c]) {
            case '#':
                check(1,1,1,1);
                break;
            case '-':
                check(0,0,1,1);
                break;
            case '|':
                check(1,1,0,0);
                break;
            case 'F':
                check(1,0,1,0);
                break;
            case '7':
                check(0,1,1,0);
                break;
            case 'L':
                check(1,0,0,1);
                break;
            case 'J':
                check(0,1,0,1);
                break;
            default:
                assert(false);
        }
    };

    // tile can be deduced when # connected = 2 or # blocked = 2
    for (int r = 0; r < rows; ++r) {
        stat[r][0][0] = 2;
        stat[r][cols-1][1] = 2;
    }
    for (int c = 0; c < cols; ++c) {
        stat[0][c][2] = 2;
        stat[rows-1][c][3] = 2;
    }
    if (first) {
        for (int r = 0; r < rows; ++r) {
            for (int c = 0; c < cols; ++c) {
                if (grid[r][c] != '.') prop(r,c);
            }
        }
    }
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            if (grid[r][c] == '.') deduce(r,c);
        }
    }
    while (!q.empty()) {
        auto [r,c] = q.front();
        q.pop();
        prop(r,c);
    }
}

ll calcCost(const vector<string> &grid) {
    int rows = grid.size();
    int cols = grid[0].size();
    uint8_t cost[256] = {};
    cost['|'] = 2;
    cost['-'] = 3;
    cost['F'] = 5;
    cost['7'] = 7;
    cost['L'] = 11;
    cost['J'] = 13;
    ll totalCost = 0;
    for (int r = 0; r < rows; ++r) {
        // cout << grid[r] << endl;
        for (int c = 0; c < cols; ++c) {
            totalCost += (ll)cost[grid[r][c]] * (ll)(1 + c * 1000 + r);
        }
    }
    return totalCost;
}

bool constrain(vector<string> &grid, vector<vector<array<int,4>>> &stat) {
    // for pairs of adjacent '.' tiles connected with a single other fixed tile, determine whether they can connect to each other without causing a connected component
    int rows = grid.size();
    int cols = grid[0].size();
    bool succ = false;
    struct UnionFind uf(rows * cols);
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            if (grid[r][c] == '.') continue;
            for (int side = 0; side < 4; ++side) {
                int nr = r + dirs[side][0];
                int nc = c + dirs[side][1];
                if (!hasSide(grid[r][c], side)) continue;

                uf.merge(r * cols + c, nr * cols + nc);
            }
        }
    }

    for (int ar = 0; ar < rows; ++ar) {
        for (int ac = 0; ac < cols; ++ac) {
            if (grid[ar][ac] != '.' || count(all(stat[ar][ac]), 1) == 0) continue;

            for (int as = 0; as < 4; ++as) {
                if (stat[ar][ac][as]) continue;

                int br = ar + dirs[as][0];
                int bc = ac + dirs[as][1];
                int bs = oppSide(as);
                if (grid[br][bc] != '.' || count(all(stat[br][bc]), 1) == 0) continue;
                if (uf.find(ar * cols + ac) != uf.find(br * cols + bc)) continue;

                stat[ar][ac][as] = 2;
                stat[br][bc][bs] = 2;
                succ = true;
            }
        }
    }

    return succ;
}

ll solve(vector<string> &grid, bool partB) {
    int rows = grid.size();
    int cols = grid[0].size();

    // stat[r][c][side] = status for side of r,c
    // (side=0: left, side=1: right, side=2: up, side=3: down) (status=0: unknown, status=1: connected, status=2: blocked)
    vector<vector<array<int,4>>> stat(rows, vector<array<int,4>>(cols));
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            stat[r][c] = {0,0,0,0};
        }
    }
    deduceBFS(grid, stat, true);
    if (partB) {
        while (constrain(grid, stat)) {
            deduceBFS(grid, stat, false);
        }
        assert(all_of(all(grid), [](string &row) { return row.find('.') == string::npos; }));
    }
    return calcCost(grid);
}

void solveA(vector<string> grid) {
    START_A
    ll res = solve(grid, false);
    END_A

    cout << res << "\n";
}

void solveB(vector<string> grid) {
    START_B
    ll res = solve(grid, true);
    END_B
    
    cout << res << "\n";
}

int main() {
    cin.tie(0)->sync_with_stdio(0);
    cout << fixed << setprecision(9);

    START_SETUP
    vector<string> grid(1);
    while (cin >> grid.back()) grid.emplace_back();
    grid.pop_back();
    END_SETUP

    solveA(grid);
    solveB(grid);
}
