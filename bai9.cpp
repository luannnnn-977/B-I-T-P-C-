#include <iostream>
#include <vector>
#include <string>
#include <set>
#include <algorithm>
#include <sstream>
using namespace std;

// Cấu trúc biểu diễn một mệnh đề (clause)
class Clause {
public:
    set<string> literals;  // Sử dụng set để tự động loại bỏ trùng lặp
    
    Clause() {}
    
    // Constructor từ initializer list
    Clause(initializer_list<string> lits) {
        for (const string& lit : lits) {
            literals.insert(lit);
        }
    }
    
    // Thêm literal
    void addLiteral(const string& lit) {
        literals.insert(lit);
    }
    
    // Kiểm tra mệnh đề rỗng
    bool isEmpty() const {
        return literals.empty();
    }
    
    // Kiểm tra có chứa literal không
    bool contains(const string& lit) const {
        return literals.find(lit) != literals.end();
    }
    
    // Chuyển sang string để so sánh và hiển thị
    string toString() const {
        if (literals.empty()) {
            return "[]";
        }
        
        vector<string> sorted(literals.begin(), literals.end());
        sort(sorted.begin(), sorted.end());
        
        string s = "{";
        for (size_t i = 0; i < sorted.size(); i++) {
            s += sorted[i];
            if (i < sorted.size() - 1) s += ", ";
        }
        s += "}";
        return s;
    }
    
    // In mệnh đề
    void print() const {
        cout << toString();
    }
    
    // So sánh hai mệnh đề
    bool operator==(const Clause& other) const {
        return literals == other.literals;
    }
    
    bool operator<(const Clause& other) const {
        return toString() < other.toString();
    }
};

// Phủ định của literal
string negateLiteral(const string& lit) {
    if (lit.length() > 0 && lit[0] == '~') {
        return lit.substr(1);
    }
    return "~" + lit;
}

// Kiểm tra hai literal có đối nghịch không
bool isComplement(const string& lit1, const string& lit2) {
    return negateLiteral(lit1) == lit2;
}

// Hợp giải hai mệnh đề
Clause resolveClauses(const Clause& c1, const Clause& c2, string& resolvedLit) {
    Clause result;
    resolvedLit = "";
    
    // Tìm cặp literal đối nghịch
    for (const string& lit1 : c1.literals) {
        for (const string& lit2 : c2.literals) {
            if (isComplement(lit1, lit2)) {
                resolvedLit = lit1;
                
                // Tạo mệnh đề mới: thêm tất cả literal trừ cặp đối nghịch
                for (const string& l : c1.literals) {
                    if (l != lit1) {
                        result.addLiteral(l);
                    }
                }
                
                for (const string& l : c2.literals) {
                    if (l != lit2) {
                        result.addLiteral(l);
                    }
                }
                
                // Kiểm tra và loại bỏ các cặp đối nghịch trong kết quả
                set<string> toRemove;
                for (const string& l1 : result.literals) {
                    for (const string& l2 : result.literals) {
                        if (l1 != l2 && isComplement(l1, l2)) {
                            toRemove.insert(l1);
                            toRemove.insert(l2);
                        }
                    }
                }
                
                for (const string& l : toRemove) {
                    result.literals.erase(l);
                }
                
                return result;
            }
        }
    }
    
    return result;  // Trả về mệnh đề rỗng nếu không hợp giải được
}

// Thuật toán Robinson
bool robinson(vector<Clause>& clauses, const string& problemName) {
    cout << "\n================================================================\n";
    cout << "  " << problemName << "\n";
    cout << "================================================================\n\n";
    
    // In tập mệnh đề ban đầu
    cout << "TAP MENH DE BAN DAU:\n";
    cout << "--------------------\n";
    for (size_t i = 0; i < clauses.size(); i++) {
        cout << "(" << (i + 1) << ") ";
        clauses[i].print();
        cout << endl;
    }
    cout << endl;
    
    set<string> clauseStrings;
    for (const auto& c : clauses) {
        clauseStrings.insert(c.toString());
    }
    
    int step = 1;
    vector<Clause> allClauses = clauses;
    
    cout << "QUA TRINH HOP GIAI:\n";
    cout << "--------------------\n\n";
    
    // Lặp cho đến khi tìm được mệnh đề rỗng hoặc không tạo được mệnh đề mới
    bool foundNew = true;
    while (foundNew) {
        foundNew = false;
        vector<Clause> newClauses;
        
        // Thử hợp giải mọi cặp mệnh đề
        for (size_t i = 0; i < allClauses.size(); i++) {
            for (size_t j = i + 1; j < allClauses.size(); j++) {
                string resolvedLit;
                Clause resolvent = resolveClauses(allClauses[i], allClauses[j], resolvedLit);
                
                // Nếu hợp giải được (có literal đối nghịch)
                if (!resolvedLit.empty()) {
                    string resStr = resolvent.toString();
                    
                    // Nếu chưa có mệnh đề này
                    if (clauseStrings.find(resStr) == clauseStrings.end()) {
                        cout << "Buoc " << step++ << ": Hop giai (" << (i + 1) << ") va (" << (j + 1) << ")\n";
                        cout << "  (" << (i + 1) << ") ";
                        allClauses[i].print();
                        cout << endl;
                        cout << "  (" << (j + 1) << ") ";
                        allClauses[j].print();
                        cout << endl;
                        cout << "  => ";
                        resolvent.print();
                        
                        // Kiểm tra mệnh đề rỗng
                        if (resolvent.isEmpty()) {
                            cout << "  <- MENH DE RONG!\n";
                            cout << "\n================================================================\n";
                            cout << "  TIM THAY MENH DE RONG []\n";
                            cout << "  => CHUNG MINH THANH CONG!\n";
                            cout << "================================================================\n\n";
                            return true;
                        }
                        
                        cout << endl << endl;
                        
                        newClauses.push_back(resolvent);
                        clauseStrings.insert(resStr);
                        foundNew = true;
                    }
                }
            }
        }
        
        // Thêm các mệnh đề mới vào tập
        for (const auto& c : newClauses) {
            allClauses.push_back(c);
        }
    }
    
    cout << "================================================================\n";
    cout << "  KHONG TIM THAY MENH DE RONG\n";
    cout << "  => KHONG THE CHUNG MINH!\n";
    cout << "================================================================\n\n";
    
    return false;
}

// Chuyển công thức logic sang dạng CNF (Conjunctive Normal Form)
void solveProblemA() {
    cout << "\n\n";
    cout << "****************************************************************\n";
    cout << "*                                                              *\n";
    cout << "*         THUAT TOAN ROBINSON - MENH DE DOI NGAU P & ~P        *\n";
    cout << "*                                                              *\n";
    cout << "****************************************************************\n";
    
    // Cho {p→q, q→r, r→s, p}. Hỏi p∧s ?
    
    cout << "\n\nBAI TOAN: Cho {p→q, q→r, r→s, p}. Hoi p∧s ?\n\n";
    
    cout << "BIEN DOI:\n";
    cout << "---------\n";
    cout << "1. Chuyen sang dang CNF:\n";
    cout << "   - p→q ≡ ~p ∨ q    => {~p, q}\n";
    cout << "   - q→r ≡ ~q ∨ r    => {~q, r}\n";
    cout << "   - r→s ≡ ~r ∨ s    => {~r, s}\n";
    cout << "   - p               => {p}\n\n";
    
    cout << "2. Phu dinh ket luan p∧s:\n";
    cout << "   - ~(p∧s) ≡ ~p ∨ ~s\n";
    cout << "   - Them vao tap: {~p}, {~s}\n\n";
    
    vector<Clause> clauses;
    clauses.push_back(Clause({"~p", "q"}));    // p→q
    clauses.push_back(Clause({"~q", "r"}));    // q→r
    clauses.push_back(Clause({"~r", "s"}));    // r→s
    clauses.push_back(Clause({"p"}));          // p
    clauses.push_back(Clause({"~p"}));         // phủ định p∧s: ~p
    clauses.push_back(Clause({"~s"}));         // phủ định p∧s: ~s
    
    bool result = robinson(clauses, "Chung minh: p∧s");
    
    if (result) {
        cout << "KET LUAN: p∧s la DUNG (chung minh bang phan chung).\n";
        cout << "         => Neu co p thi co s.\n\n";
    } else {
        cout << "KET LUAN: Khong the ket luan p∧s.\n\n";
}
}
int main() {
    cout << "################################################################\n";
    cout << "#                                                              #\n";
    cout << "#              THUAT TOAN ROBINSON (Resolution)                #\n";
    cout << "#                   Suy luan logic menh de                     #\n";
    cout << "#                                                              #\n";
    cout << "################################################################\n";
    
    solveProblemA();
    
    cout << "\n################################################################\n";
    cout << "#                    KET THUC CHUONG TRINH                     #\n";
    cout << "################################################################\n\n";
    
    return 0;
}
