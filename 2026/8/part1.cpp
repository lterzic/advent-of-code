#include <bits/stdc++.h>

using namespace std;

int main()
{
    string s;
    cin >> s >> s;

    size_t start, len;
    string t;
    cin >> t >> t >> start >> t >> t >> len;

    s.reserve(start + len);
    for (size_t n = 1; s.size() < s.capacity(); n++) {
        size_t m = s.capacity() - s.size();
        for (size_t i = 0; i < min(n, m); i++)
            s.push_back(s[2*(n-1)-i]);
    }

    cout << s.substr(start-1, len) << '\n';
    return 0;
}