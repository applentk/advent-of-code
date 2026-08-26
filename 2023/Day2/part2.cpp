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
    fstream file;
    file.open(input);

    vector<string> ar;
    string s;
    while (getline(file, s)) {
        ar.add(s);
    }

    return ar;
}

void solve(string input) {
    vector<string> ar = getInput(input);
    int n = ar.size();
    int m = ar[0].size();

    ll ans = 0;

    for (string s: ar) {
        vector<string> t = split(s, ' ');
        ll mxR = -1, mxG = -1, mxB = -1;
        for (int i = 2; i < t.size()-1; i+=2) {
            if (t[i+1][0] == 'r')
                mxR = max(mxR, stoll(t[i]));
            if (t[i+1][0] == 'g')
                mxG = max(mxG, stoll(t[i]));
            if (t[i+1][0] == 'b')
                mxB = max(mxB, stoll(t[i]));
        }

        ans += mxR * mxG * mxB;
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