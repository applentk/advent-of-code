#include <bits/stdc++.h>
using namespace std;

#define all(ar) ar.begin(), ar.end()
#define sumAr(ar) accumulate(all(ar), 0LL)
#define minAr(ar) *min_element(all(ar))
#define maxAr(ar) *max_element(all(ar))
#define add push_back

typedef long long ll;

vector<string> split(string s, string split = "") {
    vector<string> token;

    int n = s.size();
    int ns = split.size();

    int last = 0;
    for (int i = 1; i < (int)(s.size()-split.size()+1); i++) {
        if (s.substr(i, ns) == split) {
            token.add(s.substr(last, i-last));
            i += ns;
            last = i;
        }
    }

    token.add(s.substr(last, n-last));

    return token;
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
    
    vector<string> sp;
    vector<vector<ll>> val(n);
    for (int i = 0; i < n; i++) {
        vector<string> tok = split(in[i], " ");
        string tmp = "";
        for (int j = 0; j < 5; j++) {
            tmp += tok[0];
            if (i != 4) tmp += "?";
        }
        sp.add(tmp);
        vector<string> valS = split(tok[1], ",");
        for (string s: valS)
            val[i].add(stoi(s) * 5);
    }
    
    ll sum = 0;
    for (int i = 0; i < n; i++) {
        int pos = sp[i].size();
        int group = val[i].size();
        int dp[pos+1][group+2][pos+2];
        memset(dp, 0, sizeof(dp));
        dp[0][0][0] = 1;
        for (int p = 0; p < pos; p++) {
            for (int g = 0; g <= group; g++) {
                for (int p2 = 0; p2 <= pos; p2++) {
                    int cur = dp[p][g][p2];
                    if (!cur) continue;
                    if (sp[i][p] == '.' || sp[i][p] == '?') {
                        if (p2 == 0 || p2 == val[i][g-1]) {
                            dp[p+1][g][0] += cur;
                        }
                    }

                    if (sp[i][p] == '#' || sp[i][p] == '?')
                        dp[p+1][g + !p2][p2+1] += cur;
                }
            }
        }
        sum += dp[pos][group][0];
    }

    cout << sum;
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    cout << "---Example---\n";
    solve("Example.in");

    cout << '\n';

    cout << "----Input----\n";
    // solve("Input.in");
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