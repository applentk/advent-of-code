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

bool operator==(pair<int, int> &a, pair<int, int> &b) {
    return a.first == b.first && a.second == b.second;
}

void solve(string input) {
    vector<string> in = getInput(input);
    int n = in.size();    
    int m = in[0].size();

    vector<vector<int>> ar(n, vector<int>(m));
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            ar[i][j] = in[i][j]-'0';

    int dx[4] {0, 1, -1, 0};
    int dy[4] {1, 0, 0, -1};

    const int inf = 1e9;
    vector<vector<int>> dp(n, vector<int>(m, inf));
    vector<vector<bool>> vst(n, vector<bool>(m, false));

    vector<vector<pair<int, int>>> prevDir(n, vector<pair<int, int>>(m)); 
    prevDir[0][0] = {0, 0};
    vector<vector<int>> prevCnt(n, vector<int>(m, 0)); 

    dp[0][0] = ar[0][0];
    priority_queue<array<int, 4>, vector<array<int, 4>>, greater<array<int, 4>>> pq;
    pq.push({ar[0][0], 0, 0, 0});

    while (!pq.empty()) {
        auto [w, x, y, p] = pq.top();
        pq.pop();

        for (int d = 0; d < 4; d++) {
            int nx = x + dx[d];
            int ny = y + dy[d];

            if (nx < 0 || nx > n-1 || ny < 0 || ny > m-1) continue;

            // check if it goes to the same dir that's come from
            if (prevDir[x][y] == pair<int, int>{-dx[d], -dy[d]}) continue;
            
            if (prevDir[x][y] == pair<int, int>(dx[d], dy[d]) || (x == 0 && y == 0))
                p++;
            else
                p = 1;

            if (p > 2) continue;

            if (w + ar[nx][ny] < dp[nx][ny]) {
                cout << nx << " " << ny << '\n';
                
                dp[nx][ny] = w + ar[nx][ny];
                prevDir[nx][ny] = {dx[d], dy[d]};
                pq.push({dp[nx][ny], nx, ny, p});
            }
        }
    }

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
    // solve("Input.in");
}
