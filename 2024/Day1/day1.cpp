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

template<typename T>
vector<T> split_to(string s, string delimiter) {
    vector<T> tokens;
    size_t pos = 0;

    auto parse_type = [&](string token) -> T {
        if constexpr (is_same<T, int>::value) return stoi(token);
        if constexpr (is_same<T, i64>::value) return stoll(token);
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
vector<vector<T>> read_input(string demiliter) {
    vector<string> lines;
    string line;
    while (getline(cin, line)) {
        lines.push_back(line);
    }

    vector<vector<T>> inputs;
    for (string s: lines) {
        inputs.push_back(split_to<T>(s, demiliter));
    }

    return inputs;
}

template<typename T>
void part_1(vector<T> a) {
    vector<int> l, r;
    for (auto b: a) {
        l.push_back(b[0]);
        r.push_back(b[1]);
    }

    sort(l.begin(), l.end());
    sort(r.begin(), r.end());

    i64 sum = 0;
    for (int i = 0; i < int(l.size()); i++) {
        sum += abs(l[i] - r[i]);
    }

    cout << sum << '\n';
}

template<typename T>
void part_2(vector<T> a) {
    vector<int> l, r;
    for (auto b: a) {
        l.push_back(b[0]);
        r.push_back(b[1]);
    }

    map<int, int> mp;
    for (int x: r) mp[x]++;

    i64 sum = 0;
    for (int x: l) {
        if (mp.contains(x))
            sum += (x * mp[x]);
    }

    cout << sum << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    auto a = read_input<int>(" ");

    part_1(a);
    part_2(a);
}