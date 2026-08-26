#include <bits/stdc++.h>
using namespace std;

#define all(ar) ar.begin(), ar.end()
#define sumAr(ar) accumulate(all(ar), 0LL)
#define minAr(ar) *min_element(all(ar))
#define maxAr(ar) *max_element(all(ar))
#define add push_back

typedef long long ll;

vector<string> split(string s, char split) {
    vector<string> ar;
    string tmp = "";
    for (int i = 0; i < s.size(); i++) {
        if (s[i] == split) {
            ar.add(tmp);
            tmp = "";
            continue;
        }

        tmp += s[i];
    }

    ar.add(tmp);
    return ar;
}

vector<string> getInput(string input) {
    fstream file;
    file.open(input);

    vector<string> ar;
    string s;
    while (getline(file, s)) {
        ar.add(s);
    }

    return ar;
}

void solve(string input) {
    vector<string> ar = getInput(input);
    int n = ar.size();
    int m = ar[0].size();

    auto check = [&] (int x, int y) {
        for (int i = -1; i <= 1; i++) {
            for (int j = -1; j <= 1; j++) {
                if (x+i < 0 || y+j < 0 || x+i >= ar.size() || y+j >= ar.size()) continue;

                if (ar[x+i][y+j] != '.' && !isdigit(ar[x+i][y+j]))
                    return true;
            }
        }

        return false;
    };

    ll sum = 0;
    for (int i = 0; i < n; i++) {
        string num = "";
        for (int j = 0; j < m; j++) {
            if (!isdigit(ar[i][j])) {
                num = "";
                continue;
            }

            num += ar[i][j];

            if (check(i, j)) {
                while (isdigit(ar[i][j])) {
                    j++;
                    num += ar[i][j];
                }

                int all = stoi(num);
                sum += all;
                num = "";
            }
        }
    }

    cout << sum;
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    cout << "Example: ";
    solve("Example.in");

    cout << '\n';

    cout << "Input: ";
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