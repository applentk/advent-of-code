#include <bits/stdc++.h>
using namespace std;

#define all(ar) ar.begin(), ar.end()
#define sumAr(ar) accumulate(all(ar), 0LL)
#define minAr(ar) *min_element(all(ar))
#define maxAr(ar) *max_element(all(ar))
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

    ar.add(tmp);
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

void solve(string input) {
    vector<string> ar = getInput(input);
    int n = ar.size();
    int m = ar[0].size();
    
    // {low, high}
    vector<pair<ll, ll>> seeds;
    vector<ll> seedToken = splitToLong(ar[0], ' ');
    for (int i = 1; i < (int)(seedToken.size()); i+=2) {
        ll low = seedToken[i];
        ll high = seedToken[i+1]; 
        seeds.add({low, low+high});
    }

    // 0 = low src 1 = high src, 2 = diff src-des
    vector<vector<vector<ll>>> allC(7, vector<vector<ll>>());

    int type = 0;
    for (int i = 2; i < n; i++) {
        if (!isdigit(ar[i][0])) {
            type++;
            continue;
        }

        vector<ll> val = splitToLong(ar[i], ' ');
        allC[type].add({val[0], val[1], val[2]});
    }

    for (vector<vector<ll>> type: allC) {
        vector<pair<ll, ll>> newRange;
        while (seeds.size()) {
            bool haveInIntervel = false;
            ll l = seeds.back().first;
            ll r = seeds.back().second;

            seeds.pop_back();
            for (vector<ll> range: type) {
                ll src = range[0];
                ll low = range[1];
                ll len = range[2];

                ll overLapL = max(l, low);
                ll overLapR = min(low + len, r);

                if (overLapL < overLapR) {
                    haveInIntervel = true;
                    newRange.add({overLapL-low+src, overLapR-low+src});
                    if (overLapL > l) {
                        seeds.add({l, overLapL});
                    }
                    if (overLapR < r) {
                        seeds.add({overLapR, r});
                    }
                    break;
                }
            }
            if (!haveInIntervel) newRange.add({l, r});
        }

        seeds = newRange;
    }

    sort(all(seeds));
    cout << seeds[0].first;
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