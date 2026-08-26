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

    vector<int> emptyRow, emptyCol;
    for (int i = 0; i < n; i++) {
        bool yes = true;
        for (int j = 0; j < m; j++) {
            if (in[i][j] == '#')
                yes = false;
        }

        if (yes) emptyRow.add(i);
    }

    for (int j = 0; j < m; j++) {
        bool yes = true;
        for (int i = 0; i < n; i++) {
            if (in[i][j] == '#')
                yes = false;
        }
        if (yes) emptyCol.add(j);
    }

    vector<pair<int, int>> star;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (in[i][j] == '#') {
                star.add({i, j});
            }
        }
    }

    const int scale = 1000000;

    int delY = 0;
    for (int y: emptyCol) {
        for (int i = 0; i < star.size(); i++) {
            if (y+delY < star[i].second) {
                star[i].second += scale-1;
            }
        }
        delY += scale-1;
    }

    int delX = 0;
    for (int x: emptyRow) {
        for (int i = 0; i < star.size(); i++) {
            if (x+delX < star[i].first) {
                star[i].first += scale-1;
            }
        }
        delX += scale-1;
    }

    ll sum = 0;
    for (int i = 0; i < star.size(); i++) {
        for (int j = i+1; j < star.size(); j++) {
            sum += abs(star[i].second-star[j].second) + abs(star[i].first-star[j].first);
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