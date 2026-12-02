#include <bits/stdc++.h>

using namespace std;

static const unordered_map<char, int> pos {
    {'r', 0},
    {'o', 1},
    {'y', 2},
    {'g', 3},
    {'b', 4},
    {'v', 5}
};

int main()
{
    int total = 0;

    char c = 'r';
    for (char next; cin >> next; ) {
        int pc = pos.at(c);
        int pn = pos.at(next);

        int move = pn - pc;
        if (move <= 0)
            move += 6;
        total += move;
        c = next;
    }

    cout << total << '\n';
}