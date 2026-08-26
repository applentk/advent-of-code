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
    int m = in[0].size();

    vector<string> mod;
    for (int i = 0; i < n; i++) {
        bool yes = true;
        for (int j = 0; j < m; j++) {
            if (in[i][j] == '#') {
                yes = false;
                break;
            }
        }
        if (yes) {
            mod.add(string(m, '.'));
            mod.add(string(m, '.'));
        }
        else
            mod.add(in[i]);
    }

    n = mod.size();

    vector<int> pos;
    for (int j = 0; j < m; j++) {
        bool yes = true;
        for (int i = 0; i < n; i++) {
            if (mod[i][j] == '#') {
                yes = false;
                break;
            }
        }

        if (yes) pos.add(j);
    }

    int del = 0;
    for (int i = 0; i < pos.size(); i++) {
        for (int j = 0; j < n; j++) {
            mod[j].insert(mod[j].begin()+pos[i]+del, 1, '.');
        }
        del++;
    }

    m = mod[0].size();

    vector<pair<int, int>> star;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (mod[i][j] == '#') {
                star.add({i, j});
            }
        }
    }
    
    ll sum = 0;

    for (int i = 0; i < star.size(); i++) {
        for (int j = i+1; j < star.size(); j++) {
            sum += abs(star[i].second-star[j].second) + abs(star[i].first-star[j].first);
        }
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