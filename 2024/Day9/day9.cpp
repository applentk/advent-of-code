#include <bits/stdc++.h>
using namespace std;

#ifdef APPLE
#include <competitive/debug>
#else
#define debug(...) void()
#endif

template<typename T> bool chmax(T &a, const T &b) { return (b > a ? a = b, true : false); }
template<typename T> bool chmin(T &a, const T &b) { return (b < a ? a = b, true : false); }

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
    string s = in[0];
    int n = s.size();

    vector<int> a;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < int(s[i]-'0'); j++) {
            a.push_back(i % 2 == 0 ? i / 2 : -1);
        }
    }

    int i = 0;
    int j = int(a.size())-1;

    while (i < j) {
        while (i < j && a[i] != -1) i++;
        while (i < j && a[j] == -1) j--;

        swap(a[i], a[j]);
        i++, j--;
    }

    i64 sum = 0;
    for (int i = 0; i < int(a.size()); i++) {
        if (a[i] != -1) {
            sum += i64(a[i]) * i;
        }
    }

    cout << sum << '\n';
}


void part_2(vector<string> in) {
    string s = in[0];
    int n = s.size();

    int hole = -INT_MAX;
    int id = -INT_MAX;

    vector<int> a;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < int(s[i]-'0'); j++) {
            a.push_back(i % 2 == 0 ? (chmax(id, i/2+1), i/2+1) : (chmax(hole, i/2+1), -(i/2+1)));
        }
    }

    int m = a.size();

    map<int, pair<int, int>> id_seg;
    for (int i = 0; i < m; i++) {
        if (!id_seg.contains(a[i])) {
            id_seg[a[i]] = {INT_MAX, -INT_MAX};
        }

        chmin(id_seg[a[i]].first, i);
        chmax(id_seg[a[i]].second, i);
    }

    for (int i = id; i >= 1; i--) {
        auto &[num_l, num_r] = id_seg[a[i]];
        int len_num = num_r - num_l + 1;
        
        for (int j = 1; j <= hole; j++) {
            auto &[hole_l, hole_r] = id_seg[-j];
            int len_hole = hole_r - hole_l + 1;

            if (len_num <= len_hole) {
                len_hole -= len_num;
                swap(num_l, hole_l);
                swap(num_r, hole_r);
            }
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<string> ex(read_input("day9.ex"));
    vector<string> in(read_input("day9.in"));

    cout << "Part: 1" << '\n';
    part_1(ex);
    part_1(in);

    cout << '\n';

    cout << "Part: 2" << '\n';
    part_2(ex);
    // part_2(in);
}