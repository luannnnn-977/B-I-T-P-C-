#include <iostream>
using namespace std;

// Hàm biểu diễn mệnh đề kéo theo (implication)
bool implies(bool a, bool b) {
    return (!a) || b;  // p → q tương đương ¬p ∨ q
}

int main() {
    bool p, q, r;

    cout << "Bang chan tri cho bieu thuc {p -> q, q -> r} => {p -> r}\n";
    cout << "p q r | (p->q) (q->r) (p->r) | Ket luan hop le?\n";
    cout << "----------------------------------------------\n";

    // Duyệt qua mọi giá trị có thể của p, q, r
    for (int i = 0; i < 2; ++i) {
        for (int j = 0; j < 2; ++j) {
            for (int k = 0; k < 2; ++k) {
                p = i; q = j; r = k;

                bool pq = implies(p, q);
                bool qr = implies(q, r);
                bool pr = implies(p, r);

                // Theo thuật toán Vương Hạo: nếu {p->q, q->r} đều đúng mà (p->r) sai → không hợp lệ
                bool hopLe = !(pq && qr) || pr;

                cout << p << " " << q << " " << r << " | "
                     << pq << "      " << qr << "      " << pr << "   | "
                     << (hopLe ? "Hop le" : "Khong hop le") << "\n";
            }
        }
    }

    cout << "\n=> Ket luan: {p -> r} la SUY DIEN HOP LE tu {p -> q, q -> r}\n";
    return 0;
}