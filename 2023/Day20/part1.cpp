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
    
    vector<string> cur;
    map<string, vector<string>> com;
    map<string, int> state;
    for (int i = 0; i < n; i++) {
        vector<string> t = split(in[i], " -> ");
        if (t[0] == "broadcaster") {
            cur = split(t[1], ", ");
        }
        else {
            vector<string> af = split(t[1], ", ");
            string sCur = t[0].substr(1, t[0].size()-1);
            com[sCur] = af;

            state[sCur] = 0;
            for (string s: af) {
                state[s] = 0;
            }
            
        }
    }

    auto allLow = [&] {
        for (string s: cur) {
            if (state[s]) 
                return false;
        }

        return true;
    };

    auto flip = [&](string &curState, int pulse) {
        if (pulse == 0) {
            if (curState == "off") {
                curState = "on";
                return 1;
            }
            else {
                curState = "off";
                return 0;
            }
        }

        return -1;
    };

    // auto conj = [&](string )

    queue<string> qu;
    for (string s: cur) {
        qu.push(s);
    }

    while (!qu.empty()) {
        string cur = qu.front();
        if (cur[0] == '%') {
            
        }
    }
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