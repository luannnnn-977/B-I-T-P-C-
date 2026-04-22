#include <iostream>
#include <vector>
#include <limits>
#include <algorithm>

using namespace std;

const int INF = 1e9;

// Hàm gọi GTS1 để tìm hành trình xuất phát từ thành phố vk
pair<vector<int>, int> GTS1(int start, int n, vector<vector<int>>& cost) {
    vector<int> path;
    vector<bool> visited(n + 1, false);
    int totalCost = 0;
    
    int current = start;
    path.push_back(current);
    visited[current] = true;
    
    // Duyệt qua n-1 thành phố còn lại
    for (int step = 1; step < n; step++) {
        int next = -1;
        int minCost = INF;
        
        // Tìm thành phố chưa thăm có chi phí nhỏ nhất
        for (int j = 1; j <= n; j++) {
            if (!visited[j] && cost[current][j] < minCost) {
                minCost = cost[current][j];
                next = j;
            }
        }
        
        if (next != -1) {
            path.push_back(next);
            visited[next] = true;
            totalCost += minCost;
            current = next;
        }
    }
    
    // Quay về thành phố xuất phát
    path.push_back(start);
    totalCost += cost[current][start];
    
    return {path, totalCost};
}

// Thuật toán GTS2
pair<vector<int>, int> GTS2(int n, int p, vector<vector<int>>& cost, vector<int>& startCities) {
    // Bước 1: Khởi tạo
    int minCost = INF;
    vector<int> bestPath;
    int k = 0;
    
    // Bước 2: Duyệt qua các thành phố xuất phát
    while (k < p) {
        // Bước 3: Tăng k
        k = k + 1;
        
        // Gọi GTS1 với thành phố xuất phát là startCities[k-1]
        auto [currentPath, currentCost] = GTS1(startCities[k - 1], n, cost);
        
        cout << "\nBuoc 2: Do k=" << k-1 << " <p -> Buoc 3" << endl;
        cout << "    Buoc 3: k=" << k << endl;
        cout << "        Goi GTS1(" << startCities[k-1] << ")" << endl;
        cout << "            T" << k << " = ";
        for (int i = 0; i < currentPath.size(); i++) {
            cout << currentPath[i];
            if (i < currentPath.size() - 1) cout << "->";
        }
        cout << endl;
        
        // Tính tổng chi phí
        cout << "            C" << k << "=";
        for (int i = 0; i < currentPath.size() - 1; i++) {
            cout << cost[currentPath[i]][currentPath[i+1]];
            if (i < currentPath.size() - 2) cout << "+";
        }
        cout << "=" << currentCost << endl;
        
        // Bước 4: Cập nhật nếu tìm được hành trình tốt hơn
        if (currentCost < minCost) {
            minCost = currentCost;
            bestPath = currentPath;
            cout << "        Buoc 4: do C" << k << "<cost => cost=" << minCost 
                 << "; best=T" << k << ";" << endl;
        } else {
            cout << "        Buoc 4: do C" << k << ">cost => cost=" << minCost 
                 << "; best=T2;" << endl;
        }
    }
    // Bước 5: Quay lại bước 2 (đã xử lý trong vòng lặp)
    cout << "\nBuoc2: do k=" << p << " = p -> dung" << endl;
    
    return {bestPath, minCost};
}

int main() {
    // Số thành phố
    int n = 6;
    
    // Ma trận chi phí (theo đề bài)
    vector<vector<int>> cost = {
        {0, 0, 0, 0, 0, 0, 0},      // Hàng 0 không dùng
        {0, INF, 20, 42, 30, 6, 25},   // Thành phố 1
        {0, 12, INF, 16, 7, 33, 19},   // Thành phố 2
        {0, 23, 5, INF, 28, 14, 9},    // Thành phố 3
        {0, 12, 9, 24, INF, 31, 15},   // Thành phố 4
        {0, 14, 7, 21, 15, INF, 45},   // Thành phố 5
        {0, 36, 15, 16, 5, 205, INF}   // Thành phố 6
    };
    
    // Số thành phố xuất phát và danh sách thành phố xuất phát
    int p = 4;
    vector<int> startCities = {1, 2, 4, 6}; // v1=1, v2=2, v3=4, v4=6
    
    cout << "Bai 1: Tinh chi phi hanh trinh tot nhat: (Thuat toan GTS2)" << endl;
    cout << "\nVoi so thanh pho xuat phat p = " << p 
         << ", v1=" << startCities[0] 
         << ", v2=" << startCities[1] 
         << ", v3=" << startCities[2] 
         << ", v4=" << startCities[3] << "." << endl;
    
    cout << "\nGiai:" << endl;
    cout << "Buoc 1: cost=∞;" << endl;
    cout << "        Best={};" << endl;
    cout << "        k=0;" << endl;
    
    // Gọi thuật toán GTS2
    auto [bestPath, minCost] = GTS2(n, p, cost, startCities);
    
    // In kết quả
    cout << "\n\nKet luan: Hanh trinh tot nhat T4: ";
    for (int i = 0; i < bestPath.size(); i++) {
        cout << bestPath[i];
        if (i < bestPath.size() - 1) cout << "-";
    }
    cout << " voi chi phi " << minCost << "." << endl;
    
    return 0;
}
