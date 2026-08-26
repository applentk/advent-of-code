#include <bits/stdc++.h>
using namespace std;

#define all(ar) ar.begin(), ar.end()
#define sumAr(ar) accumulate(all(ar), 0LL)
#define minAr(ar) *min_element(all(ar))
#define maxAr(ar) *max_element(all(ar))
#define add push_back

typedef long long ll;

vector<string> split(string s, char split) {
    vector<string> ar;
    string tmp = "";
    for (int i = 0; i < s.size(); i++) {
        if (s[i] == split) {
            if (!tmp.empty()) {
                ar.add(tmp);
                tmp = "";
            }
            continue;
        }

        tmp += s[i];
    }

    ar.add(tmp);
    return ar;
}

vector<string> getInput(string input) {
    ifstream file(input.c_str());

    vector<string> ar;
    string s;
    while (getline(file, s)) {
        if (s.empty()) continue;
        ar.add(s);
    }

    return ar;
}

void solve(string input) {
    vector<string> ar = getInput(input);
    int n = ar.size();
    int m = ar[0].size();

    vector<ll> seeds;
    vector<string> tok = split(ar[0], ' ');

    for (int j = 1; j < tok.size(); j++) {
        seeds.add(stoll(tok[j]));
    }

    // 0 = low src 1 = high src, 2 = diff src-des
    vector<vector<vector<ll>>> allC(7, vector<vector<ll>>());

    int type = 0;
    for (int i = 2; i < n; i++) {
        if (!isdigit(ar[i][0])) {
            type++;
            continue;
        }

        vector<string> val = split(ar[i], ' ');
        allC[type].add({stoll(val[0]), stoll(val[1]), stoll(val[2])});
    }

    ll ans = LONG_LONG_MAX;
    int cur = 0;
    for (ll val: seeds) {
        ll curVal = val;
        while (cur != 7) {
            bool found = false;
            for (int i = 0; i < allC[cur].size(); i++) {
                if (curVal >= allC[cur][i][1] && curVal <= (allC[cur][i][1] + allC[cur][i][2])) {
                    curVal = (curVal - allC[cur][i][1]) + (allC[cur][i][0]);
                    cur++;
                    found = true;
                    break;
                }
            }

            if (!found) cur++;
        }
        ans = min(ans, curVal);
        cur = 0;
    }

    cout << ans;

}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    cout << "---Example---\n";
    solve("Example.in");

    cout << '\n';

    cout << "----Input----\n";
    solve("Input.in");
}

/* remainder :D
    - don't hurry to submit if not sure what is going on
    - read the questions carefully
    - try some special cases (n is 1, odd, even)
    - overflow integer
    - have some idea? write it (even if it brute force just try it)
    - never back down never what?

    n ≤ 10      O(n!)
    n ≤ 20      O(2^n)
    n ≤ 500     O(n^3)
    n ≤ 5000    O(n^2)
    n ≤ 10^6    O(nlogn) or O(n)
    n is large  O(1) or O(logn)
    
   good luck !
*/ 