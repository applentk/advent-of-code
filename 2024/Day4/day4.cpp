#include <bits/stdc++.h>
using namespace std;

#ifdef APPLE
#include <competitive/debug>
#else
#define debug(...) void()
#endif

template<typename T> T max(const vector<T>& a) { return *max_element(a.begin(), a.end()); }
template<typename T> T min(const vector<T>& a) { return *min_element(a.begin(), a.end()); }

using i64 = int64_t;

template<typename T = string>
vector<T> split_to(string s, string delimiter) {
    vector<T> tokens;
    size_t pos = 0;

    auto parse_type = [&](string token) -> T {
        if constexpr (is_same<T, int>::value) return stoi(token);
        if constexpr (is_same<T, i64>::value) return stoll(token);
        if constexpr (is_same<T, float>::value) return stof(token);
        if constexpr (is_same<T, double>::value) return stod(token);
        if constexpr (is_same<T, long double>::value) return stold(token);
        if constexpr (is_same<T, string>::value) return token;

        throw new runtime_error("Can't cast string to this type");
    };

    while ((pos = s.find(delimiter)) != string::npos) {
        string token = s.substr(0, pos);
        s.erase(0, pos + delimiter.length());

        if (!token.empty()) {
            tokens.push_back(parse_type(token));
        }
    }

    if (!s.empty()) {
        tokens.push_back(parse_type(s));
    }

    return tokens;
}

template<typename T = string>
vector<vector<T>> read_input(const char* file, string demiliter) {
    vector<string> lines;
    
    ifstream stream(file);
    string line;

    while (getline(stream, line)) {
        lines.push_back(line);
    }

    vector<vector<T>> inputs;
    for (string s: lines) {
        inputs.push_back(split_to<T>(s, demiliter));
    }

    return inputs;
}

template<typename T>
void part_1(int n, vector<T> in) {
    vector<string> a;

    for (auto v: in) {
        for (string s: v) {
            a.push_back(s);
        }
    }

    n = a.size();
    int m = a[0].size();

    auto find_word = [&](int posx, int posy) {
        vector<int> d{0, 1, -1};
        int cnt = 0;
        for (int dx: d) {
            for (int dy: d) {
                if (dx == 0 && dy == 0) continue;
                string s = "";
                for (int i = -1; i < 3; i++) {
                    int px = (!dx ? posx : (dx + (dx < 0 ? -i : i)) + posx);
                    int py = (!dy ? posy : (dy + (dy < 0 ? -i : i)) + posy);

                    if (0 <= px && px <= n-1 && 0 <= py && py <= m-1) {
                        s += a[px][py];
                    }
                }

                if (s == "XMAS") {
                    cnt++;
                }
            }
        }

        return cnt;
    };

    int cnt = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (a[i][j] == 'X')
                cnt += find_word(i, j);
        }
    }

    cout << cnt << '\n';
}

template<typename T>
void part_2(int n, vector<T> in) {
    vector<string> a;

    for (auto v: in) {
        for (string s: v) {
            a.push_back(s);
        }
    }

    n = a.size();
    int m = a[0].size();

    auto find_word = [&](int x, int y) {
        string s = "";
        string t = "";

        for (int i = -1; i <= 1; i++) {
            for (int j = -1; j <= 1; j++) {
                if (!i || !j) continue;

                if (i == j) {
                    s += a[x+i][y+j];
                }
                else {
                    t += a[x+i][y+j]; 
                }
            }
        }

        sort(s.begin(), s.end());
        sort(t.begin(), t.end());
        
        return (s == "MS" && t == "MS");
    };  

    int cnt = 0;
    for (int i = 1; i < n-1; i++) {
        for (int j = 1; j < m-1; j++) {
            if (a[i][j] == 'A') {
                cnt += find_word(i, j);
            }
        }
    }

    cout << cnt << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    auto ex = read_input("day4.ex", " ");
    auto in = read_input("day4.in", " ");

    int n = ex.size();

    cout << "Part: 1" << '\n';
    part_1(n, ex);
    part_1(n, in);

    cout << "Part: 2" << '\n';
    part_2(n, ex);
    part_2(n, in);
}