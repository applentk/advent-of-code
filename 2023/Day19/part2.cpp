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
        // if (s.empty()) continue;
        ar.add(s);
    }

    return ar;
}

void solve(string input) {
    vector<string> in = getInput(input);
    int n = in.size();    
    
    map<string, vector<pair<string, string>>> mp;
    vector<map<char, int>> con;
    bool confill = false;
    int allCon = 0;
    for (int i = 0; i < n; i++) {
        if (in[i].empty()) {
            confill = true;
            continue;
        }

        if (!confill) {
            vector<string> t = split(in[i], " ");
            vector<string> conNto = split(t[1], ",");
            for (string s: conNto) {
                vector<string> fromTo = split(s, ":");
                pair<string, string> p;
                if (fromTo.size() == 2) 
                    p = {fromTo[0], fromTo[1]};
                else 
                    p = {"1", fromTo[0]};

                mp[t[0]].add(p);
            }
        }
        else {
            // vector<string> t = split(in[i], ",");
            // map<char, int> p;
            // for (string s: t) {
            //     vector<string> cond = split(s, "=");
            //     p[cond[0][0]] = stoi(cond[1]);
            // }
            // con.add(p);
            allCon++;
        }
    }

    auto getNum = [&](string s) {
        int i = 0, j = s.size()-1;
        while (!isdigit(s[i])) i++;
        while (!isdigit(s[j])) j--;

        return stoi(s.substr(i, j-i+1));
    };

    auto traverse = [&](map<char, int> p) -> ll {
        string cur = "in";

        ll sum = 1;
        while (cur != "A" && cur != "R") {
            for (int i = 0; i < mp[cur].size(); i++) {
                string cond = mp[cur][i].first;
                string to = mp[cur][i].second;

                if (cond == "1") {
                    cur = to;
                    break;
                }

                int num = getNum(cond);
                if (cond[1] == '<') {
                    if (p[cond[0]] < num) {
                        cur = to;
                        break;
                    }
                }
                else {
                    if (p[cond[0]] > num) {
                        cur = to;
                        break;
                    }
                }
            }
        }

        if (cur == "A") {
            return 1;
        }

        return 0;
    };

    ll sum = 0;
    for (int x = 1; x <= 4000; x++) {
        for (int m = 1; m <= 4000; m++) {
            for (int a = 1; a <= 4000; a++) {
                for (int s = 1; s <= 4000; s++) {
                    map<char, int> p{{'x', x}, {'m', m}, {'a', a}, {'s', s}};
                    sum += traverse(p);
                }
            }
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