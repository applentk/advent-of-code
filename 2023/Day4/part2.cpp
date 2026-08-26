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

vector<int> cntCard;
vector<ll> ans;

void process(int ind, int val) {
    for (int i = ind+1; i < ind+1+val; i++) {
        ans[i]++;
        process(i, cntCard[i]);
    }
}

void solve(string input) {
    vector<string> ar = getInput(input);
    int n = ar.size();
    int m = ar[0].size();

    cntCard.resize(n);

    for (int i = 0; i < n; i++) {
        vector<string> line = split(ar[i], ' ');
        vector<string> win, have;

        bool winp = true;
        for (int j = 2; j < line.size(); j++) {
            if (line[j] == "|") {
                winp = false;
                continue;
            }

            if (winp) win.add(line[j]);
            else have.add(line[j]);
        }

        int cnt = 0;
        for (string s: have) {
            if (find(all(win), s) != win.end()) {
                cnt++;
            }
        }

        cntCard[i] = cnt;
    }

    ans.assign(n, 1);
    for (int i = 0; i < n; i++) {
        process(i, cntCard[i]);
    }

    ll cnt = 0;
    for (int i = 0; i < n; i++) {
        cnt += ans[i];
    }

    cout << cnt;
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