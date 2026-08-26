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
    vector<i64> a(split_to<i64>(in[0], " "));
    
    for (int r = 1; r <= 25; r++) {
        vector<i64> b;
        for (auto &x: a) {
            if (x == 0) {
                b.push_back(1);
            }
            else if (to_string(x).size() % 2 == 0) {
                string s = to_string(x);
                int n = s.size();

                b.push_back(stoll(to_string(x).substr(0, n/2)));
                b.push_back(stoll(to_string(x).substr(n/2, n/2)));
            }
            else {
                b.push_back(2024LL * x);
            }
        }
        a = b;
    }

    cout << a.size() << '\n';
}

void part_2(vector<string> in) {
    vector<int> a(split_to<int>(in[0], " "));
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<string> ex(read_input("day11.ex"));
    vector<string> in(read_input("day11.in"));

    cout << "Part: 1" << '\n';
    part_1(ex);
    // part_1(in);

    cout << '\n';

    cout << "Part: 2" << '\n';
    part_2(ex);
    part_2(in);
}