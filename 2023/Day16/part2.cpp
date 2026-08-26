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

pair<int, int> nextDir(char c) {
    if (c == 'u') return {-1, 0};
    if (c == 'd') return {1, 0};
    if (c == 'l') return {0, -1};
    if (c == 'r') return {0, 1};

    return {0, 0};
}

pair<char, char> next(char dir, char c) {
    if (c == '|') {
        if (dir == 'u' || dir == 'd') return {dir, '-'};
        return {'u', 'd'}; 
    }
    if (c == '-') {
        if (dir == 'l' || dir == 'r') return {dir, '-'};
        return {'l', 'r'}; 
    }

    if (c == '/') {
        if (dir == 'l') return {'d', '-'};
        if (dir == 'u') return {'r', '-'};
        if (dir == 'd') return {'l', '-'};
        if (dir == 'r') return {'u', '-'};
    }

    if (c == '\\') {
        if (dir == 'l') return {'u', '-'};
        if (dir == 'r') return {'d', '-'};
        if (dir == 'u') return {'l', '-'};
        if (dir == 'd') return {'r', '-'};
    }

    return {dir, '-'};
}

void solve(string input) {
    vector<string> in = getInput(input);
    int n = in.size();    
    int m = in[0].size();

    int best = -1;

    auto dfs = [&](pair<int, int> stt, char startDir) {
        vector<string> ans(in);
        pair<pair<int, int>, char> start{stt, startDir};
        stack<pair<pair<int, int>, char>> st;
        set<pair<pair<int, int>, char>> vst;

        st.push(start);

        while (!st.empty()) {
            auto [pos, dir] = st.top();
            int x = pos.first;
            int y = pos.second;
            st.pop();

            vst.insert({pos, dir});
            ans[x][y] = '#';

            auto [nC1, nC2] = next(dir, in[x][y]);
            
            auto [nX1, nY1] = nextDir(nC1);
            auto [nX2, nY2] = nextDir(nC2);

            if (!vst.count({{x+nX1, y+nY1}, nC1})) {
                if (x+nX1 >= 0 && x+nX1 < n && y+nY1 >= 0 && y+nY1 < m) {
                    st.push({{x+nX1, y+nY1}, nC1});
                }
            }
                
            if (nC2 != '-' && !vst.count({{x+nX2, y+nY2}, nC2})) {
                if (x+nX2 >= 0 && x+nX2 < n && y+nY2 >= 0 && y+nY2 < m) {
                    st.push({{x+nX2, y+nY2}, nC2});
                }
            }
        }


        int cnt = 0;
        for (int i = 0; i < n; i++) 
            for (int j = 0; j < m; j++) 
                if (ans[i][j] == '#') cnt++;

        best = max(best, cnt);
    };

    for (int i = 0; i < n; i++) {
        dfs({i, 0}, 'r');
        dfs({n-i-1, 0}, 'l');
    }

    for (int i = 0; i < m; i++) {
        dfs({0, i}, 'd');
        dfs({0, m-i-1}, 'u');
    }

    cout << best;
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