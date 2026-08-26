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
    
    vector<string> ar = split(in[0], ",");
    map<string, int> mp;
    for (string s: ar) {
        int cur = 0;
        for (char c: s) {
            if (c == '=' || c == '-') break;
            cur = (cur + c) * 17 % 256;
        }

        mp[s] = cur;
    }

    vector<vector<pair<string, int>>> box(256);
    for (int i = 0; i < (int)ar.size(); i++) {
        if (ar[i].find('=') != string::npos) {
            vector<string> t = split(ar[i], "=");
            int num = stoi(t[1]);
            int index = mp[ar[i]];
            auto val = find_if(all(box[index]), [&](pair<string, int> p){ return p.first == t[0]; });

            if (val != box[index].end())
                box[index][val-box[index].begin()].second = num;
            else    
                box[index].add({t[0], num});
        }
        else {
            vector<string> t = split(ar[i], "-");
            int index = mp[ar[i]];
            auto val = find_if(all(box[index]), [&](pair<string, int> p){ return p.first == t[0]; });

            if (val != box[index].end()) {
                box[index].erase(val);
            }
        }
    }

    int sum = 0;
    for (int i = 0; i < (int)box.size(); i++) {
        if (box[i].empty()) continue;
        for (int j = 0; j < (int)box[i].size(); j++) {
            sum += (i+1) * (j+1) * box[i][j].second;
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