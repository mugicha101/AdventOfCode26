#include "./setup.h"

struct Room {
    char label;
    vector<vector<uint8_t>> rec; // (r,c) -> id of recursive room
    vector<vector<bool>> mun; // (r,c) -> 1='#', 0='.'

    void dump(const vector<Room> &rooms) const {
        cout << "ROOM " << label << ":\n";
        cout << "REC:\n";
        for (auto &row : rec) {
            for (uint8_t r : row) cout << rooms[r].label;
            cout << "\n";
        }
        cout << "MUN:\n";
        for (auto &row : mun) {
            for (bool b : row) {
                cout << (b ? '#' : '.');
            }
            cout << '\n';
        }
        cout << "\n";
    }
};

struct Layer {
    const int n;
    const array<array<int,2>,4> sideRC;
    constexpr static int8_t sideD[4][2] = {{0,-1},{-1,0},{0,1},{1,0}};

    // (row, col, inner tile side) -> shortest path from (0,0,0)
    // 0 is left side, 1 is top side, 2 is right side, 3 is bottom side
    vector<vector<ll>> sp; // (src side, dst side) -> shortest dist between src and dst side

    Layer(int n) : n(n), sideRC{{{n >> 1, 0}, {0, n >> 1}, {n >> 1, n-1}, {n-1, n >> 1}}}, sp(4, vector<ll>(4, INF)) {}

    inline int oppSide(int s) const {
        return (s + 2) & 0b11;
    }

    void recSP(const Room &room, const vector<Layer> &inner) {
        const vector<vector<uint8_t>> &grid = room.rec;
        for (int src = 0; src < 4; ++src) {
            vector<vector<vector<ll>>> dist(n, vector<vector<ll>>(n, vector<ll>(4, INF)));
            priority_queue<tuple<ll,int,int,int>, vector<tuple<ll,int,int,int>>, greater<tuple<ll,int,int,int>>> pq;
            auto check = [&](int r, int c, int s, ll d) {
                if (dist[r][c][s] <= d) return;
                dist[r][c][s] = d;
                pq.emplace(d,r,c,s);
            };
            check(sideRC[src][0], sideRC[src][1], src, 0LL);
            while (!pq.empty()) {
                auto [d,r,c,s] = pq.top();
                pq.pop();
                if (d > dist[r][c][s]) continue;
                
                // intra tile
                const Layer &t = inner[grid[r][c]];
                for (int ns = 0; ns < 4; ++ns) {
                    check(r, c, ns, d + t.sp[s][ns]);
                }

                // inter tile
                int nr = r + sideD[s][0];
                int nc = c + sideD[s][1];
                if (min(nr,nc) >= 0 && max(nr,nc) < n) check(nr, nc, oppSide(s), d + 1);
            }
            for (int dst = 0; dst < 4; ++dst) {
                sp[src][dst] = dist[sideRC[dst][0]][sideRC[dst][1]][dst];
            }

            // ensure that cannot reach other edge any other way (not exhaustive but good enough surely they are not evil)
            // if (src != 0) {
            //     for (int r = 0; r < n; ++r) {
            //         assert(r == (n >> 1) || dist[r][0][0] == INF);
            //     }
            // }
            // if (src != 1) {
            //     for (int c = 0; c < n; ++c) {
            //         assert(c == (n >> 1) || dist[0][c][1] == INF);
            //     }
            // }
            // if (src != 2) {
            //     for (int r = 0; r < n; ++r) {
            //         assert(r == (n >> 1) || dist[r][n-1][2] == INF);
            //     }
            // }
            // if (src != 3) {
            //     for (int c = 0; c < n; ++c) {
            //         assert(c == (n >> 1) || dist[n-1][c][3] == INF);
            //     }
            // }
        }
    }

    void munSP(const Room &room) {
        const vector<vector<bool>> &grid = room.mun;
        for (int src = 0; src < 4; ++src) {
            vector<vector<ll>> dist(n, vector<ll>(n, INF));
            queue<tuple<int,int,int>> q;
            auto check = [&](int r, int c, int d) {
                if (grid[r][c] || dist[r][c] <= d) return;
                dist[r][c] = d;
                q.emplace(r,c,d);
            };
            check(sideRC[src][0], sideRC[src][1], 0);
            while (!q.empty()) {
                auto [r,c,d] = q.front();
                q.pop();
                if (r) check(r-1, c,d+1);
                if (c) check(r,c-1,d+1);
                if (r+1 < n) check(r+1, c, d+1);
                if (c+1 < n) check(r, c+1, d+1);
            }
            for (int dst = 0; dst < 4; ++dst) {
                sp[src][dst] = dist[sideRC[dst][0]][sideRC[dst][1]];
            }
        }
    }
};

int main() {
    cin.tie(0)->sync_with_stdio(0);
    cout << fixed << setprecision(9);
    
    START_SETUP
    uint8_t idMap[256] = {};
    memset(idMap, UINT8_MAX, sizeof(idMap));
    vector<Room> rooms;
    auto getId = [&](char room) {
        if (idMap[room] == UINT8_MAX) {
            idMap[room] = rooms.size();
            rooms.emplace_back();
            rooms.back().label = room;
        }
        return idMap[room];
    };
    string s;
    while (getline(cin, s)) {
        assert(s.substr(0, 4) == "Room");
        uint8_t id = getId(s[6]);
        getline(cin, s);
        while (getline(cin, s) && !s.empty()) {
            rooms[id].rec.emplace_back();
            rooms[id].rec.back().reserve(s.size());
            for (char c : s) {
                int cid = getId(c);
                rooms[id].rec.back().push_back(cid);
            }
        }
        while (getline(cin, s) && !s.empty()) {
            rooms[id].mun.emplace_back(s.size());
            for (int i = 0; i < s.size(); ++i) rooms[id].mun.back()[i] = s[i] == '#';
        }
        getline(cin, s);
        assert(rooms[id].mun.size() == rooms[id].mun[0].size());
        assert(rooms[id].rec.size() == rooms[id].rec[0].size());
        assert(rooms[id].mun.size() == rooms[id].rec.size());
        assert(rooms[id].rec.size() == rooms[0].rec.size());
    }
    END_SETUP

    // for (const Room &rm : rooms) {
    //     rm.dump(rooms);
    // }

    // precalculate for each layer the shortest path from any edge tile to any other edge tile (INF if either is #)
    // position in layer i: (r,c,k) where on edge position k of layer i-1 tile (k assigned clockwise starting from top left)
    // notice: each mundane tile has entrances only at middle of each side
    // thus calculating SP between each mundane side is sufficient
    // 8 recursive layers with 1 mundane layer
    // top layer side length: 19^8 mundane tiles (too large)
    
    // assume that each layer also only has entrances at the middle of sides
    // shown by brute force expanding
    // shortest path only needs 4 sides
    // at recursive layer i, only need shortest path to (row, col, side of inner tile)

    START_A
    int n = rooms[0].mun.size();
    vector<Layer> curr(rooms.size(), Layer(n)), next(rooms.size(), Layer(n));
    for (int i = 0; i < rooms.size(); ++i) {
        curr[i].munSP(rooms[i]);
    }
    for (int l = 0; l < 9; ++l) {
        for (int i = 0; i < rooms.size(); ++i) {
            next[i].recSP(rooms[i], curr);
        }
        swap(curr, next);

        // ensure that only opening are midpoints
    }
    END_A
    
    cout << curr[idMap['T']].sp[0][2] << "\n";
}