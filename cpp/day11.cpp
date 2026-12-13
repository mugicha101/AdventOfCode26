#include "./setup.h"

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
    START_A
    ll acc = 2026;
    for (auto &asn : asns) {
        acc = asn.eval(acc);
    }
    END_A

    cout << acc << "\n";
}

void solveB(const vector<Assignment> &asns) {
    START_B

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
    END_B
    
    cout << res << "\n";
}

int main() {
    cin.tie(0)->sync_with_stdio(0);
    cout << fixed << setprecision(9);

    START_SETUP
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
    END_SETUP

    solveA(assignments);
    solveB(assignments);
}