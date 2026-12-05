#include <bits/stdc++.h>

using namespace std;

enum class ops {
    push, mult, div, repl, oct, bksp
};

static vector<pair<ops, pair<size_t, size_t>>> v;
static unordered_set<size_t> reach;

static void dfs(size_t n, size_t depth)
{
    if (depth <= 3)
        reach.insert(n);
    if (depth == 3)
        return;

    for (const auto& [op, nums] : v) {
        switch (op) {
        case ops::push:
            dfs(10 * n + nums.first, depth + 1);
            break;
        case ops::mult:
            dfs(n * nums.first, depth + 1);
            break;
        case ops::div:
            dfs(n / nums.first, depth + 1);
            break;
        case ops::repl: {
            size_t t = n, r = 0, e = 1;
            do {
                r += e * (t % 10 == nums.first ? nums.second : (t % 10));
                e *= 10;
                t /= 10;
            } while (t);
            dfs(r, depth + 1);
            break;
        }
        case ops::oct: {
            size_t t = n, r = 0, e = 1;
            while (t) {
                r += (t & 7) * e;
                t >>= 3;
                e *= 10;
            }
            dfs(r, depth + 1);
            break;
        }
        case ops::bksp:
            dfs(n / 10, depth + 1);
            break;
        }
    }
}

int main()
{
    for (string s; cin >> s;) {
        istringstream iss(s);
        char c; iss >> c;
        switch (s[1]) {
        case '*':
            v.push_back({ops::mult, {}});
            iss >> c >> v.back().second.first;
            break;
        case '/':
            v.push_back({ops::div, {}});
            iss >> c >> v.back().second.first;
            break;
        case 'o':
            v.push_back({ops::oct, {}});
            break;
        case 'b':
            v.push_back({ops::bksp, {}});
            break;
        default: {
            v.push_back({ops::push, {}});
            iss >> v.back().second.first;
            iss >> c;
            if (c == '-') {
                iss >> c;
                v.back().first = ops::repl;
                iss >> v.back().second.second;
            }
            break;
        }
        }
    }

    dfs(0, 0);
    
    size_t total = 0;
    for (size_t n : reach) {
        total += n;
    }
    cout << total << '\n';
}