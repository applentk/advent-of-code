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
    
    vector<pair<char, int>> com;
    int cw = 0, ch = 0, W = -1, H = -1, w = 0, h = 0;
    for (int i = 0; i < n; i++) {
        vector<string> t = split(in[i], " ");
        char c = t[0][0];
        int num = stoi(t[1]);
        com.add({c, num});
        if (c == 'R') cw += num;
        if (c == 'L') cw -= num;
        if (c == 'D') ch += num;
        if (c == 'U') ch -= num;

        W = max(cw, W);
        H = max(ch, H);
        w = min(cw, w);
        h = min(ch, h);
    }

    H = 1000, W = 1000;

    vector<vector<char>> map(H, vector<char>(W, '.'));
    int x = W/2, y = H/2;
    map[x][y] = '#';

    for (int i = 0; i < com.size(); i++) {
        if (com[i].first == 'U') {
            int mx = x + com[i].second;
            for (int mx = x-com[i].second; x >= mx; x--) {
                map[x][y] = '#';
            }
            x++;
        }
        if (com[i].first == 'D') {
            for (int mx = x+com[i].second; x <= mx; x++) {
                map[x][y] = '#';
            }
            x--;
        }
        if (com[i].first == 'L') {
            for (int mx = y-com[i].second; y >= mx; y--) {
                map[x][y] = '#';
            }
            y++;
        }
        if (com[i].first == 'R') {
            for (int mx = y+com[i].second; y <= mx; y++) {
                map[x][y] = '#';
            }
            y--;
        }
    }

    auto dfs = [&] (int sx, int sy) {
        stack<pair<int, int>> st;
        st.push({sx, sy});
        vector<vector<bool>> vst(H, vector<bool>(W, false));

        while (!st.empty()) {
            auto [x, y] = st.top();
            st.pop();

            vst[x][y] = true;
            map[x][y] = '/';

            for (int i = -1; i <= 1; i++) {
                for (int j = -1; j <= 1; j++) {
                    if (x+i < 0 || x+i >= H || y+j < 0 || y+j >= W ||
                        vst[x+i][y+j] || map[x+i][y+j] == '#') continue;

                    st.push({x+i, y+j});
                }
            }
        }
    };

    int cnt = 0;
    dfs(0, 0);

    for (int i = 0; i < H; i++) {
        for (int j = 0; j < W; j++) {
            if (map[i][j] != '/') cnt++;
        }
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