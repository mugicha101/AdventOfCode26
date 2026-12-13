#include "./setup.h"

void solveA(const vector<vector<int>> &adj) {
    START_A

    // if adjacent to 2, must be corner
    // BFSing from corners will eventually leave just the center
    
    queue<int> q;
    vector<bool> seen(adj.size());
    for (int i = 0; i < adj.size(); ++i) {
        if (adj[i].size() == 2) {
            seen[i] = true;
            q.push(i);
        }
    }
    while (q.size() > 1) {
        int curr = q.front();
        q.pop();
        for (int next : adj[curr]) {
            if (seen[next]) continue;

            seen[next] = true;
            q.push(next);
        }
    }
    END_A

    cout << q.front()+1 << "\n";
}

void solveB(const vector<vector<int>> &adj) {
    START_B
    
    // fix positions of corners
    // find positions by determining distance to each corner
    // transform to match fixed positions

    int n = adj.size();
    int pts = n;
    for (int i = 0; i < n; ++i) pts -= adj[i].size() == 0;
    int side = 1;
    while (side*side < pts) ++side;
    vector<int> corners;
    for (int i = 0; i < n; ++i) {
        if (adj[i].size() == 2) corners.push_back(i);
    }

    vector<vector<int>> cdist(n, vector<int>(4, INT_MAX));
    queue<int> q;
    for (int i = 0; i < 4; ++i) {
        q.push(corners[i]);
        cdist[corners[i]][i] = 0;
        int dist = 0;
        while (!q.empty()) {
            ++dist;
            for (int qi = q.size(); qi > 0; --qi) {
                int curr = q.front();
                q.pop();
                for (int next : adj[curr]) {
                    if (cdist[next][i] != INT_MAX) continue;

                    cdist[next][i] = dist;
                    q.push(next);
                }
            }
        }
    }

    vector<pair<int,int>> pos(n, {-1,-1});
    pos[corners[0]] = {0,0};
    int diag = 1;
    for (int i = 2; i < 4; ++i) {
        if (cdist[corners[0]][i] > cdist[corners[0]][diag]) {
            diag = i;
            break;
        }
    }
    pos[corners[diag]] = {side-1, side-1};
    bool first = false;
    for (int i = 1; i < 4; ++i) {
        if (i == diag) continue;

        pos[corners[i]] = first ? make_pair(side-1, 0) : make_pair(0, side-1);
        first = true;
    }

    q.push(corners[0]);
    while (!q.empty()) {
        int curr = q.front();
        q.pop();
        for (int next : adj[curr]) {
            if (pos[next].first != -1) continue;
            
            auto check = [&](int dx, int dy) {
                int x = pos[curr].first + dx;
                int y = pos[curr].second + dy;
                bool valid = true;
                for (int i = 0; valid && i < 4; ++i) {
                    int c = corners[i];
                    int d = abs(x - pos[c].first) + abs(y - pos[c].second);
                    valid = cdist[next][i] == d;
                }
                if (!valid) return false;

                pos[next] = {x,y};
                q.push(next);
                return true;
            };
            assert(check(-1,0) || check(1,0) || check(0,-1) || check(0,1));
        }
    }

    int act[3][2] = {{47,30}, {29,59}, {56,35}};
    
    // shift to align 0
    int sx = act[0][0] - pos[0].first;
    int sy = act[0][1] - pos[0].second;
    for (int i = 0; i < n; ++i) {
        pos[i].first += sx;
        pos[i].second += sy;
    }

    // rotate around pos 0
    int mat[2][2] = {{1,0},{0,1}};
    int rot[2][2] = {0,1,-1,0};
    auto [x,y] = pos[1];
    int tx = act[1][0], ty = act[1][1];
    x -= act[0][0];
    y -= act[0][1];
    tx -= act[0][0];
    ty -= act[0][1];

    while (
        tx != mat[0][0] * x + mat[0][1] * y
        || ty != mat[1][0] * x + mat[1][1] * y
    ) {
        int a = rot[0][0] * mat[0][0] + rot[0][1] * mat[1][0];
        int b = rot[0][0] * mat[0][1] + rot[0][1] * mat[1][1];
        int c = rot[1][0] * mat[0][0] + rot[1][1] * mat[1][0];
        int d = rot[1][0] * mat[0][1] + rot[1][1] * mat[1][1];
        mat[0][0] = a;
        mat[0][1] = b;
        mat[1][0] = c;
        mat[1][1] = d;
    }
    for (int i = 0; i < n; ++i) {
        auto [x,y] = pos[i];
        x -= act[0][0];
        y -= act[0][1];
        int nx = mat[0][0] * x + mat[0][1] * y;
        y = mat[1][0] * x + mat[1][1] * y;
        x = nx;
        x += act[0][0];
        y += act[0][1];
        pos[i] = {x,y};
    }
    END_B

    cout << pos[2025].first << "," << pos[2025].second << "\n";
}

int main() {
    cin.tie(0)->sync_with_stdio(0);
    cout << fixed << setprecision(9);

    START_SETUP
    vector<vector<int>> adj;
    string s;
    while (getline(cin, s)) {
        s += ';';
        vector<int> vals;
        int j = 0;
        for (int i = 0; i < s.size(); ++i) {
            if (s[i] >= '0' && s[i] <= '9') continue;

            vals.push_back(stoi(s.substr(j, i-j))-1);
            j = i+1;
        }
        int m = *max_element(all(vals));
        if (adj.size() <= m) adj.resize(m+1);
        for (int i = 1; i < vals.size(); ++i) {
            adj[vals[0]].push_back(vals[i]);
            adj[vals[i]].push_back(vals[0]);
        }
    }
    END_SETUP

    solveA(adj);
    solveB(adj);
}
