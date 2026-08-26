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

// O(l * n * n*n!)
void part_1(vector<string> in) {
    i64 cnt = 0;
    for (string &s: in) {
        vector<i64> tok = split_to<i64>(s, " ");

        i64 x = tok[0];
        vector<i64> a(tok.begin() + 1, tok.end());
        int n = a.size();
        for (int i = 0; i < n; i++) {
            int plus = i;
            int mul = n-1-i;

            vector<char> p;
            for (int i = 0; i < plus; i++) p.push_back('+');
            for (int i = 0; i < mul; i++) p.push_back('*');

            sort(p.begin(), p.end());

            do {
                i64 sum = a[0];
                for (int i = 1; i < n; i++) {
                    if (p[i-1] == '+') {
                        sum += a[i];
                    }
                    else {
                        sum *= a[i];
                    }
                }

                if (sum == x) {
                    cnt += x;
                    goto next;
                }
            }
            while (next_permutation(p.begin(), p.end()));
        }

        next:
        cout << flush;
    }

    cout << cnt << '\n';
}


// O(l * n^2 * n*n!)
void part_2(vector<string> in) {
i64 cnt = 0;
    for (string &s: in) {
        vector<i64> tok = split_to<i64>(s, " ");

        i64 x = tok[0];
        vector<i64> a(tok.begin() + 1, tok.end());
        int n = a.size();

        for (int i = 0; i < n; i++) {
            for (int j = 0; j+i < n; j++) {
                int plus = i;
                int mul = j;
                int op = n-1-(i+j);

                vector<char> p;
                for (int i = 0; i < plus; i++) p.push_back('+');
                for (int i = 0; i < mul; i++) p.push_back('*');
                for (int i = 0; i < op; i++) p.push_back('|');

                sort(p.begin(), p.end());

                do {
                    i64 sum = a[0];
                    for (int i = 1; i < n; i++) {
                        if (p[i-1] == '+') {
                            sum += a[i];
                        }
                        else if (p[i-1] == '|') {
                            sum = stoll(to_string(sum) + to_string(a[i]));
                        }
                        else {
                            sum *= a[i];
                        }
                    }

                    if (sum == x) {
                        cnt += x;
                        goto next;
                    }
                }
                while (next_permutation(p.begin(), p.end()));
            }
        }

        next:
        cout << flush;
    }

    cout << cnt << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<string> ex(read_input("day7.ex"));
    vector<string> in(read_input("day7.in"));

    cout << "Part: 1" << '\n';
    part_1(ex);
    part_1(in);

    cout << '\n';

    cout << "Part: 2" << '\n';
    part_2(ex);
    part_2(in);
}