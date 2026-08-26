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
    int m = in[0].size(); 
    
    pair<int, int> start;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (in[i][j] == 'S') {
                start = {i, j};
                break;
            }
        }
    }

    // wanna cry rn lul
    auto canGo = [&] (int y, int x, int nextY, int nextX, char curSym, char nextSym) {
        if (curSym == 'S') {
            if (nextX > x && (nextSym == '7' || nextSym == 'J' || nextSym == '-')) return true;
            if (nextX < x && (nextSym == 'F' || nextSym == 'L' || nextSym == '-')) return true;
            if (nextY > y && (nextSym == 'L' || nextSym == 'J' || nextSym == '|')) return true;
            if (nextY < y && (nextSym == '7' || nextSym == 'F' || nextSym == '|')) return true; 
        }

        if (curSym == '-') {
            if (nextX > x && (nextSym == '7' || nextSym == 'J' || nextSym == '-')) return true;
            if (nextX < x && (nextSym == 'F' || nextSym == 'L' || nextSym == '-')) return true;
        }

        if (curSym == '|') {
            if (nextY > y && (nextSym == 'L' || nextSym == 'J' || nextSym == '|')) return true;
            if (nextY < y && (nextSym == '7' || nextSym == 'F' || nextSym == '|')) return true; 
        }

        if (curSym == 'L') {
            if (nextX > x && (nextSym == '7' || nextSym == 'J' || nextSym == '-')) return true;
            if (nextY < y && (nextSym == '7' || nextSym == 'F' || nextSym == '|')) return true; 
        }

        if (curSym == 'J') {
            if (nextX < x && (nextSym == 'F' || nextSym == 'L' || nextSym == '-')) return true;
            if (nextY < y && (nextSym == '7' || nextSym == 'F' || nextSym == '|')) return true; 
        }

        if (curSym == '7') {
            if (nextY > y && (nextSym == 'L' || nextSym == 'J' || nextSym == '|')) return true;
            if (nextX < x && (nextSym == 'F' || nextSym == 'L' || nextSym == '-')) return true;
        }

        if (curSym == 'F') {
            if (nextY > y && (nextSym == 'L' || nextSym == 'J' || nextSym == '|')) return true;
            if (nextX > x && (nextSym == '7' || nextSym == 'J' || nextSym == '-')) return true;
        }

        return false;
    };

    vector<vector<int>> vst(n, vector<int>(m, 0));
    auto bfs = [&](pair<int, int> s) {
        queue<pair<int, int>> qu;
        qu.push(s);

        while (!qu.empty()) {
            int x = qu.front().first;
            int y = qu.front().second;

            qu.pop();

            vst[x][y] = 1;

            for (int i = -1; i <= 1; i++) {
                for (int j = -1; j <= 1; j++) {
                    if (x+i < 0 || x+i >= n || y+j < 0 || y+j >= m) continue;
                    if (abs(i) == abs(j) || in[x+i][y+j] == '.' || vst[x+i][y+j]) continue;

                    if (canGo(x, y, x+i, y+j, in[x][y], in[x+i][y+j]))
                        qu.push({x+i, y+j});
                }
            }
        }
    };

    auto cutOutside = [&](pair<int, int> start) {
        stack<pair<int, int>> st;
        st.push(start);

        while (!st.empty()) {
            int x = st.top().first;
            int y = st.top().second;

            st.pop();

            vst[x][y] = 1;
            in[x][y] = '*';

            for (int i = -1; i <= 1; i++) {
                for (int j = -1; j <= 1; j++) {
                    if (x+i < 0 || x+i >= n || y+j < 0 || y+j >= m ||
                        abs(i) == abs(j) || vst[x+i][y+j])
                        continue;

                    st.push({x+i, y+j});
                }
            }
        }
    };

    bfs(start);

    for (int i = 0; i < n; i++) {
        if (!vst[i][0])
            cutOutside({i, 0});

        if (!vst[i][m-1])
            cutOutside({i, m-1});
    }

    for (int i = 0; i < m; i++) {
        if (!vst[0][i])
            cutOutside({0, i});
        if (!vst[n-1][i])
            cutOutside({n-1, i});
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (!vst[i][j]) in[i][j] = '.';
        }
    }

    // Ray Casting Alglorithm (count pipe from current pos to the leftmost)
    // pipe odd = inside
    // pipe even = outside

    int cnt = 0;

    // Consider the two corner as 1 pipeline
    //  F----J consider 1
    //  L----7 consider 1
    
    // left-to-up and right-to-up (F7 work as well)
    string vertiPipe = "|LJ";
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (!vst[i][j]) {
                int pLeft = count_if(in[i].begin(), in[i].begin()+j, [&](char c) {
                    return vertiPipe.find(c) != string::npos;
                });

                if (pLeft % 2 == 1) {
                    cnt++;
                }
            }
        }
    }

    cout << cnt;
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    cout << "---Example---\n";
    solve("Example2.in");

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