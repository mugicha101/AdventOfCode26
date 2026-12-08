#include "./setup.h"

void solveA(string s, int off, int len) {
    for (int n = 1; s.size() < off + len; ++n) {
        int k = s.size();
        s += s.substr(n-1, n);
        reverse(s.begin() + k, s.end());
    }
    cout << s.substr(off, len) << "\n";
}

void solveB(string s, ll off, int len) {
    off += 100000000000000LL;

    // resolve each char using constructed list of recursive copy intervals
    vector<array<ll,3>> itvs; // abs offset, copy start, copy end
    itvs.push_back({0,0,(ll)s.size()-1});
    ll sl = s.size();
    for (ll n = 1; sl < off + len; ++n) {
        itvs.push_back({sl, n-1, n*2-2});
        sl += n;
    }
    for (ll i = off; i < off + len; ++i) {
        ll t = i;
        while (t >= s.size()) {
            int l = 0;
            int r = itvs.size()-1;
            while (l != r) {
                int m = (l + r + 1) >> 1;
                if (t >= itvs[m][0]) l = m;
                else {
                    r = m-1;
                }
            }
            auto [absOff, itvStart, itvEnd] = itvs[l];
            t = itvEnd - (t - absOff);
        }
        cout << s[t];
    }
    cout << "\n";
}

int main() {
    cin.tie(0)->sync_with_stdio(0);
    cout << fixed << setprecision(9);

    string _, s;
    int off, len;
    cin >> _ >> s;
    cin >> _ >> _ >> off;
    cin >> _ >> _ >> len;
    --off;
    solveA(s, off, len);
    solveB(s, off, len);
}
