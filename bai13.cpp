#include <iostream>
#include <vector>
#include <string>
#include <map>
#include <set>
#include <iomanip>
using namespace std;

// Cac bien trong bai toan
vector<string> variables = {"alpha", "beta", "gamma", "a", "b", "c", "S", "hc", "p"};

// Bang kich hoat - Luu trang thai kich hoat cua cac rule
struct ActivationTable {
    map<string, vector<int>> table;  // variable -> [R1, R2, R3, R4, R5, R6]
    
    void init() {
        // Khoi tao bang kich hoat ban dau
        table["alpha"] = {-1, 0, 0, -1, -1, 0};
        table["beta"] = {-1, 0, 0, 0, -1, -1};
        table["gamma"] = {-1, 0, 0, 0, 0, -1};
        table["a"] = {0, -1, 0, 0, -1, 0};
        table["b"] = {0, -1, 0, -1, -1, -1};
        table["c"] = {0, -1, -1, -1, 0, -1};
        table["S"] = {0, 0, -1, 0, 0, 0};
        table["hc"] = {0, 0, -1, -1, 0, 0};
        table["p"] = {0, -1, 0, 0, 0, 0};
    }
    
    void print() {
        cout << "     | (1) | (2) | (3) | (4) | (5) | (6) |" << endl;
        cout << string(50, '-') << endl;
        
        for (auto& var : variables) {
            cout << setw(5) << left << var << "|";
            for (int val : table[var]) {
                cout << setw(5) << right << val << "|";
            }
            cout << endl;
        }
    }
    
    // Kiem tra xem rule co kich hoat duoc khong
    bool canActivate(int rule) {
        // R1: alpha + beta + gamma - pi = 0
        if (rule == 1) {
            return (table["alpha"][0] == 1 && table["beta"][0] == 1 && table["gamma"][0] == 0);
        }
        // R2: a + b + c - p = 0
        else if (rule == 2) {
            return (table["a"][1] == 1 && table["b"][1] == 1 && table["c"][1] == 1 && table["p"][1] == 0);
        }
        // R3: S - 1/2*hc*c = 0
        else if (rule == 3) {
            return (table["hc"][2] == 1 && table["c"][2] == 1 && table["S"][2] == 0);
        }
        // R4: hc - b*sin(alpha) = 0
        else if (rule == 4) {
            return (table["b"][3] == 1 && table["alpha"][3] == 1 && table["hc"][3] == 0);
        }
        // R5: a/sin(alpha) = b/sin(beta)
        else if (rule == 5) {
            return (table["a"][4] == 1 && table["alpha"][4] == 1 && table["b"][4] == 1 && table["beta"][4] == 0);
        }
        // R6: b/sin(beta) = c/sin(gamma)
        else if (rule == 6) {
            return (table["b"][5] == 1 && table["beta"][5] == 1 && table["c"][5] == 0 && table["gamma"][5] == 1);
        }
        return false;
    }
    
    // Kich hoat rule - cap nhat cac bien ket qua
    void activateRule(int rule) {
        if (rule == 1) {
            table["gamma"][0] = 1;
            cout << "  -> Kich hoat R1: Tinh duoc gamma" << endl;
        }
        else if (rule == 2) {
            table["p"][1] = 1;
            cout << "  -> Kich hoat R2: Tinh duoc p" << endl;
        }
        else if (rule == 3) {
            table["S"][2] = 1;
            cout << "  -> Kich hoat R3: Tinh duoc S" << endl;
        }
        else if (rule == 4) {
            table["hc"][3] = 1;
            cout << "  -> Kich hoat R4: Tinh duoc hc" << endl;
        }
        else if (rule == 5) {
            table["beta"][4] = 1;
            cout << "  -> Kich hoat R5: Tinh duoc beta" << endl;
        }
        else if (rule == 6) {
            table["c"][5] = 1;
            cout << "  -> Kich hoat R6: Tinh duoc c" << endl;
        }
        
        // Sau khi kich hoat, danh dau rule da dung
        for (auto& var : variables) {
            if (table[var][rule-1] == -1) {
                table[var][rule-1] = 0;
            }
        }
    }
};

// Ham thuc hien co che suy dien
void inferenceEngine(set<string> knownVars) {
    ActivationTable actTable;
    actTable.init();
    
    cout << "\n=== BANG KICH HOAT BAN DAU ===" << endl;
    actTable.print();
    
    // Danh dau cac bien da biet
    cout << "\n=== CAC BIEN DA BIET ===" << endl;
    for (auto& var : knownVars) {
        cout << "- " << var << endl;
        // Cap nhat bang kich hoat
        for (int i = 0; i < 6; i++) {
            if (actTable.table[var][i] == -1) {
                actTable.table[var][i] = 1;
            }
        }
    }
    
    cout << "\n=== BANG KICH HOAT SAU KHI CAP NHAT BIEN DA BIET ===" << endl;
    actTable.print();
    
    // Bat dau qua trinh suy dien
    cout << "\n=== QUA TRINH SUY DIEN ===" << endl;
    
    int iteration = 1;
    bool changed = true;
    
    while (changed) {
        changed = false;
        cout << "\n--- Vong lap " << iteration << " ---" << endl;
        
        // Kiem tra cac rule co the kich hoat
        for (int rule = 1; rule <= 6; rule++) {
            if (actTable.canActivate(rule)) {
                cout << "Kiem tra R" << rule << ": CO THE KICH HOAT" << endl;
                actTable.activateRule(rule);
                changed = true;
                
                cout << "\nBang kich hoat sau khi kich hoat R" << rule << ":" << endl;
                actTable.print();
            }
        }
        
        if (!changed) {
            cout << "Khong co rule nao co the kich hoat them." << endl;
        }
        
        iteration++;
    }
    
    // Ket qua
    cout << "\n=== KET QUA ===" << endl;
    cout << "Cac bien da duoc tinh:" << endl;
    for (auto& var : variables) {
        bool computed = false;
        for (int i = 0; i < 6; i++) {
            if (actTable.table[var][i] == 1) {
                computed = true;
                break;
            }
        }
        if (computed && knownVars.find(var) == knownVars.end()) {
            cout << "- " << var << endl;
        }
    }
}

int main() {
    cout << "========================================" << endl;
    cout << "   BAI TOAN TAM GIAC - CO CHE SUY DIEN" << endl;
    cout << "========================================" << endl;
    
    cout << "\nCac rule trong co so kien thuc:" << endl;
    cout << "R1: alpha + beta + gamma - pi = 0" << endl;
    cout << "R2: a + b + c - p = 0" << endl;
    cout << "R3: S - 1/2*hc*c = 0" << endl;
    cout << "R4: hc - b*sin(alpha) = 0" << endl;
    cout << "R5: a/sin(alpha) = b/sin(beta)" << endl;
    cout << "R6: b/sin(beta) = c/sin(gamma)" << endl;
    
    cout << "\n\nQuy uoc trong bang kich hoat:" << endl;
    cout << " -1: Bien can thiet de kich hoat rule" << endl;
    cout << "  0: Bien khong lien quan hoac da duoc tinh" << endl;
    cout << "  1: Bien da biet hoac vua tinh duoc" << endl;
    
    // Bai toan: Cho biet alpha, beta, c
    cout << "\n========================================" << endl;
    cout << "BAI TOAN: Cho biet alpha, beta, c" << endl;
    cout << "Tim: gamma, a, b, S, hc, p" << endl;
    cout << "========================================" << endl;
    
    set<string> known = {"alpha", "beta", "c"};
    inferenceEngine(known);
    
    return 0;
}