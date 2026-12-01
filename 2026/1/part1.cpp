#include <bits/stdc++.h>

using namespace std;

int main()
{
    unordered_map<int, int> count;

    for (int i; cin >> i;) {
        count[i]++;
    }

    vector<pair<int, int>> pairs;
    pairs.reserve(count.size());

    for (const auto& [a, b] : count)
        pairs.push_back({b, a});

    sort(pairs.rbegin(), pairs.rend());
    int64_t res = pairs[0].second * pairs[1].second * pairs[2].second;
    cout << res << '\n';
}