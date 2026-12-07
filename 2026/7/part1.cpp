#include <bits/stdc++.h>

using namespace std;

using pii = pair<int, int>;
using delta = pair<string, pii>;
using between = pair<string, string>;
using loc = variant<pii, delta, between>;

static unordered_map<string, loc> locs;

pii operator+(const pii& a, const pii& b)
{
    return {a.first + b.first, a.second + b.second};
}

static pii get_loc(const string& key)
{
    const auto& l = locs.at(key);

    if (l.index() == 0)
        return get<0>(l);
    if (l.index() == 1) {
        pii r = get<1>(l).second + get_loc(get<1>(l).first);
        locs[key] = r;
        return r;
    }
    pii mid = get_loc(get<2>(l).first) + get_loc(get<2>(l).second);
    mid = {mid.first / 2, mid.second / 2};
    locs[key] = mid;
    return mid;
}

int main()
{
    for (string s; getline(cin, s);) {
        istringstream iss(s);

        string key, tmp;
        iss >> key >> tmp >> tmp;

        if (tmp == "at") {
            int a, b; char c;
            iss >> a >> c >> b;
            locs[key] = pii{a, b};
        } else if (tmp == "between") {
            string a, b;
            iss >> a >> tmp >> b;
            locs[key] = between{a, b};
        } else {
            istringstream nums(tmp);
            int a, b; char c;
            nums >> a >> c >> b;
            iss >> tmp >> tmp;
            locs[key] = delta{tmp, {a, b}};
        }
    }

    auto res = get_loc("SHOVEL");
    cout << res.first << ',' << res.second << '\n';
    return 0;
}