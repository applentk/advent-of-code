#include <bits/stdc++.h>
using namespace std;

#define all(ar) ar.begin(), ar.end()
#define sumAr(ar) accumulate(all(ar), 0LL)
#define minAr(ar) *min_element(all(ar))
#define maxAr(ar) *max_element(all(ar))
#define sz(ar) (int)(ar.size())
#define add push_back

typedef long long ll;

vector<ll> splitToLong(string s, char split) {
    vector<ll> ar;
    string tmp = "";
    for (int i = 0; i < (int)(s.size()); i++) {
        if (s[i] == split) {
            if (!tmp.empty()) {
                ar.add(stoll(tmp));
                tmp = "";
            }
            continue;
        }

        tmp += s[i];
    }

    ar.add(stoll(tmp));
    return ar;
}
vector<string> split(string s, char split) {
    vector<string> ar;
    string tmp = "";
    for (int i = 0; i < (int)(s.size()); i++) {
        if (s[i] == split) {
            if (!tmp.empty()) {
                ar.add(tmp);
                tmp = "";
            }
            continue;
        }

        tmp += s[i];
    }

    if (!tmp.empty()) ar.add(tmp);
    return ar;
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

int getRank(string s) {
    map<char, int> mp;
    for (char c: s)
        mp[c]++;
    
    int big = 0;
    vector<int> cnt;
    for (auto p: mp) {
        if (p.first == 'J') {
            big += p.second;
        }
        else {
            cnt.add(p.second);
        }
    }

    sort(all(cnt), greater<int>());

    if (!cnt.empty())
        big += cnt[0];

    if (big == 5) {
        return 6;
    }        
    else if (big == 4) {
        return 5;
    }
    else if (big == 3 && cnt[1] == 2) {
        return 4;
    }
    else if (big == 3 && cnt[1] == 1) {
        return 3;
    }
    else if (big == 2 && cnt[1] == 2) {
        return 2;
    }
    else if (big == 2 && cnt[1] == 1) {
        return 1;
    }
    else {
        return 0;
    }
}

void solve(string input) {
    vector<string> ar = getInput(input);
    int n = ar.size();
    
    map<string, int> cardVal;
    for (int i = 0; i < n; i++) {
        vector<string> tk = split(ar[i], ' ');
        cardVal[tk[0]] = stoi(tk[1]);
    }

    vector<char> rankC = {'A', 'K', 'Q', 'T', '9', '8', '7', '6', '5', '4', '3', '2', 'J'};
    map<char, int> rankMap;
    for (int i = 0; i < (int)rankC.size(); i++) {
        rankMap[rankC[i]] = i;
    }

    vector<vector<string>> rank(7);
    for (auto [x, y]: cardVal) {
        rank[getRank(x)].add(x);
    }

    ll sum = 0;

    int rankCur = 1;
    for (int i = 0; i < 7; i++) {
        if (rank[i].empty()) continue;

        sort(all(rank[i]), [&](string s1, string s2) {
            for (int j = 0; j < s1.size(); j++) {
                if (rankMap[s1[j]] == rankMap[s2[j]]) 
                    continue;

                return rankMap[s1[j]] > rankMap[s2[j]];
            }
            return false;
        });


        for (string card: rank[i]) {
            sum += cardVal[card] * rankCur++;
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