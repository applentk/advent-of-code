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

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    fstream file;
    // file.open("Input.in");
    file.open("Sample.in");

    #define n s.size()

    vector<string> num = {"one", "two", "three", "four", "five", "six", "seven", "eight", "nine", "ten"};

    auto check = [&](string s, int ind) -> int {
        for (int i = 0; i < (int)num.size(); i++)
            if (s.substr(ind, min(num[i].size(), n-ind)) == num[i])
                return (i+1) + '0';
        
        return '0';
    };

    int ans = 0;
    string s;
    while (getline(file, s)) {
        int i = 0, j = n-1;
        while (!isdigit(s[i]) && check(s, i) == '0') i++;
        while (!isdigit(s[j]) && check(s, j) == '0') j--;

        string all = "";
        all += isdigit(s[i]) ? s[i] : check(s, i);
        all += isdigit(s[j]) ? s[j] : check(s, j);

        ans += stoi(all);
    }

    cout << ans;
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