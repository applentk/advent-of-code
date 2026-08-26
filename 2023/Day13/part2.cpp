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
        // if (s.empty()) continue;
        ar.add(s);
    }

    return ar;
}

void solve(string input) {
    vector<string> in = getInput(input);
    int n = in.size();
    int m = in[0].size();
    
    vector<vector<string>> ar(n);

    int cur = 0;
    string line = "";
    for (int i = 0; i < n; i++) {
        if (in[i].empty()) {
            cur++;
            continue;
        }
        ar[cur].add(in[i]);
    }

    n = ar.size();

    auto validPalin = [&](vector<string> s, int start, int end) {
        int pn = end-start+1;
        for (int i = 0; i < pn/2; i++) {
            if (s[start+i] != s[start+pn-i-1]) 
                return false;
        }
        return true;
    };

    auto isDiffOne = [&](string s1, string s2) {
        int diff = 0;
        for (int i = 0 ; i < s1.size(); i++) {
            if (s1[i] != s2[i]) diff++;
        }

        return diff == 1;
    };

    auto findPalin = [&](vector<string> s) {
        for (int i = 0; i < s.size(); i++) {
            for (int j = i+1; j < s.size(); j++) {
                if (isDiffOne(s[i], s[j])) {
                    if (validPalin(s, i, j) && (i == 0 || j == s.size()-1))
                        return ((j-i)/2)+i+1;
                }
            }
        }

        return 0;
    };

    auto flip = [&](vector<string> a) {
        vector<string> flipped;
        for (int j = 0; j < a[0].size(); j++) {
            string tmp = "";
            for (int i = 0; i < a.size(); i++) {
                tmp += a[i][j];
            }
            flipped.add(tmp);
        }

        return flipped;
    };
    
    auto findVal = [&](vector<string> ar) {
        vector<string> flipped = flip(ar);
        int mxH = findPalin(flipped);
        int mxV = findPalin(ar) * 100;

        cout << mxH << " " << mxV << '\n';

        return max(mxH, mxV);
    };

    ll sum = 0;
    for (int i = 0; i < n; i++) {
        if (ar[i].empty()) break;
        sum += findVal(ar[i]);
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