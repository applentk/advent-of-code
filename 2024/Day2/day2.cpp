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

template<typename T>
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

bool is_safe(vector<int> a) {
    bool is_ins = true;
    bool is_dec = true;
    bool is_valid = true;

    int n = a.size();
    for (int i = 0; i < n-1; i++) {
        if (a[i] >= a[i+1]) is_ins = false;
    }
    for (int i = 0; i < n-1; i++) {
        if (a[i] <= a[i+1]) is_dec = false;
    }

    for (int i = 0; i < n-1; i++) {
        if (!(1 <= abs(a[i]-a[i+1]) and abs(a[i]-a[i+1]) <= 3)) {
            is_valid = false;
        }
    }

    return (is_ins or is_dec) and is_valid;
}
 
template<typename T>
void part_1(int n, vector<T> a) {
    int cnt = 0;
    for (int i = 0; i < n; i++) {
        if (is_safe(a[i])) cnt++;
    }
    cout << cnt << '\n';
}

template<typename T>
void part_2(int n, vector<T> a) {
    int cnt = 0;
    for (int i = 0; i < n; i++) {
        if (is_safe(a[i])) { cnt++; continue; }

        for (int j = 0; j < int(a[i].size()); j++) {
            vector<int> b(a[i]);
            b.erase(b.begin() + j);
            if (is_safe(b)) {
                cnt++;
                break;
            }
        }
    }
    cout << cnt << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    auto a = read_input<int>(" ");
    int n = a.size();

    part_1(n, a);
    part_2(n, a);
}