#include <iostream>
#include <vector>
#include <set>
#include <algorithm>
#include <cmath>

using namespace std;

const int MAX_NODES = 100005;

vector<set<int>> adj(MAX_NODES);
vector<pair<int, int>> edges;
vector<vector<int>> directed_adj(MAX_NODES);

bool is_lower_priority(int u, int v, const vector<set<int>>& adj) {
    int deg_u = adj[u].size();
    int deg_v = adj[v].size();

    if (deg_u != deg_v) {
        return deg_u < deg_v;
    }
    return u < v;
}

void solve() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int N, M;
    if (!(cin >> N >> M)) return;

    for(int i = 0; i < N; ++i) {
        adj[i].clear();
        directed_adj[i].clear();
    }
    edges.clear();

    for (int i = 0; i < M; ++i) {
        int u, v;
        if (!(cin >> u >> v)) break;
        adj[u].insert(v);
        adj[v].insert(u);
        edges.push_back({u, v});
    }

    long long total_paths = 0;

    for (int i = 0; i < N; ++i) {
        long long k = adj[i].size();
        if (k >= 2) {
            total_paths += k * (k - 1) / 2;
        }
    }

    for (const auto& edge : edges) {
        int u = edge.first;
        int v = edge.second;

        if (is_lower_priority(u, v, adj)) {
            directed_adj[u].push_back(v);
        } else {
            directed_adj[v].push_back(u);
        }
    }

    long long total_triangles = 0;

    for (int u = 0; u < N; ++u) {
        const vector<int>& neighbors_out = directed_adj[u];
        int k_out = neighbors_out.size();

        for (int i = 0; i < k_out; ++i) {
            int v = neighbors_out[i];
            for (int j = i + 1; j < k_out; ++j) {
                int w = neighbors_out[j];

                if (adj[v].count(w)) {
                    total_triangles++;
                }
            }
        }
    }

    long long final_result = total_paths - 3 * total_triangles;

    cout << final_result << "\n";
}

int main() {
    solve();
    return 0;
}