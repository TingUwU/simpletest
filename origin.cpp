#include <iostream>
#include <vector>
#include <queue>

using namespace std;

// BFS 函數，計算從 start_node 到圖中所有其他節點的最短距離
// 返回一個 vector，其中包含了從 start_node 出發的距離
vector<int> bfs(int start_node, int n, const vector<vector<int>>& adj) {
    // 初始化距離陣列，-1 代表不可達或未訪問
    vector<int> dist(n, -1);
    queue<int> q;

    // 設定起點的距離為 0，並將其加入佇列
    dist[start_node] = 0;
    q.push(start_node);

    while (!q.empty()) {
        int u = q.front();
        q.pop();

        // 遍歷當前節點 u 的所有鄰居 v
        for (int v : adj[u]) {
            // 如果鄰居 v 還未被訪問過
            if (dist[v] == -1) {
                // 更新 v 的距離並將其加入佇列
                dist[v] = dist[u] + 1;
                q.push(v);
            }
        }
    }

    return dist;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(false);

    int n, m;
    cin >> n >> m;

    int u, v;
    cin >> u >> v;

    // 建立鄰接表 (Adjacency List) 來表示有向圖
    vector<vector<int>> adj(n);
    for (int i = 0; i < m; ++i) {
        int a, b;
        cin >> a >> b;
        // 存在一條從 a 到 b 的有向邊
        adj[a].push_back(b);
    }

    // 第一次 BFS：計算從 u 到所有點的最短距離
    vector<int> dist_from_u = bfs(u, n, adj);
    
    // 第二次 BFS：計算從 v 到所有點的最短距離
    vector<int> dist_from_v = bfs(v, n, adj);

    // 從結果中取出需要的距離值
    int u_to_v_dist = dist_from_u[v];
    int v_to_u_dist = dist_from_v[u];

    // 檢查是否有任一方向不可達
    if (u_to_v_dist == -1 || v_to_u_dist == -1) {
        cout << -1 << "\n";
    } else {
        // 輸出雙向距離總和
        cout << u_to_v_dist + v_to_u_dist << "\n";
    }

    return 0;
}
