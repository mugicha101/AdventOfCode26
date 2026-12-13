#include "./setup.h"

void solveA(const vector<string> &grid) {
    START_A
    int rows = grid.size();
    int cols = grid[0].size();
    int res = 0;
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            if (grid[r][c] != '#') continue;

            int cap = min(rows-r, cols-c);
            for (int s = 1; s < cap; ++s) {
                res += grid[r+s][c] == '#' && grid[r][c+s] == '#' && grid[r+s][c+s] == '#';
            }
        }
    }
    END_A
    
    cout << res << "\n";
}

void solveB(const vector<string> &grid) {
    START_B
    int rows = grid.size();
    int cols = grid[0].size();
    int res = 0;
    for (int ar = 0; ar < rows; ++ar) {
        for (int ac = 0; ac < cols; ++ac) {
            if (grid[ar][ac] != '#') continue;

            for (int br = 0; br < rows; ++br) {
                for (int bc = 0; bc < cols; ++bc) {
                    if (grid[br][bc] != '#') continue;
                    
                    int dr = br - ar;
                    int dc = bc - ac;
                    if (dr == 0 && dc == 0) continue;

                    // rotate around using a-b as first side
                    // all squares will be counted 4 times

                    int r = br;
                    int c = bc;
                    auto step = [&]() {
                        swap(dr,dc);
                        dc = -dc;
                        r += dr;
                        c += dc;
                        return r >= 0 && c >= 0 && r < rows && c < cols && grid[r][c] == '#';
                    };
                    res += step() && step();
                }
            }
        }
    }
    res /= 4;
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
