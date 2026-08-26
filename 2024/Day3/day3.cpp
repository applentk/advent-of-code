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
T parse_type(string token) {
    if constexpr (is_same<T, int>::value) return stoi(token);
    if constexpr (is_same<T, i64>::value) return stoll(token);
    if constexpr (is_same<T, float>::value) return stof(token);
    if constexpr (is_same<T, double>::value) return stod(token);
    if constexpr (is_same<T, long double>::value) return stold(token);
    if constexpr (is_same<T, string>::value) return token;

    throw new runtime_error("Can't cast string to this type");
}

template<typename T = string>
vector<T> split_to(string s, string delimiter) {
    vector<T> tokens;
    size_t pos = 0;

    while ((pos = s.find(delimiter)) != string::npos) {
        string token = s.substr(0, pos);
        s.erase(0, pos + delimiter.length());

        if (!token.empty()) {
            tokens.push_back(parse_type<T>(token));
        }
    }

    if (!s.empty()) {
        tokens.push_back(parse_type<T>(s));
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

template<typename T = string>
vector<T> read_input() {
    vector<string> lines;
    string line;
    while (getline(cin, line)) {
        lines.push_back(line);
    }
    
    vector<T> inputs;
    for (string s: lines) {
        inputs.push_back(s);
    }

    return inputs;
}

i64 eval(smatch match) {
    int a = stoi(match[1].str());
    int b = stoi(match[2].str());
    return i64(a) * b;
}

template<typename T>
void part_1(int n, vector<T> a) {
    string s;
    for (string b: a) s += b;

    regex pattern(R"(mul\((\d+),(\d+)\))");

    auto l = sregex_iterator(s.begin(), s.end(), pattern);
    auto r = sregex_iterator();

    i64 sum = 0;
    for (auto i = l; i != r; i++) {
        sum += eval(*i);
    }

    cout << sum << '\n';
}

template<typename T>
void part_2(int n, vector<T> a) {
    string s;
    for (string b: a) s += b;

    regex pattern(R"(mul\((\d+),(\d+)\))");
    regex pattern2(R"(do\(\)|don't\(\))");

    auto l = sregex_iterator(s.begin(), s.end(), pattern);
    auto r = sregex_iterator();

    vector<smatch> p;

    for (auto i = l; i != r; i++) {
        auto match = *i;
        p.push_back(match);
    }

    l = sregex_iterator(s.begin(), s.end(), pattern2);
    r = sregex_iterator();

    for (auto i = l; i != r; i++) {
        auto match = *i;
        p.push_back(match);
    }

    sort(p.begin(), p.end(), [&](const smatch &x, const smatch &y) {
        return x.position() < y.position();
    });

    i64 sum = 0;
    bool doing = true;
    for (auto x: p) {
        string s = x.str();
        if (s == "do()") {
            doing = true;
        }
        else if (s == "don't()") {
            doing = false;
        }
        else if (doing) {
            sum += eval(x);
        }
    }    

    cout << sum << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    auto a = read_input();
    int n = a.size();

    part_1(n, a);
    part_2(n, a);
}