#include <iostream>
#include <vector>
#include <queue>
#include <set>
#include <algorithm>
#include <string>
using namespace std;

// Cấu trúc trạng thái của bài toán
struct State {
    vector<vector<int>> towers;  // 3 cột A, B, C
    int g;  // chi phí từ start
    int h;  // heuristic
    int f;  // f = g + h
    vector<string> moves;  // lưu các bước di chuyển
    
    State() {
        towers.resize(3);
        g = 0;
        h = 0;
        f = 0;
    }
    
    // Tính heuristic: số đĩa không ở đúng vị trí đích
    int calculateHeuristic(int targetCol) {
        int count = 0;
        for (int i = 0; i < 3; i++) {
            if (i != targetCol) {
                count += towers[i].size();
            }
        }
        return count;
    }
    
    // Chuyển trạng thái thành string để so sánh
    string toString() const {
        string s = "";
        for (int i = 0; i < 3; i++) {
            s += "[";
            for (int j = 0; j < towers[i].size(); j++) {
                s += to_string(towers[i][j]);
                if (j < towers[i].size() - 1) s += ",";
            }
            s += "]";
        }
        return s;
    }
    
    bool operator>(const State& other) const {
        if (f != other.f) return f > other.f;
        if (h != other.h) return h > other.h;
        return g > other.g;
    }
};

// Hiển thị trạng thái
void printState(const State& s) {
    cout << "   ";
    for (char c = 'A'; c <= 'C'; c++) {
        cout << c << "     ";
    }
    cout << endl;
    
    // Tìm chiều cao tối đa
    int maxHeight = 0;
    for (int i = 0; i < 3; i++) {
        maxHeight = max(maxHeight, (int)s.towers[i].size());
    }
    
    // In từ trên xuống
    for (int level = maxHeight - 1; level >= 0; level--) {
        cout << "  ";
        for (int col = 0; col < 3; col++) {
            if (level < s.towers[col].size()) {
                int disk = s.towers[col][level];
                // In đĩa với độ rộng tương ứng
                for (int i = 0; i < disk; i++) cout << "=";
                cout << "|";
                for (int i = 0; i < disk; i++) cout << "=";
                cout << " ";
            } else {
                cout << "  |   ";
            }
        }
        cout << endl;
    }
    cout << " ------+-----+------" << endl;
}

// Kiểm tra có thể di chuyển từ cột from sang cột to không
bool canMove(const State& s, int from, int to) {
    if (s.towers[from].empty()) return false;
    if (s.towers[to].empty()) return true;
    return s.towers[from].back() < s.towers[to].back();
}

// Thực hiện di chuyển
State makeMove(const State& s, int from, int to) {
    State newState = s;
    int disk = newState.towers[from].back();
    newState.towers[from].pop_back();
    newState.towers[to].push_back(disk);
    newState.g = s.g + 1;
    
    char fromCol = 'A' + from;
    char toCol = 'A' + to;
    string move = "Di chuyen dia ";
    move += to_string(disk);
    move += " tu ";
    move += fromCol;
    move += " sang ";
    move += toCol;
    
    newState.moves = s.moves;
    newState.moves.push_back(move);
    
    return newState;
}

// Thuật toán A* cho Tháp Hà Nội
void solveHanoiAKT(int n, int startCol, int targetCol) {
    cout << "=======================================================\n";
    cout << "  BAI TOAN THAP HA NOI - THUAT TOAN AKT (A*)\n";
    cout << "=======================================================\n\n";
    cout << "So dia: " << n << endl;
    cout << "Cot bat dau: " << (char)('A' + startCol) << endl;
    cout << "Cot dich: " << (char)('A' + targetCol) << endl << endl;
    
    // Khởi tạo trạng thái ban đầu
    State initial;
    for (int i = n; i >= 1; i--) {
        initial.towers[startCol].push_back(i);
    }
    initial.h = initial.calculateHeuristic(targetCol);
    initial.f = initial.g + initial.h;
    
    cout << "Trang thai ban dau:\n";
    printState(initial);
    cout << "g=" << initial.g << ", h=" << initial.h << ", f=" << initial.f << "\n\n";
    
    // Priority queue và visited set
    priority_queue<State, vector<State>, greater<State>> pq;
    set<string> visited;
    
    pq.push(initial);
    visited.insert(initial.toString());
    
    int step = 0;
    bool found = false;
    
    cout << "Qua trinh tim kiem:\n";
    cout << "--------------------\n\n";
    
    while (!pq.empty()) {
        State current = pq.top();
        pq.pop();
        
        // Kiểm tra đích
        if (current.towers[targetCol].size() == n) {
            cout << "=======================================================\n";
            cout << "  DA TIM THAY GIAI PHAP!\n";
            cout << "=======================================================\n\n";
            
            cout << "Trang thai dich:\n";
            printState(current);
            cout << "g=" << current.g << ", h=" << current.h << ", f=" << current.f << " (dich)\n\n";
            
            cout << "Cac buoc di chuyen:\n";
            cout << "-------------------\n";
            for (int i = 0; i < current.moves.size(); i++) {
                cout << "Buoc " << (i + 1) << ": " << current.moves[i] << endl;
            }
            
            cout << "\nTong so buoc: " << current.g << endl;
            found = true;
            break;
        }
        
        // Mở rộng các trạng thái kế tiếp
        for (int from = 0; from < 3; from++) {
            for (int to = 0; to < 3; to++) {
                if (from != to && canMove(current, from, to)) {
                    State newState = makeMove(current, from, to);
                    newState.h = newState.calculateHeuristic(targetCol);
                    newState.f = newState.g + newState.h;
                    
                    string stateStr = newState.toString();
                    if (visited.find(stateStr) == visited.end()) {
                        visited.insert(stateStr);
                        pq.push(newState);
                        
                        // In các trạng thái có f nhỏ (các nút được chọn)
                        if (newState.f <= n + 2) {
                            step++;
                            cout << "Buoc " << step << ":\n";
                            printState(newState);
                            cout << "g=" << newState.g << ", h=" << newState.h << ", f=" << newState.f;
                            if (newState.f == current.f + 1 || newState.h < current.h) {
                                cout << " (min)";
                            }
                            cout << "\n\n";
                        }
                    }
                }
            }
        }
    }
    
    if (!found) {
        cout << "Khong tim thay giai phap!\n";
    }
}

int main() {
    int n = 3;  // số đĩa
    int startCol = 0;  // cột A (0)
    int targetCol = 2;  // cột C (2)
    
    solveHanoiAKT(n, startCol, targetCol);
    
    return 0;
}
