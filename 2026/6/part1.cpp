#include <bits/stdc++.h>

using namespace std;

int main()
{
    unordered_map<int, unordered_set<int>> edges;
    for (string s; getline(cin, s);) {
        istringstream iss(s);
        int a; char c; iss >> a >> c;
        for (int b; iss >> b;) {
            edges[a].insert(b);
            edges[b].insert(a);
            iss >> c;
        }
    }

    auto bfs = [&edges](int start) {
        const auto n = static_cast<size_t>(sqrt(edges.size()));
        
        unordered_set<int> visited, diag;
        visited.reserve(edges.size());
        diag.reserve(n);

        queue<pair<int, unsigned>> q;
        q.push({start, 0});
        while (!q.empty() && diag.size() < n) {
            auto [id, d] = q.front();
            q.pop();
            
            if (visited.count(id))
                continue;
            visited.insert(id);

            if (d == n-1)
                diag.insert(id);
            for (int nb : edges[id])
                q.push({nb, d+1});
        }

        return diag;
    };

    vector<int> corners;
    for (const auto& [id, nbs] : edges)
        if (nbs.size() == 2)
            corners.push_back(id);
    
    auto diag = bfs(corners[0]);
    for (int c : corners) {
        if (diag.count(c)) {
            auto diag2 = bfs(c);
            for (int e : diag2) {
                if (diag.count(e)) {
                    cout << e << '\n';
                    return 0;
                }
            }
        }
    }
    return 1;
}