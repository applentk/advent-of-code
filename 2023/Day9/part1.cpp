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

ll calc(vector<ll> ar) {
    vector<vector<ll>> val(ar.size()-1, vector<ll>());

    for (int i = 0; i < ar.size()-1; i++) {
        val[0].add(ar[i+1] - ar[i]);
    }

    auto same = [&](int cur) {
        for (int i = 1; i < val[cur].size(); i++) {
            if (val[cur][i] != val[cur][i-1])
                return -1LL;
        }

        return val[cur].empty() ? -1 : val[cur][0];
    };

    int layer = -1;
    for (int i = 1; i < val.size(); i++) {
        if (same(i-1) != -1) {
            layer = i-1;
            break;
        }
        for (int j = 0; j < val[i-1].size()-1; j++) {
            val[i].add(val[i-1][j+1] - val[i-1][j]);
        }
    }

    ll total = val[layer][val[layer].size()-1];
    for (int i = layer; i > 0; i--) {
        total = total + val[i-1][val[i-1].size()-1];
    }

    return total + ar[ar.size()-1];
}

void solve(string input) {
    vector<string> in = getInput(input);
    int n = in.size();    
    
    vector<vector<ll>> ar(n, vector<ll>());
    for (int i = 0; i < n; i++) {
        vector<string> t = split(in[i], " ");
        for (int j = 0; j < t.size(); j++) {
            ar[i].add(stoll(t[j]));
        }
    }
    ll sum = 0;
    for (int i = 0; i < ar.size(); i++) {
        sum += calc(ar[i]);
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