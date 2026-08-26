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

struct Info {
    char dir;
    pair<ll, ll> from;
    pair<ll, ll> to;
};

void solve(string input) {
    vector<string> in = getInput(input);
    int n = in.size(); 
    
    vector<Info> coord;
    vector<pair<int, int>> com;

    ll sum = 0;
    int cx = 0, cy = 0, W = -1, H = -1, w = 0, h = 0;
    for (int i = 0; i < n; i++) {
        vector<string> t = split(in[i], " ");
        char c;
        if (t[2][7] == '0') c = 'R';
        if (t[2][7] == '1') c = 'D';
        if (t[2][7] == '2') c = 'L';
        if (t[2][7] == '3') c = 'U';

        int num = stoi(t[2].substr(2, 5), 0, 16);

        Info info;

        info.from = {cx, cy};
        info.dir = c;

        if (c == 'R') cy += num;
        if (c == 'L') cy -= num;
        if (c == 'D') cx += num;
        if (c == 'U') cx -= num;

        info.to = {cx, cy};
        sum += num;

        coord.add(info);

        W = max(cy, W);
        H = max(cx, H);
        w = min(cy, w);
        h = min(cx, h);
    }

    #define x first
    #define y second

    struct LastCoord {
        pair<ll, ll> up;
        pair<ll, ll> down;
        pair<ll, ll> left;
        pair<ll, ll> right;

        LastCoord() {
            up = {-1, -1};
            down = {-1, -1};
            left = {-1, -1};
            right = {-1, -1};
        }

        void clear() {
            up = {-1, -1};
            down = {-1, -1};
            left = {-1, -1};
            right = {-1, -1};
        }
    };

    LastCoord lastCoord;
    
    auto haveParallel = [&]() -> bool {
        return (lastCoord.up.x != -1 && lastCoord.down.x != -1) || 
               (lastCoord.left.x != -1 && lastCoord.right.x != -1);
    };

    for (int i = 0; i < (int)coord.size(); i++) {
        if (coord[i].dir == 'U') lastCoord.up = coord[i].from;
        if (coord[i].dir == 'D') lastCoord.down = coord[i].from;
        if (coord[i].dir == 'L') lastCoord.left = coord[i].from;
        if (coord[i].dir == 'R') lastCoord.right = coord[i].from;

        pair<ll, ll> c1, c2;

        // 246910307172
        // 952408144115 

        if (haveParallel()) {
            if (lastCoord.up.x != -1 && lastCoord.down.x != -1) {
                if (coord[i].dir == 'U') {
                    if (lastCoord.right.x != -1) {
                        c1 = lastCoord.right;
                        c2 = {max(lastCoord.down.x, coord[i].to.x), lastCoord.up.y};
                    }
                    else {
                        c1 = lastCoord.up;
                        c2 = {max(lastCoord.down.x, coord[i].to.x), lastCoord.left.y};
                    }
                }
                else {
                    if (lastCoord.right.x != -1) {
                        c1 = {min(lastCoord.up.x, coord[i].to.x), lastCoord.right.y};
                        c2 = lastCoord.down;
                    }
                    else {
                        c1 = {min(lastCoord.up.x, coord[i].to.x), lastCoord.down.y};
                        c2 = lastCoord.left;
                    }
                }
            }
            else {
                if (coord[i].dir == 'L') {
                    if (lastCoord.down.x != -1) {
                        c1 = {lastCoord.left.x, max(lastCoord.right.y, coord[i].to.y)};
                        c2 = lastCoord.down;       
                    }
                    else {
                        c1 = {lastCoord.up.x, max(lastCoord.left.y, coord[i].to.y)};
                        c2 = lastCoord.left;
                    }
                }
                else {
                    if (lastCoord.down.x != -1) {
                        c1 = lastCoord.right;
                        c2 = {lastCoord.down.x, min(coord[i].to.y, lastCoord.left.y)};
                    }
                    else {
                        c1 = lastCoord.up;
                        c2 = {lastCoord.right.x, min(coord[i].to.y, lastCoord.left.y)};
                    }
                }

            }
            lastCoord.clear();
        }

        sum += abs(c2.x - c1.x) * abs(c2.y - c1.y);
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
    // solve("Input.in");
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