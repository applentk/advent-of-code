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
    
    map<string, vector<string>> g;
    map<string, bool> vst;
    int mxSize = 0;
    for (int i = 0; i < n; i++) {
        vector<string> t = split(in[i], " ");
        vst[t[0]] = false;
        for (int j = 1; j < int(t.size()); j++) {
            g[t[0]].add(t[j]);
            // g[t[j]].add(t[0]);
            vst[t[j]] = false;
        }
        mxSize = max(mxSize, int(g[t[0]].size()));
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