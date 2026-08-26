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

    queue<pair<ll, pair<int, int>>> qu;
    vector<vector<int>> vst(n, vector<int>(m, 0));
    qu.push({0, start});

    ll best = 0;

    while (!qu.empty()) {
        ll cnt = qu.front().first;
        int x = qu.front().second.first;
        int y = qu.front().second.second;

        best = max(cnt, best);

        qu.pop();

        vst[x][y] = cnt;
        cnt++;

        for (int i = -1; i <= 1; i++) {
            for (int j = -1; j <= 1; j++) {
                if (abs(i) == abs(j) || x+i < 0 || x+i >= n || y+j < 0 || y+j >= m || in[x+i][y+j] == '.' || vst[x+i][y+j]) continue;

                if (canGo(x, y, x+i, y+j, in[x][y], in[x+i][y+j]))
                    qu.push({cnt, {x+i, y+j}});
            }
        }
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