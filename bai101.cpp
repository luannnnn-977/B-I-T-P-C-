#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
using namespace std;

// Cấu trúc dữ liệu cho mỗi người
struct Person {
    int id;
    string dang;
    string gioi;
    string chau;
};

// Hàm trả về vector đặc trưng cho Dáng
vector<double> V_Dang(const string& dang) {
    if (dang == "To") return {0.5, 0.5};
    if (dang == "Nho") return {0.5, 0.5};
    return {0, 0};
}

// Hàm trả về vector đặc trưng cho Giới
vector<double> V_Gioi(const string& gioi) {
    if (gioi == "Nam") return {1, 0};
    if (gioi == "Nu") return {0, 1};
    return {0, 0};
}

// Hàm in vector dạng cột
void printVector(const vector<double>& v) {
    cout << "(" << endl;
    for (double val : v) {
        cout << "  " << fixed << setprecision(1) << val << endl;
    }
    cout << ")";
}

// Hàm in dữ liệu
void printData(const vector<Person>& ds) {
    cout << left << setw(10) << "Nguoi"
         << setw(10) << "Dang"
         << setw(10) << "Gioi_tinh"
         << "Thuoc_chau" << endl;
    cout << string(40, '-') << endl;

    for (const auto& p : ds) {
        cout << left << setw(10) << p.id
             << setw(10) << p.dang
             << setw(10) << p.gioi
             << p.chau << endl;
    }
}

int main() {
    // ======= BẢNG DỮ LIỆU =======
    vector<Person> ds = {
        {1, "To", "Nam", "Chau_A"},
        {3, "Nho", "Nam", "Chau_A"},
        {5, "Nho", "Nu", "Chau_Au"},
        {8, "To", "Nu", "Chau_Au"}
    };

    cout << "===== BANG DU LIEU =====" << endl;
    printData(ds);
    cout << endl;

    // ======= VECTOR ĐẶC TRƯNG =======
    cout << "===== VECTOR DAC TRUNG =====" << endl;
    for (auto& p : ds) {
        cout << "\nNguoi " << p.id << " (" << p.dang << ", " << p.gioi << ", " << p.chau << "):\n";
        cout << "V(Dang = " << p.dang << ") = ";
        printVector(V_Dang(p.dang));
        cout << endl;
        cout << "V(Gioi = " << p.gioi << ") = ";
        printVector(V_Gioi(p.gioi));
        cout << endl;
    }

    // ======= CÂY QUYẾT ĐỊNH =======
    cout << "\n===== CAY QUYET DINH =====" << endl;
    cout << "ChieuCao\n";
    cout << "├── Cao: (A1)\n";
    cout << "├── Thap: (A2)\n";
    cout << "└── Trung binh → Gioi\n";
    cout << "      ├── Nam: (A2)\n";
    cout << "      └── Nu : (A1)\n";

    cout << "\n=> Chon 'Gioi' (co 2 vector don vi):" << endl;
    cout << "   V(Gioi = Nam) = (1, 0)\n";
    cout << "   V(Gioi = Nu ) = (0, 1)\n";

    return 0;
}