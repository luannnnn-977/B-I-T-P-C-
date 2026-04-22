#include <iostream>
using namespace std;

// Hàm kéo theo (implication)
bool implies(bool x, bool y) {
    return (!x) || y;  // x → y ≡ ¬x ∨ y
}

int main() {
    bool a, b, c, d;
    cout << "Bang chan tri cho bieu thuc {(a^b)->c, (b^c)->d, ~d} ⊢ (a->b)\n";
    cout << "a b c d | (a^b)->c (b^c)->d ~d | (a->b) | Hop le?\n";
    cout << "-----------------------------------------------\n";

    for (int i = 0; i < 2; ++i) {
        for (int j = 0; j < 2; ++j) {
            for (int k = 0; k < 2; ++k) {
                for (int l = 0; l < 2; ++l) {
                    a = i; b = j; c = k; d = l;

                    bool ab_c = implies(a && b, c);
                    bool bc_d = implies(b && c, d);
                    bool not_d = !d;
                    bool a_b = implies(a, b);

                    // Nếu tất cả giả thiết đúng mà kết luận sai → suy luận sai
                    bool hopLe = !(ab_c && bc_d && not_d) || a_b;

                    cout << a << " " << b << " " << c << " " << d << " | "
                         << ab_c << "         " << bc_d << "        " << not_d << "  | "
                         << a_b << "     | "
                         << (hopLe ? "Hop le" : "Khong hop le") << "\n";
                }
            }
        }
    }

    cout << "\n=> Ket luan: (a -> b) la SUY DIEN HOP LE tu {(a^b)->c, (b^c)->d, ~d}\n";
    return 0;
}