#include <chrono>
#define _USE_MATH_DEFINES
#include <bits/stdc++.h>
#include <bits/extc++.h>

using namespace std;
using namespace std::chrono_literals;

// using namespace __gnu_pbds;
// template <class T>
// using ordered_set = tree<T, null_type, less<T>, rb_tree_tag, tree_order_statistics_node_update>;
// template <class T>
// using ordered_multiset = tree<T, null_type, less_equal<T>, rb_tree_tag, tree_order_statistics_node_update>;

#define MOD 1000000007
#define rep(i, a, b) for(int i = a; i < (b); ++i)
#define all(x) begin(x), end(x)
#define sz(x) (int)(x).size()

using ll = long long;
using ld = long double;
using uint = unsigned int;
using ull = unsigned long long;
using i128 = __int128_t;
using u128 = __uint128_t;

const ld ROT_HALF = 3.14159265358979323846L;
const ld ROT_FULL = ROT_HALF * 2.L;
const ld ROT_QUARTER = ROT_HALF * 0.5L;

ostream& operator<<(ostream& os, i128 x) {
    if (x < 0) {
        x = -x;
        os << '-';
    }
    static char s[40];
    int i = 0;
    while (x) {
        s[i++] = '0' + x % 10;
        x /= 10;
    }
    if (i == 0) s[i++] = '0';
    while (i) os << s[--i];
    return os;
}

istream& operator>>(istream& is, i128 &x) {
    static string s; is >> s;
    x = 0;
    bool neg = s[0] == '-';
    for (int i = 0; i < s.size(); ++i) {
        x = x * 10 + (s[i] - '0');
    }
    if (neg) x = -x;
    return is;
}


ostream& operator<<(ostream& os, u128 x) {
    static char s[40];
    int i = 0;
    while (x) {
        s[i++] = '0' + x % 10;
        x /= 10;
    }
    if (i == 0) s[i++] = '0';
    while (i) os << s[--i];
    return os;
}

istream& operator>>(istream& is, u128 &x) {
    static string s; is >> s;
    x = 0;
    bool neg = s[0] == '-';
    for (int i = 0; i < s.size(); ++i) {
        x = x * 10 + (s[i] - '0');
    }
    if (neg) x = -x;
    return is;
}

template <typename T,typename U>                                                   
pair<T,U> operator+(const pair<T,U> & l,const pair<T,U> & r) {   
    return {l.first+r.first,l.second+r.second};                                    
}
template <typename T,typename U>         
pair<T,U> operator-(const pair<T,U> & l,const pair<T,U> & r) {   
    return {l.first-r.first,l.second-r.second};                                    
}

template <typename T, typename U>
istream& operator>>(istream& is, pair<T, U>& p) {
    return is >> p.first >> p.second;
}

template <typename T, typename U>
ostream& operator<<(ostream& os, const pair<T, U>& p) {
    return os << '(' << p.first << ", " << p.second << ')';
}

template <typename... Args>
ostream& operator<<(ostream& os, const tuple<Args...>& t) {
    os << "(";
    apply([&os](const auto&... args) {
        size_t n = 0;
        ((os << (n++ ? ", " : "") << args), ...);
    }, t);
    return os << ")";
}

template <typename... Args>
istream& operator>>(istream& is, tuple<Args...>& t) {
    apply([&is](auto&... args) {
        ((is >> args), ...);
    }, t);
    return is;
}

template<typename T_container, typename T = typename enable_if<!is_same<T_container, string>::value, typename T_container::value_type>::type> ostream& operator<<(ostream &os, const T_container &v) {
    os << '{';
    string sep;
    for (const T &x : v) os << sep << x, sep = ", ";
    return os << '}';
}
template<typename T_container, typename T = typename enable_if<!is_same<T_container, string>::value, typename T_container::value_type>::type> istream& operator>>(istream &is, T_container &v) {
    for (T &x : v) is >> x;
    return is;
}

template<typename T>
using min_priority_queue = priority_queue<T, vector<T>, greater<T>>;

const ll INF = LLONG_MAX >> 2;

// all primes necessary for the prime factorization of a number <= 100,000
const int primes[] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41, 43, 47, 
    53, 59, 61, 67, 71, 73, 79, 83, 89, 97, 101, 103, 107, 109, 113, 127, 131, 
    137, 139, 149, 151, 157, 163, 167, 173, 179, 181, 191, 193, 197, 199, 211, 223, 
    227, 229, 233, 239, 241, 251, 257, 263, 269, 271, 277, 281, 283, 293, 307, 311, 313};

bool prime(ll a) { if (a==1) return 0; ll cap = sqrt(a); for (int i=2;i<=cap;++i) if (a%i==0) return 0; return 1; }

struct hash_pair {
    template <class T1, class T2>
    size_t operator()(const pair<T1, T2>& p) const { return hash<T1>{}(p.first) ^ hash<T2>{}(p.second); }
};

#define EPS 1e-9
#define each(i, x) for (auto &i : x)
#define mp(a,b) make_pair(a,b)
#define pause() this_thread::sleep_for(10ms)
#define getx(a) a.first
#define gety(a) a.second

struct Assignment {
    enum Condition {
        TT, LT, GT // tautology, less than, greater than
    };
    const Condition cond;
    const ll condVal;
    const ll numArg;
    const bool accNeg; // true if -acc, false if +acc

    Assignment(Condition cond, ll condVal, ll numArg, bool accNeg) : cond(cond), condVal(condVal), numArg(numArg), accNeg(accNeg) {

    }

    inline ll eval(ll acc) const {
        return ((cond == LT && acc >= condVal) || (cond == GT && acc <= condVal)) ? acc : (accNeg ? -acc : acc) + numArg;
    }

    inline ll getAlt(ll acc) const {
        return accNeg ? numArg - acc : acc - numArg;
    }

    inline array<optional<ll>,2> reval(ll acc) const {
        // two options for acc prior to eval: stays same (acc) or inverse of assignment (alt)
        ll alt = getAlt(acc);
        bool sameValid = (cond == LT && acc >= condVal) || (cond == GT && acc <= condVal); // same valid if does not satisfy condition
        bool altValid = cond == TT || (cond == LT && alt < condVal) || (cond == GT && alt > condVal); // alt valid if satisfies condition
        return {
            sameValid ? make_optional(acc) : nullopt,
            altValid ? make_optional(alt) : nullopt
        };
    }

    inline array<optional<array<ll,2>>,2> revalItv(array<ll,2> accItv) const {
        // generalize reval
        // resulting interval is { x in alt itv | x satisfies condition } U { x in acc itv | x does not satisfy condition }
        // this interval is usually contiguous by input property

        array<ll,2> altItv = {getAlt(accItv[0]), getAlt(accItv[1])};
        if (altItv[0] > altItv[1]) swap(altItv[0], altItv[1]);
        switch (cond) {
            case TT:
                return {altItv, nullopt};
            case LT:
                altItv[1] = min(altItv[1], condVal-1); // alt < condVal
                accItv[0] = max(accItv[0], condVal); // acc >= condVal
                break;
            case GT:
                altItv[0] = max(altItv[0], condVal+1); // alt > condVal
                accItv[1] = min(accItv[1], condVal); // acc <= condVal
                break;
        }
        bool accEmpty = accItv[0] > accItv[1];
        bool altEmpty = altItv[0] > altItv[1];

        // not contiguous: acc[0] > alt[1]+1 || alt[0] > acc[1]+1
        if (accEmpty || altEmpty || accItv[0] > altItv[1]+1 || altItv[0] > accItv[1]+1) return {
            accEmpty ? nullopt : make_optional(accItv),
            altEmpty ? nullopt : make_optional(altItv)
        };

        // contiguous
        return {array<ll,2>{min(accItv[0], altItv[0]), max(accItv[1], altItv[1])}, nullopt};
    }

    inline string dump() const {
        return string("acc = ") + (accNeg ? "-acc" : "acc") + (numArg < 0 ? " - " : " + ") + to_string(abs(numArg)) + (cond == TT ? "" : string(" if acc ") + (cond == GT ? "> " : "< ") + to_string(condVal));
    };
};

void solveA(const vector<Assignment> &asns) {
    ll acc = 2026;
    for (auto &asn : asns) {
        acc = asn.eval(acc);
    }
    cout << acc << "\n";
}

void solveB(const vector<Assignment> &asns) {
    // 163 assignments, 89 conditionals
    // basic inversion from end value has branching factor of 2 per conditional
    // forward interval eval should also have high branching factor
    // must be some property of the input
    // property: each inverted assignment seems to often produce a contiguous range of valid values

    vector<array<ll,2>> curr = {{2026, 2026}};
    for (int i = asns.size()-1; i >= 0; --i) {
        vector<array<ll,2>> next;
        const Assignment &asn = asns[i];
        for (const array<ll,2> &itv : curr) {
            auto itvs = asn.revalItv(itv);
            for (const optional<array<ll,2>> &rItv : itvs) {
                if (rItv) next.push_back(*rItv);
            }
        }
        curr.clear();
        if (next.empty()) break;

        // merge intervals
        sort(all(next));
        curr.push_back(next[0]);
        for (int i = 1; i < next.size(); ++i) {
            const array<ll,2> &itv = next[i];
            if (itv[0] <= curr.back()[1]+1) curr.back()[1] = max(curr.back()[1], itv[1]);
            else curr.push_back(itv);
        }
    }

    ll res = 0;
    for (const auto &itv : curr) {
        res += itv[1] + 1 - itv[0];
    }
    cout << res << "\n";
}

int main() {
    cin.tie(0)->sync_with_stdio(0);
    cout << fixed << setprecision(9);

    vector<Assignment> assignments;
    string s;
    while (getline(cin, s)) {
        vector<string> segs;
        int j = 0;
        for (int i = 0; i < s.size(); ++i) {
            if (s[i] != ' ') continue;
            
            segs.push_back(s.substr(j, i-j));
            j = i+1;
        }
        segs.push_back(s.substr(j));

        assert(segs[0] == "acc");
        assert(segs[1] == "=");
        assert(segs[3] == "-" || segs[3] == "+");
        bool minus = segs[3] == "-";
        bool accFirst = segs[2] == "acc";
        assert(accFirst || segs[4] == "acc");
        ll numVal = stoll(segs[accFirst ? 4 : 2]);
        if (accFirst && minus) numVal = -numVal;
        bool accNeg = !accFirst && minus;
        ll condVal = 0;
        Assignment::Condition cond = Assignment::Condition::TT;
        if (segs.size() > 5) {
            assert(segs.size() == 9);
            assert(segs[5] == "if");
            assert(segs[6] == "acc");
            if (segs[7] == ">") {
                cond = Assignment::Condition::GT;
            } else {
                assert(segs[7] == "<");
                cond = Assignment::Condition::LT;
            }
            condVal = stoll(segs[8]);
        }

        assignments.emplace_back(cond, condVal, numVal, accNeg);
    }

    solveA(assignments);
    solveB(assignments);
}