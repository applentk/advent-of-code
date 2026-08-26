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
    vector<string> a, b;
    bool bef = true;

    for (string s: in) {
        if (s.empty()) {
            bef = false;
            continue;
        }

        if (bef) {
            a.push_back(s);
        }
        else {
            b.push_back(s);
        }
    }

    vector<vector<int>> val;
    for (string s: b) {
        val.push_back(split_to<int>(s, ","));
    }
    
    map<int, set<int>> after;
    for (string s: a) {
        vector<int> token = split_to<int>(s, "|");
        int x = token[0], y = token[1];
        after[x].insert(y);
    }

    auto is_valid = [&](int at) {
        int n = val[at].size();
        for (int i = 0; i < n; i++) {
            for (int j = i+1; j < n; j++) {
                if (!after[val[at][i]].contains(val[at][j])) {
                    return false;
                }
            }
        }

        return true;
    };
    
    i64 sum = 0;
    for (int i = 0; i < (int)val.size(); i++) {
        if (is_valid(i)) {
            sum += val[i][val[i].size()/2];
        }
    }

    cout << sum << '\n';
}

void part_2(vector<string> in) {
    vector<string> a, b;
    bool bef = true;
    for (const string &s: in) {
        if (s.empty()) {
            bef = false;
            continue;
        }

        if (bef)
            a.push_back(s);
        else
            b.push_back(s);
    }

    vector<vector<int>> val;
    for (string s: b) {
        val.push_back(split_to<int>(s, ","));
    }
    
    map<int, set<int>> after;

    for (string s: a) {
        vector<int> token = split_to<int>(s, "|");
        int x = token[0], y = token[1];
        after[x].insert(y);
    }

    auto check = [&](int at) {
        int n = val[at].size();
        bool do_swap = false;

        for (int i = 0; i < n; i++) {
            for (int j = i+1; j < n; j++) {
                if (!after[val[at][i]].contains(val[at][j])) {
                    int x = val[at][j];
                    val[at].erase(val[at].begin() + j);
                    val[at].insert(val[at].begin() + i, x);
                    do_swap = true;
                }
            }
        }

        return do_swap;
    };
    
    i64 sum = 0;
    for (int i = 0; i < (int)val.size(); i++) {
        if (check(i)) {
            sum += val[i][val[i].size() / 2];
        }
    }

    cout << sum << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<string> ex(read_input("day5.ex"));
    vector<string> in(read_input("day5.in"));

    cout << "Part: 1" << '\n';
    part_1(ex);
    part_1(in);

    cout << '\n';

    cout << "Part: 2" << '\n';
    part_2(ex);
    part_2(in);
}