import sys

MAX_NODES = 100005

adj = [set() for _ in range(MAX_NODES)]
edges = []
directed_adj = [[] for _ in range(MAX_NODES)]


def is_lower_priority(u, v, adj_local):
    deg_u = len(adj_local[u])
    deg_v = len(adj_local[v])

    if deg_u != deg_v:
        return deg_u < deg_v
    return u < v


def solve():
    data = sys.stdin.read().strip().split()
    if not data:
        return

    it = iter(data)
    try:
        N = int(next(it))
        M = int(next(it))
    except StopIteration:
        return

    for i in range(N):
        adj[i].clear()
        directed_adj[i].clear()
    edges.clear()

    for _ in range(M):
        try:
            u = int(next(it))
            v = int(next(it))
        except StopIteration:
            break
        adj[u].add(v)
        adj[v].add(u)
        edges.append((u, v))

    total_paths = 0

    for i in range(N):
        k = len(adj[i])
        if k >= 2:
            total_paths += k * (k - 1) // 2

    for (u, v) in edges:
        if is_lower_priority(u, v, adj):
            directed_adj[u].append(v)
        else:
            directed_adj[v].append(u)

    total_triangles = 0

    for u in range(N):
        neighbors_out = directed_adj[u]
        k_out = len(neighbors_out)

        for i in range(k_out):
            v = neighbors_out[i]
            for j in range(i + 1, k_out):
                w = neighbors_out[j]

                if w in adj[v]:
                    total_triangles += 1

    final_result = total_paths - 3 * total_triangles

    sys.stdout.write(str(final_result) + "\n")


if __name__ == "__main__":
    solve()


