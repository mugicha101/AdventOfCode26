#include "./setup.h"

void solveA(string s, int off, int len) {
    START_A
    for (int n = 1; s.size() < off + len; ++n) {
        int k = s.size();
        s += s.substr(n-1, n);
        reverse(s.begin() + k, s.end());
    }
    END_A
    
    cout << s.substr(off, len) << "\n";
}

void solveB(string s, ll off, int len) {
    START_B
    off += 100000000000000LL;
    ll k = s.size();

    // for each char, resolve which copy op its in and go to its source
    // nth op appends at k + sum(1..<n) = k + n*(n-1)/2
    // need k + n * (n-1) / 2 >= t where t is current index being resolved
    //      n^2 - n + 2k - 2t >= 0
    //      n >= 1 + sqrt(1 - 8k + 8t) / 2
    string res(len, '?');
    for (ll i = off; i < off + len; ++i) {
        ll t = i;
        while (t >= s.size()) {
            ll n = floor((1.L + sqrt((ld)(1LL - 8 * k + 8 * t))) * 0.5L);
            ll absOff = k + n * (n-1) / 2;
            ll cpEnd = n * 2 - 2;
            assert(t >= absOff && t < absOff + n);
            t = cpEnd - (t - absOff);
        }
        res[i-off] = s[t];
    }
    END_B

    cout << res << "\n";
}

int main() {
    cin.tie(0)->sync_with_stdio(0);
    cout << fixed << setprecision(9);

    START_SETUP
    string _, s;
    int off, len;
    cin >> _ >> s;
    cin >> _ >> _ >> off;
    cin >> _ >> _ >> len;
    --off;
    END_SETUP

    solveA(s, off, len);
    solveB(s, off, len);
}
