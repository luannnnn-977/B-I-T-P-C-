#include <iostream>
#include <vector>
#include <map>
#include <algorithm>
using namespace std;

const int V = 8; // A,B,C,D,E,F,G,H

int main() {
    // Các cạnh của đồ thị (theo mô tả từ hình)
    vector<pair<int,int>> edges = {
        {0,1}, {0,2}, {0,3}, // A-B, A-C, A-D
        {1,2}, {1,4},        // B-C, B-E
        {2,3},                // C-D
        {3,5}, {3,6},         // D-F, D-G
        {4,5}, {4,7},         // E-F, E-H
        {5,6}, {5,7},         // F-G, F-H
        {6,7}                 // G-H
    };

    // Tạo ma trận kề
    vector<vector<int>> adj(V, vector<int>(V, 0));
    for (auto &e : edges) {
        int u = e.first, v = e.second;
        adj[u][v] = 1;
        adj[v][u] = 1;
    }

    // Màu cho từng đỉnh (-1 = chưa tô)
    vector<int> color(V, -1);
    color[0] = 0; // tô đỉnh đầu tiên màu 0

    // Tô màu lần lượt các đỉnh còn lại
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

    // Gom theo màu để in ra
    map<int, vector<char>> byColor;
    for (int i = 0; i < V; ++i)
        byColor[color[i]].push_back('A' + i);

    cout << "=== KET QUA TO MAU DO THI ===\n";
    for (auto &p : byColor) {
        cout << "Mau " << p.first + 1 << ": ";
        for (char ch : p.second) cout << ch << ' ';
        cout << '\n';
    }

    int maxColor = *max_element(color.begin(), color.end());
    cout << "Tong so mau can thiet: " << (maxColor + 1) << endl;

    return 0;
}
