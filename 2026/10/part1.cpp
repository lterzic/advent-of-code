#include <bits/stdc++.h>

using namespace std;

static int bfs(const vector<string>& grid, pair<int, int> start)
{
    set<pair<int, int>> visited;    
    queue<pair<pair<int, int>, int>> q;
    q.push({start, 0});

    while (!q.empty()) {
        auto [p, d] = q.front();
        q.pop();

        if (visited.count(p))
            continue;
        visited.insert(p);

        auto [y, x] = p;
        if (grid[y][x] == 'S')
            return d;

        if (y > 0 && grid[y-1][x] != '#')
            q.push({{y-1, x}, d+1});
        if (y < grid.size()-1 && grid[y+1][x] != '#')
            q.push({{y+1, x}, d+1});
        if (x > 0 && grid[y][x-1] != '#')
            q.push({{y, x-1}, d+1});
        if (x < grid[y].size()-1 && grid[y][x+1] != '#')
            q.push({{y, x+1}, d+1});
    }

    assert(0);
    return -1;
}

static int solve(const vector<string>& grid)
{
    int total = 0;
    for (int y = 0; y < grid.size(); y++) {
        for (int x = 0; x < grid[y].size(); x++) {
            if (grid[y][x] == '@') {
                total += bfs(grid, {y, x});
            }
        }
    }
    return max(total, 1);
}

int main()
{
    int64_t total = 1;
    vector<string> grid;
    for (string s; getline(cin, s);) {
        if (s == "") {
            total *= solve(grid);
            grid.clear();
        } else {
            grid.push_back(s);
        }
    }
    total *= solve(grid);
    cout << total << '\n';
    return 0;
}