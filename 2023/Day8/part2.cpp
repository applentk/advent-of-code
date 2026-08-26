#include <bits/stdc++.h>
using namespace std;

#define all(ar) ar.begin(), ar.end()
#define sumAr(ar) accumulate(all(ar), 0LL)
#define minAr(ar) *min_element(all(ar))
#define maxAr(ar) *max_element(all(ar))
#define add push_back

typedef long long ll;

vector<ll> splitToLong(string s, char split) {
    vector<ll> ar;
    string tmp = "";
    for (int i = 0; i < (int)(s.size()); i++) {
        if (s[i] == split) {
            if (!tmp.empty()) {
                ar.add(stoll(tmp));
                tmp = "";
            }
            continue;
        }

        tmp += s[i];
    }

    ar.add(stoll(tmp));
    return ar;
}

vector<string> split(string s, char split) {
    vector<string> ar;
    string tmp = "";
    for (int i = 0; i < (int)(s.size()); i++) {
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
    fstream file;
    file.open(input);

    vector<string> ar;
    string s;
    while (getline(file, s)) {
        if (s.empty()) continue;
        ar.add(s);
    }

    return ar;
}

void solve(string input) {
    vector<string> in = getInput(input);
    int n = in.size();    
    
    string p = in[0];
    map<string, pair<string, string>> g;
    for (int i = 1; i < n; i++) {
        string a, b, c;
        vector<string> t = split(in[i], ' ');
        a = t[0];
        b = t[2].substr(1, 3);
        c = t[3].substr(0, 3);

        g[a].first = b;
        g[a].second = c;
    }

    vector<string> start;
    for (auto [x, y]: g) {
        if (x[2] == 'A')
            start.add(x);
    }

    vector<ll> val;
    int curP = 0;
    for (string node: start) {
        ll cnt = 0;
        string cur = node;
        while (cur[2] != 'Z') {
            if (p[curP] == 'L') {
                cur = g[cur].first;
            }
            else {
                cur = g[cur].second;
            }

            curP = (curP + 1) % p.size();
            cnt++;
        }
        val.add(cnt);
    }

    ll ans = val[0];
    for (int i = 1; i < val.size(); i++) {
        ans = lcm(ans, val[i]);
    }

    cout << ans;
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    cout << "---Example---\n";
    solve("Example2.in");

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