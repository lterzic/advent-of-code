#include <bits/stdc++.h>

using namespace std;

int main()
{
    size_t total = 0;

    for (string s; cin >> s;) {
        for (size_t l = 1; l <= s.size(); l++) {
            string inst(l, '?');

            bool correct = true;
            for (size_t i = 0; i < s.size(); i++) {
                if (s[i] == '?')
                    continue;
                size_t ip = i % l;
                if (inst[ip] == '?')
                    inst[ip] = s[i];
                if (inst[ip] != s[i]) {
                    correct = false;
                    break;
                }
            }

            if (correct) {
                total += l;
                break;
            }
        }
    }

    cout << total << '\n';
}