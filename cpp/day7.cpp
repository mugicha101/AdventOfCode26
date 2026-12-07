#include "./setup.h"

void dump(const unordered_map<string,int> &idmap, Eigen::VectorXd &pos, const string &target) {
    auto it = idmap.find(target);
    assert(it != idmap.end());
    cout << (int)round(pos(it->second*2)) << "," << (int)round(pos(it->second*2+1)) << "\n";
}

void solveA(const unordered_map<string,int> &idmap, Eigen::VectorXd &pos) {
    dump(idmap, pos, "SHOVEL");
}

void solveB(const unordered_map<string,int> &idmap, Eigen::VectorXd &pos) {
    dump(idmap, pos, "X");
}

int main() {
    cin.tie(0)->sync_with_stdio(0);
    cout << fixed << setprecision(9);

    string s;
    unordered_map<string,int> idmap;
    vector<string> label;
    vector<vector<int>> adj; // node -> adj edge
    auto getId = [&](const string &key) {
        auto it = idmap.find(key);
        if (it != idmap.end()) return it->second;
        int id = idmap[key] = idmap.size();
        label.push_back(key);
        adj.emplace_back();
        return id;
    };
    auto parseCoord = [](const string &t) {
        int d = t.find(',');
        return make_pair(stoi(t.substr(0,d)), stoi(t.substr(d+1)));
    };
    vector<vector<string>> rels;
    while (getline(cin, s)) {
        rels.emplace_back();
        vector<string> &segs = rels.back();
        int j = 0;
        for (int i = 0; i < s.size(); ++i) {
            if (s[i] != ' ') continue;

            segs.push_back(s.substr(j, i-j));
            j = i+1;
        }
        segs.push_back(s.substr(j));
        getId(segs[0]);
        
        if (segs.size() == 4) {
            // is at
        } else if (segs.size() == 5) {
            // rel to
            getId(segs[4]);
        } else {
            // between
            assert(segs.size() == 6);
            getId(segs[3]);
            getId(segs[5]);
        }
    }
    Eigen::MatrixXd A = Eigen::MatrixXd::Zero(rels.size() * 2, idmap.size() * 2);
    Eigen::VectorXd b = Eigen::VectorXd::Zero(rels.size() * 2);
    for (int i = 0; i < rels.size(); ++i) {
        vector<string> &segs = rels[i];
        int curr = idmap[segs[0]];
        if (segs.size() == 4) {
            // is at
            auto [x,y] = parseCoord(segs[3]);
            A(i*2,curr*2) = 1;
            A(i*2+1,curr*2+1) = 1;
            b(i*2) = x;
            b(i*2+1) = y;
        } else if (segs.size() == 5) {
            // rel to
            int other = idmap[segs[4]];
            auto [dx,dy] = parseCoord(segs[2]);
            A(i*2,curr*2) = 1;
            A(i*2,other*2) = -1;
            A(i*2+1,curr*2+1) = 1;
            A(i*2+1,other*2+1) = -1;
            b(i*2) = dx;
            b(i*2+1) = dy;
        } else {
            // between
            assert(segs.size() == 6);
            int a = idmap[segs[3]];
            int b = idmap[segs[5]];
            A(i*2,curr*2) = 2;
            A(i*2,a*2) = -1;
            A(i*2,b*2) = -1;
            A(i*2+1,curr*2+1) = 2;
            A(i*2+1,a*2+1) = -1;
            A(i*2+1,b*2+1) = -1;
        }
    }
    Eigen::VectorXd pos = A.fullPivLu().solve(b);
    solveA(idmap, pos);
    solveB(idmap, pos);
}
