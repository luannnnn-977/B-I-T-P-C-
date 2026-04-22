#include <iostream>
#include <vector>
#include <map>
#include <algorithm>
using namespace std;

int main() {
    // Danh sách các "trận đấu" (mỗi trận = 1 đỉnh)
    vector<string> match = {"AC", "AE", "AF", "BC", "BD", "CF", "DE", "EF"};
    int V = match.size();

    // Ma trận kề: nếu hai trận có chung đội => kề nhau
    vector<vector<int>> adj(V, vector<int>(V, 0));

    // Xây dựng ma trận kề
    for (int i = 0; i < V; ++i) {
        for (int j = i + 1; j < V; ++j) {
            // Nếu hai trận có chung 1 ký tự (chung đội)
            if (match[i][0] == match[j][0] || match[i][0] == match[j][1] ||
                match[i][1] == match[j][0] || match[i][1] == match[j][1]) {
                adj[i][j] = adj[j][i] = 1;
            }
        }
    }

    // Tô màu tham lam
    vector<int> color(V, -1);
    color[0] = 0;
    for (int u = 1; u < V; ++u) {
        vector<bool> used(V, false);
        for (int v = 0; v < V; ++v)
            if (adj[u][v] && color[v] != -1)
                used[color[v]] = true;

        int c;
        for (c = 0; c < V; ++c)
            if (!used[c]) break;

        color[u] = c;
    }

    // Gom theo màu (tuần thi đấu)
    map<int, vector<string>> byColor;
    for (int i = 0; i < V; ++i)
        byColor[color[i]].push_back(match[i]);

    // In ra ma trận kề (nếu muốn xem)
    cout << "=== MA TRAN KE ===\n   ";
    for (int i = 0; i < V; ++i) cout << match[i] << " ";
    cout << "\n";
    for (int i = 0; i < V; ++i) {
        cout << match[i] << " ";
        for (int j = 0; j < V; ++j)
            cout << adj[i][j] << "   ";
        cout << "\n";
    }

    // In kết quả tô màu
    cout << "\n=== KET QUA XEP LICH THI DAU ===\n";
    for (auto &p : byColor) {
        cout << "Tuan " << p.first + 1 << ": ";
        for (auto &tr : p.second) cout << tr << " ";
        cout << "\n";
    }

    int maxColor = *max_element(color.begin(), color.end());
    cout << "Tong so tuan can thiet: " << (maxColor + 1) << "\n";

    return 0;
}
