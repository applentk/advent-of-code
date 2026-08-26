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

template<typename T>
ostream& operator<<(ostream& out, vector<T> ar) {
    for (int i = 0; i < (int)ar.size(); i++) {
        out << ar[i] << " ";
    }
    return out;
}

template<typename T>
ostream& operator<<(ostream& out, pair<T, T> ar) {
    out << ar.first << " " << ar.second;
    return out;
}

struct point {
	int x, y;
    point(int x, int y): x(x), y(y) { }
};

int orientation(point a, point b, point c) {
	//orientation of point 'c' w.r.t. vector ab
	int val = (b.y - a.y)*(c.x - b.x) - (b.x - a.x)*(c.y - b.y);
	if(val == 0) {
		return 0;
	}
	return (val > 0) ? 1 : 2; // 1 : clockwise , 2 : counterclockwise
}

bool onSegment(point a, point c, point b) {
	// checks if 'c' lies on line segment 'ab'

	if((c.x <= max(a.x, b.x) && c.x >= min(a.x, b.x)) && (c.y <= max(a.y, b.y) && c.y >= min(a.y, b.y))) {
		return true;
	}
	return false;
}


bool doIntersect(point a, point b, point c, point d) {
	int o1 = orientation(a, b, c);
	int o2 = orientation(a, b, d);
	int o3 = orientation(c, d, a);
	int o4 = orientation(c, d, b);

	if(o1 != o2 && o3 != o4) return true;

	if(o1 == 0 && onSegment(a, c, b)) return true;
	if(o2 == 0 && onSegment(a, d, b)) return true;
	if(o3 == 0 && onSegment(c, a, d)) return true;
	if(o4 == 0 && onSegment(c, b, d)) return true;

	return false;

}

void solve(string input) {
    vector<string> in = getInput(input);
    int n = in.size();    
    
    vector<pair<vector<int>, vector<int>>> coords(n);
    for (int i = 0; i < n; i++) {
        vector<string> c = split(in[i], "~");
        vector<string> num1 = split(c[0], ",");
        vector<string> num2 = split(c[1], ",");

        for (int j = 0; j < num1.size(); j++) {
            coords[i].first.add(stoi(num1[j]));
            coords[i].second.add(stoi(num2[j]));
        }
    }

    sort(all(coords), [&](pair<vector<int>, vector<int>> p1, pair<vector<int>, vector<int>> p2) {
        return p1.second[2] < p2.second[2];
    });
    
    int cur = 1;
    for (int i = 0; i < n; i++) {
        int diff = coords[i].first[2] - cur;
        coords[i].first[2] -= diff;
        coords[i].second[2] -= diff;

        cur = coords[i].second[2]+1;
    }
    
    auto getAllFromZ = [&](int z) {
        vector<pair<vector<int>, vector<int>>> allCoords;
        for (int i = 0; i < n; i++) {
            if (coords[i].second[2] == z)
                allCoords.add(coords[i]);
        }

        return allCoords;
    };

    auto overlap = [&](pair<vector<int>, vector<int>> p1, pair<vector<int>, vector<int>> p2) {
        int px1 = p1.first[0], py1 = p1.first[1];
        int px2 = p1.second[0], py2 = p1.second[1];
        int qx1 = p2.first[0], qy1 = p2.first[1];
        int qx2 = p2.second[0], qy2 = p2.second[1];

        return doIntersect(point(px1, py1), point(px2, py2), point(qx1, qy1), point(qx2, qy2));
    };

    for (int i = 1; i < n; i++) {
        int cur = coords[i].first[2]-1;
        while (true) {
            if (cur == 0) break;
            vector<pair<vector<int>, vector<int>>> sameZ = getAllFromZ(cur);

            bool intersect = false;
            for (auto v: sameZ) {
                if (overlap(coords[i], v)) {
                    intersect = true;
                    break;
                }
            }

            if (!intersect) {
                coords[i].first[2]--;
                coords[i].second[2]--;

                cur--;
            }
            else {
                break;
            }
        }
    }

    map<pair<int, int>, int> cnt;
    for (auto [v1, v2]: coords) {
        // cout << v1 << " " << v2 << '\n';
        cnt[{v1[2], v2[2]}]++;
    }

    int ans = 1;
    for (auto [v1, v2]: coords) {
        if (cnt[{v1[2], v2[2]}] > 1)
            ans++;
    }

    cout << ans;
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