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

vector<string> getInput(int n) {
    vector<string> in;
    string s;
    for (int i = 0; i < n; i++) {
        getline(cin, s);
        in.add(s);
    }

    return in;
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
    vector<string> in = getInput(6);
    int n = in.size();    
    
    vector<string> spring;
    vector<vector<int>> val(n);
    for (int i = 0; i < n; i++) {
        vector<string> tok = split(in[i], " ");
        spring.add(tok[0]);
        vector<string> valS = split(tok[1], ",");
        for (string s: valS) {
            val[i].add(stoi(s));
        }
    }

    auto isValid = [&](string s, vector<int> v) {
        int i = 0, j = 0, cur = 0;
        while (i < s.size() && j < s.size()) {
            if (cur >= v.size()) break;

            while (s[i] != '#') i++;
            if (j < i) j = i;
            
            if (s[j] == '#') j++;
            else {
                if (j-i == v[cur]) {
                    cur++;
                }
                else
                    return false;

                i = j;
                j++;
            }
        }

        if (cur < v.size() && j-i == v[cur])
            cur++;

        return cur == v.size();
    };

    int sum = 0;
    for (int i = 0; i < n; i++) {
        int allHash = sumAr(val[i]);
        string tmp(allHash, '#');
        tmp += string(spring[i].size()-allHash, '.');

        int cnt = 0;
        string cur = spring[i];
        vector<int> curVal = val[i];

        int m = cur.size();

        do {
            bool same = true;
            for (int j = 0; j < m; j++) {
                if (cur[j] == '?') continue;
                if (cur[j] != tmp[j]) {
                    same = false;
                    break;
                }
            }

            if (!same) continue;
            if (isValid(tmp, curVal)) {
                cnt++;
            }
        } 
        while (next_permutation(all(tmp)));

        sum += cnt;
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