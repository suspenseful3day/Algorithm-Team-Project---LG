#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <tuple>
#include <limits>

using namespace std;

using ll = long long;
const ll INF = (ll)4e18;

struct Edge {
    int to;
    ll w;
};

struct RawEdge {
    int u, v;
    ll w;
};

struct DSU {
    vector<int> parent, rnk;
    DSU(int n = 0) { init(n); }

    void init(int n) {
        parent.resize(n);
        rnk.assign(n, 0);
        for (int i = 0; i < n; i++) parent[i] = i;
    }

    int find(int x) {
        if (parent[x] == x) return x;
        return parent[x] = find(parent[x]);
    }

    bool unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b) return false;
        if (rnk[a] < rnk[b]) swap(a, b);
        parent[b] = a;
        if (rnk[a] == rnk[b]) rnk[a]++;
        return true;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    if (!(cin >> N >> M)) return 0;

    vector<vector<Edge>> graph(N + 1);
    vector<RawEdge> edges;
    edges.reserve(M);

    for (int i = 0; i < M; i++) {
        int s, e;
        ll w;
        cin >> s >> e >> w;
        graph[s].push_back({ e, w });
        graph[e].push_back({ s, w });
        edges.push_back({ s, e, w });
    }

    int K;
    cin >> K;
    vector<int> keys(K);
    for (int i = 0; i < K; i++) cin >> keys[i];

    // 1. multi-source Dijkstra
    vector<ll> dist(N + 1, INF);
    vector<int> belong(N + 1, -1);

    // (dist, node)
    priority_queue<
        pair<ll, int>,
        vector<pair<ll, int>>,
        greater<pair<ll, int>>
    > pq;

    for (int i = 0; i < K; i++) {
        int v = keys[i];
        dist[v] = 0;
        belong[v] = i;          // 그룹 번호 0 ~ K-1
        pq.push({ 0, v });
    }

    while (!pq.empty()) {
        ll d = pq.top().first;
        int x = pq.top().second;
        pq.pop();
        if (d != dist[x]) continue;

        for (const auto& e : graph[x]) {
            int y = e.to;
            ll nd = d + e.w;
            if (nd < dist[y]) {
                dist[y] = nd;
                belong[y] = belong[x];
                pq.push({ nd, y });
            }
        }
    }

    // 2. 서로 다른 그룹을 잇는 후보 간선 생성
    struct CandEdge {
        int a, b;
        ll w;
    };
    vector<CandEdge> cand;
    cand.reserve(M);

    for (const auto& e : edges) {
        int u = e.u;
        int v = e.v;
        int su = belong[u];
        int sv = belong[v];
        if (su == -1 || sv == -1) continue;
        if (su == sv) continue;   // 같은 그룹이면 패스

        ll cost = dist[u] + e.w + dist[v];
        cand.push_back({ su, sv, cost });
    }

    // 3. Kruskal MST on K groups
    sort(cand.begin(), cand.end(),
        [](const CandEdge& a, const CandEdge& b) {
            return a.w < b.w;
        });

    DSU dsu(K);
    ll answer = 0;
    int cnt = 0;

    for (const auto& ce : cand) {
        if (dsu.unite(ce.a, ce.b)) {
            answer += ce.w;
            cnt++;
            if (cnt == K - 1) break;
        }
    }

    cout << answer << '\n';
    return 0;
}
