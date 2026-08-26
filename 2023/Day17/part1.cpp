#include <bits/stdc++.h>
using namespace std;

#define all(ar) ar.begin(), ar.end()
#define sumAr(ar) accumulate(all(ar), 0LL)
#define minAr(ar) *min_element(all(ar))
#define maxAr(ar) *max_element(all(ar))
#define add push_back

#define ff first
#define ss second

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

    file.close();

    return ar;
}

void solve(string input) {
    vector<string> in = getInput(input);
    int n = in.size();    
    int m = in[0].size();

    vector<vector<int>> ar(n, vector<int>(m));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            ar[i][j] = in[i][j]-'0';
        }
    }

    int best = 0;
    vector<vector<int>> dp(n, vector<int>(m, INT_MAX));
    vector<vector<int>> checkCur(n, vector<int>(m));
    dp[0][0] = 0;
    
    auto dijkstra = [&]() {
        priority_queue<vector<int>, vector<vector<int>>, greater<vector<int>>> qu;
        vector<vector<bool>> vst(n, vector<bool>(m, false));
        qu.push({ar[0][0], 0, 0, 1, 0});

        int dx[4]{1, 0, -1, 0};
        int dy[4]{0, -1, 0, 1};

        while(!qu.empty()) {
            auto f = qu.top();
            int val = f[0], x = f[1], y = f[2], cur = f[3], from = f[4];
            qu.pop();

            for (int i = 0; i < 4; i++) {
                int nx = x+dx[i], ny = y+dy[i];

                int nextCur = cur;
                if (nextCur == 0) nextCur++;
                else {
                    if ((from == 1 && nx != x) || (from == 2 && ny != y)) 
                        nextCur++;
                    else 
                        nextCur = 0;
                }

                if (nextCur == 4) continue;
                if (nx >= 0 && nx < n && ny >= 0 && ny < m) {
                    if (dp[x][y] + val < dp[nx][ny]) {
                        dp[nx][ny] = dp[x][y] + val;
                        qu.push({ar[nx][ny], nx, ny, nextCur, (nx != x ? 1 : 2)});
                    }
                }
            }
        }
    };

    dijkstra();
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            cout << dp[i][j] << " ";
        }
        cout << '\n';
    }

    cout << dp[n-1][m-1];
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