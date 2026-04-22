#include <iostream>
using namespace std;

class CDate {
private:
    int ngay, thang, nam;

    bool laNamNhuan(int y) {
        return (y % 400 == 0) || (y % 4 == 0 && y % 100 != 0);
    }

    int soNgayTrongThang(int m, int y) {
        static int ngayThang[12] = {31,28,31,30,31,30,31,31,30,31,30,31};
        if (m == 2 && laNamNhuan(y)) return 29;
        return ngayThang[m - 1];
    }

    void chuanHoa() {
        while (ngay > soNgayTrongThang(thang, nam)) {
            ngay -= soNgayTrongThang(thang, nam);
            thang++;
            if (thang > 12) {
                thang = 1;
                nam++;
            }
        }
        while (ngay <= 0) {
            thang--;
            if (thang < 1) {
                thang = 12;
                nam--;
            }
            ngay += soNgayTrongThang(thang, nam);
        }
    }

    int doiThanhSoNgay() {
        int d = 0;
        for (int y = 1; y < nam; y++) {
            d += (laNamNhuan(y) ? 366 : 365);
        }
        for (int m = 1; m < thang; m++) {
            d += soNgayTrongThang(m, nam);
        }
        d += ngay;
        return d;
    }

public:
    CDate(int d = 1, int m = 1, int y = 1) {
        ngay = d; thang = m; nam = y;
        chuanHoa();
    }

    void nhap() {
        cout << "Nhap ngay: "; cin >> ngay;
        cout << "Nhap thang: "; cin >> thang;
        cout << "Nhap nam: "; cin >> nam;
        chuanHoa();
    }

    void xuat() {
        cout << (ngay < 10 ? "0" : "") << ngay << "/"
             << (thang < 10 ? "0" : "") << thang << "/"
             << nam;
    }

    void cong(int k) {
        ngay += k;
        chuanHoa();
    }

    void tru(int k) {
        ngay -= k;
        chuanHoa();
    }

    void tang() {
        ngay++;
        chuanHoa();
    }

    void giam() {
        ngay--;
        chuanHoa();
    }

    int khoangCach(CDate d) {
        return doiThanhSoNgay() - d.doiThanhSoNgay();
    }
};

int main() {
    CDate d1, d2;
    cout << "Nhap ngay thu nhat:\n";
    d1.nhap();

    int k;
    cout << "Nhap so ngay can cong/tru: ";
    cin >> k;

    cout << "\nBan dau: "; d1.xuat(); cout << endl;

    d1.cong(k);
    cout << "Sau khi cong " << k << " ngay: "; d1.xuat(); cout << endl;

    d1.tru(k);
    cout << "Sau khi tru " << k << " ngay: "; d1.xuat(); cout << endl;

    d1.tang();
    cout << "Sau khi tang 1 ngay: "; d1.xuat(); cout << endl;

    d1.giam();
    cout << "Sau khi giam 1 ngay: "; d1.xuat(); cout << endl;

    cout << "\nNhap ngay thu hai:\n";
    d2.nhap();

    int kc = d1.khoangCach(d2);
    cout << "Khoang cach giua 2 ngay: " << kc << " ngay" << endl;

    return 0;
}
