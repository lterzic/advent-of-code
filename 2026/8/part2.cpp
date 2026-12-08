#include <bits/stdc++.h>

using namespace std;

static size_t orig(size_t i, size_t l)
{
    if (i < l) return i;
    i -= l;

    size_t n = (-1.0 + sqrt(1 + 8*i)) / 2.0;
    size_t off = n - (i - n * (n+1) / 2);
    return orig(n + off, l);
}

int main()
{
    string s;
    cin >> s >> s;

    size_t start, len;
    string t;
    cin >> t >> t >> start >> t >> t >> len;

    for (size_t i = 0; i < len; i++)
        cout << s[orig(start - 1 + i + 100000000000000ULL, s.size())];
    cout << '\n';

    return 0;
}