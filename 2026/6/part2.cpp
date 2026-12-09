#include <bits/stdc++.h>

using namespace std;

static pair<int, int> transform(const pair<int, int>& p, int t)
{
    auto [y, x] = p;
    switch (t) {
    case 0: return {y, x};
    case 1: return {-x, y};
    case 2: return {-y, -x};
    case 3: return {x, -y};
    case 4: return {y, -x};
    case 5: return {x, y};
    case 6: return {-y, x};
    case 7: return {-x, -y};
    }
    assert(0);
}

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

    const auto n = static_cast<size_t>(sqrt(edges.size()));

    auto bfs = [&edges, n](int start) {
        int adj_corner = -1;
        
        unordered_map<int, int> dist;
        dist.reserve(edges.size());

        queue<pair<int, unsigned>> q;
        q.push({start, 0});
        while (!q.empty()) {
            auto [id, d] = q.front();
            q.pop();
            
            if (dist.count(id))
                continue;
            dist[id] = d;

            if (d == n-1 && edges[id].size() == 2)
                adj_corner = id;

            for (int nb : edges[id])
                if (!dist.count(nb))
                    q.push({nb, d+1});
        }

        return make_pair(dist, adj_corner);
    };

    vector<int> corners;
    for (const auto& [id, nbs] : edges)
        if (nbs.size() == 2)
            corners.push_back(id);
    
    auto [dist_ul, adj] = bfs(corners[0]);
    auto dist_ur = bfs(adj).first;

    // dist_ul(y,x) = y + x, dist_ur(y,x) = y + n - 1 - x
    // y = (ul + ur - n + 1) / 2, x = (ul - ur + n - 1) / 2
    auto coords = [&dist_ul, &dist_ur, n](int id) {
        const auto ul = dist_ul.at(id);
        const auto ur = dist_ur.at(id);
        return make_pair((ul + ur - n + 1) / 2, (ul - ur + n - 1) / 2);
    };

    auto p1 = coords(1), p2 = coords(2), p3 = coords(3);
    pair<int, int> target1 = {46, 29}, target2 = {28, 58}, target3 = {55, 34};

    for (int t = 0; t < 8; t++) {
        auto r1 = transform(p1, t);
        int dy = target1.first - r1.first;
        int dx = target1.second - r1.second;

        auto apply = [&](pair<int, int> p) {
            auto r = transform(p, t);
            return make_pair(r.first + dy, r.second + dx);
        };

        if (apply(p2) == target2 && apply(p3) == target3) {
            auto [y, x] = apply(coords(2026));
            cout << (y+1) << ',' << (x+1) << '\n';
            return 0;
        }
    }
    return 1;
}