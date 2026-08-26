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

vector<string> read_input(const char* file) {
    vector<string> lines;
    string line;
    ifstream stream(file);

    while (getline(stream, line)) {
        lines.push_back(line);
    }

    vector<string> inputs;
    for (const string &s: lines) {
        inputs.push_back(s);
    }

    return inputs;
}

void part_1(vector<string> in) {
    int n = in.size();
    int m = in[0].size();

    pair<int, int> cur;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (in[i][j] == '^') {
                cur = {i, j};
            }
        }
    }

    
    auto dir = [&](char c) {
        return (c == 'v' || c == '>' ? 1 : -1);
    };

    auto inc = [&](char c) {
        if (c == '^') return '>';
        if (c == '>') return 'v';
        if (c == 'v') return '<';
        if (c == '<') return '^';

        return '>';
    };

    bool running = true;
    char dirc = in[cur.first][cur.second];
    auto &[a, b] = cur;

    while (running) {
        while (0 <= a && a <= n-1 && 0 <= b && b <= m-1 && in[a][b] != '#') {
            in[a][b] = 'X';

            if (dirc == 'v' || dirc == '^') {
                a += dir(dirc);
            }
            else {
                b += dir(dirc);
            }
        }

        if (!(0 <= a && a <= n-1 && 0 <= b && b <= m-1)) {
            break;
        }

        if (in[a][b] == '#') { 
            if (dirc == 'v' || dirc == '^') {
                a -= dir(dirc);
            }
            else {
                b -= dir(dirc);
            }

            dirc = inc(dirc);
        }
    }

    int sum = 0;
    for (int i = 0; i < n; i++) {
        sum += count_if(in[i].begin(), in[i].end(), [&](char c) { return c == 'X'; });
    }

    cout << sum << '\n';
}

void part_2(vector<string> in) {
    int n = in.size();
    int m = in[0].size();

    pair<int, int> cur;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (in[i][j] == '^') {
                cur = {i, j};
            }
        }
    }

    auto print_in = [&]() {
        for (string s: in) {
            debug(s);
        }
        debug();
    };
    
    auto dir = [&](char c) {
        return (c == 'v' || c == '>' ? 1 : -1);
    };

    auto turn = [&](char c) {
        if (c == '^') return '>';
        if (c == '>') return 'v';
        if (c == 'v') return '<';
        if (c == '<') return '^';

        return '>';
    };

    auto is_valid = [&](int x, int y) {
        return (0 <= x && x <= n-1 && 0 <= y && y <= m-1);
    };

    auto run = [&](char d, int &x, int &y) -> void {
        if (d == 'v' || d == '^') {
            x += dir(d);
        }
        else {
            y += dir(d);
        }
    };

    char d = '^';
    auto &[x, y] = cur;
    
    int cnt = 0;
    while (is_valid(x, y)) {
        if (in[x][y] == '#') {
            if (d == 'v' || d == '^') {
                x -= dir(d);
            }
            else {
                y -= dir(d);
            }
            d = turn(d);
        }


        // create wall
        int wx = x, wy = y;
        if (d == 'v' || d == '^') {
            wx += dir(d);
        }
        else {
            wy += dir(d);
        }
        
        char og;

        if (is_valid(wx, wy)) {
            og = in[wx][wy];
            in[wx][wy] = '#';
        }

        char nd = turn(d);
        int nx = x;
        int ny = y;
        int cntx = 0;

        run(nd, nx, ny);

        vector<vector<int>> vst(n, vector<int>(m));

        if (!is_valid(wx, wy)) {
            goto next;
        }

        while (is_valid(nx, ny)) {
            if (in[nx][ny] == '#') {
                if (nd == 'v' || nd == '^') {
                    nx -= dir(nd);
                }
                else {
                    ny -= dir(nd);
                }
                nd = turn(nd);
            }

            vst[nx][ny]++;
            if (vst[nx][ny] >= 20) break;

            run(nd, nx, ny);
        }

        cnt += (vst[x][y] >= 3);

        in[wx][wy] = og;

        next:
        run(d, x, y);
    }

    cout << cnt << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<string> ex(read_input("day6.ex"));
    vector<string> in(read_input("day6.in"));

    cout << "Part 1" << '\n';
    part_1(ex);
    part_1(in);

    cout << '\n';

    cout << "Part 2" << '\n';
    part_2(ex);
    part_2(in);
}