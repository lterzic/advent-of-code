#include <bits/stdc++.h>

using namespace std;

int main()
{
    set<pair<int, int>> trees;

    size_t y = 0;
    for (string s; cin >> s; y++) {
        for (size_t x = 0; x < s.size(); x++)
            if (s[x] == '#')
                trees.insert({y, x});
    }

    size_t count = 0;
    for (const auto& [y2, x2] : trees) {
        for (const auto& [y1, x1] : trees) {
            int dy = y2 - y1;
            int dx = x2 - x1;
            if (dy == 0 && dx == 0)
                continue;
            count += trees.count({y1 - dx, x1 + dy}) && trees.count({y2 - dx, x2 + dy});
            count += trees.count({y1 + dx, x1 - dy}) && trees.count({y2 + dx, x2 - dy});
        }
    }

    cout << (count / 8) << '\n';
    return 0;
}