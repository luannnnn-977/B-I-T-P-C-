#include <iostream>
#include <iomanip>
using namespace std;

class CTime {
private:
    int gio, phut, giay;

    void chuanHoa() {
        // Chuyển đổi khi giây >= 60 hoặc âm
        while (giay >= 60) {
            giay -= 60;
            phut++;
        }
        while (giay < 0) {
            giay += 60;
            phut--;
        }

        // Chuyển đổi phút
        while (phut >= 60) {
            phut -= 60;
            gio++;
        }
        while (phut < 0) {
            phut += 60;
            gio--;
        }

        // Giờ quay vòng 24h
        while (gio >= 24) gio -= 24;
        while (gio < 0) gio += 24;
    }

public:
    // Constructor
    CTime(int g = 0, int p = 0, int s = 0) {
        gio = g; phut = p; giay = s;
        chuanHoa();
    }

    // Nhập
    void nhap() {
        cout << "Nhap gio: "; cin >> gio;
        cout << "Nhap phut: "; cin >> phut;
        cout << "Nhap giay: "; cin >> giay;
        chuanHoa();
    }

    // Xuất
    void xuat() {
        cout << setfill('0') << setw(2) << gio << ":"
             << setfill('0') << setw(2) << phut << ":"
             << setfill('0') << setw(2) << giay;
    }

    // Cộng giây
    void cong(int s) {
        giay += s;
        chuanHoa();
    }

    // Trừ giây
    void tru(int s) {
        giay -= s;
        chuanHoa();
    }

    // Tăng 1 giây
    void tang() {
        giay++;
        chuanHoa();
    }

    // Giảm 1 giây
    void giam() {
        giay--;
        chuanHoa();
    }

    // Hiệu 2 thời điểm (đơn vị giây)
    int hieu(CTime t) {
        int tong1 = gio * 3600 + phut * 60 + giay;
        int tong2 = t.gio * 3600 + t.phut * 60 + t.giay;
        return tong1 - tong2;
    }
};

int main() {
    CTime t1, t2;
    cout << "Nhap thoi diem thu nhat:\n";
    t1.nhap();

    int n;
    cout << "Nhap so giay can cong/tru: ";
    cin >> n;

    cout << "\nBan dau: "; t1.xuat(); cout << endl;

    t1.cong(n);
    cout << "Sau khi cong " << n << " giay: "; t1.xuat(); cout << endl;

    t1.tru(n);
    cout << "Sau khi tru " << n << " giay: "; t1.xuat(); cout << endl;

    t1.tang();
    cout << "Sau khi tang 1 giay: "; t1.xuat(); cout << endl;

    t1.giam();
    cout << "Sau khi giam 1 giay: "; t1.xuat(); cout << endl;

    cout << "\nNhap thoi diem thu hai:\n";
    t2.nhap();

    int khoangCach = t1.hieu(t2);
    cout << "Khoang cach giua 2 thoi diem (giay): " << khoangCach << endl;

    return 0;
}
