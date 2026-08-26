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
    
    int last = -1, start = -1, end = -1;
    vector<ll> val;
    map<int, int> mp;
    for (int round = 1; round <= 200; round++) {
        for (int j = 0; j < m; j++) {
            int curDot = -1;
            for (int i = 0; i < n; i++) {
                if (in[i][j] == 'O' && curDot != -1) {
                    swap(in[i][j], in[curDot][j]);
                    curDot++;
                }

                if (in[i][j] == '#') {
                    curDot = -1;
                    continue;
                }

                if (in[i][j] == '.' && curDot == -1) {
                    curDot = i;
                }
            }
        }

        for (int i = 0; i < n; i++) {
            int curDot = -1;
            for (int j = 0; j < m; j++) {
                if (in[i][j] == 'O' && curDot != -1) {
                    swap(in[i][j], in[i][curDot]);
                    curDot++;
                }

                if (in[i][j] == '#') {
                    curDot = -1;
                    continue;
                }

                if (in[i][j] == '.' && curDot == -1) {
                    curDot = j;
                }
            }
        }

        for (int j = 0; j < m; j++) {
            int curDot = -1;
            for (int i = n-1; i >= 0; i--) {
                if (in[i][j] == 'O' && curDot != -1) {
                    swap(in[i][j], in[curDot][j]);
                    curDot--;
                }

                if (in[i][j] == '#') {
                    curDot = -1;
                    continue;
                }

                if (in[i][j] == '.' && curDot == -1) {
                    curDot = i;
                }
            }
        }

        for (int i = 0; i < n; i++) {
            int curDot = -1;
            for (int j = m-1; j >= 0; j--) {
                if (in[i][j] == 'O' && curDot != -1) {
                    swap(in[i][j], in[i][curDot]);
                    curDot--;
                }

                if (in[i][j] == '#') {
                    curDot = -1;
                    continue;
                }

                if (in[i][j] == '.' && curDot == -1) {
                    curDot = j;
                }
            }
        }

        ll sum = 0;
        for (int i = 0; i < n; i++) {
            int cnt = 0;
            for (int j = 0; j < m; j++) {
                if (in[i][j] == 'O') cnt++;
            }
            sum += (cnt * (n-i));
        }

        val.add(sum);
        if (mp.count(sum)) {
            start = round;
            break;
        }
        mp[sum]++;
    }

    int first = 
    cout << val[start] << '\n';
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