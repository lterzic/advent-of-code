#include <bits/stdc++.h>

using namespace std;

int main()
{
    vector<vector<bool>> trees;

    for (string s; cin >> s;) {
        vector<bool> v(s.size());
        for (size_t i = 0; i < s.size(); i++)
            v[i] = s[i] == '#';
        trees.push_back(std::move(v));
    }

    size_t h = trees.size();
    size_t w = trees[0].size();
    size_t count = 0;
    for (size_t y = 1; y < h; y++) {
        for (size_t x = 1; x < w; x++) {
            if (!trees[y][x])
                continue;
            for (size_t l = 1; l <= y && l <= x; l++)
                if (trees[y][x-l] && trees[y-l][x] && trees[y-l][x-l])
                    count++;
        }
    }

    cout << count << '\n';
    return 0;
}