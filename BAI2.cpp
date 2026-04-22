#include <iostream>
#include <vector>
#include <map>
#include <algorithm>
using namespace std;

const int V = 9; // 9 cuộc meeting: a,b,c,d,e,f,g,h,i

int main() {
    // Danh sách các cặp meeting KHÔNG được tổ chức cùng buổi
    vector<pair<int,int>> edges = {
        {0,4}, // a-e
        {1,2}, // b-c
        {2,3}, // c-d
        {4,3}, // e-d
        {0,1}, // a-b
        {0,3}, // a-d
        {0,7}, // a-h
        {0,8}, // a-i
        {3,8}, // d-i
        {5,7}, // f-h
        {5,6}, // f-g
        {6,7}  // g-h
    };

    // Tạo ma trận kề
    vector<vector<int>> adj(V, vector<int>(V, 0));
    for (size_t i = 0; i < edges.size(); ++i) {
        int u = edges[i].first;
        int v = edges[i].second;
        adj[u][v] = 1;
        adj[v][u] = 1;
    }

    // Màu của từng cuộc meeting
    vector<int> color(V, -1);
    color[0] = 0; // gán màu đầu tiên cho a

    // Tô màu lần lượt từng đỉnh
    for (int u = 1; u < V; ++u) {
        vector<bool> used(V, false);

        // Đánh dấu màu của các đỉnh kề đã được tô
        for (int v = 0; v < V; ++v) {
            if (adj[u][v] && color[v] != -1)
                used[color[v]] = true;
        }

        // Chọn màu nhỏ nhất chưa dùng
        int c;
        for (c = 0; c < V; ++c) {
            if (!used[c]) break;
        }
        color[u] = c;
    }

    // Gom các đỉnh theo màu để in ra buổi
    map<int, vector<char>> byColor;
    for (int i = 0; i < V; ++i) {
        byColor[color[i]].push_back('a' + i);
    }

    cout << "=== KET QUA TO CHUC CAC BUOI MEETING ===\n";
    for (auto &p : byColor) {
        cout << "Buoi " << p.first + 1 << ": ";
        for (size_t j = 0; j < p.second.size(); ++j) {
            cout << p.second[j];
            if (j + 1 < p.second.size()) cout << ", ";
        }
        cout << endl;
    }

    int maxColor = *max_element(color.begin(), color.end());
    cout << "Tong so buoi can thiet: " << (maxColor + 1) << endl;

    return 0;
}
