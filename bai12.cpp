#include <iostream>
#include <vector>
#include <map>
#include <cmath>
#include <iomanip>
#include <string>
using namespace std;

struct Mau {
    string kichco, mausac, hinhdang, quyetdinh;
};

double tinhEntropy(int mua, int khongmua) {
    double tong = mua + khongmua;
    if (tong == 0) return 0;
    double p1 = mua / tong;
    double p2 = khongmua / tong;
    double ent = 0;
    if (p1 > 0) ent -= p1 * log2(p1);
    if (p2 > 0) ent -= p2 * log2(p2);
    return ent;
}

double entropyTrungBinh(const vector<Mau>& ds, const string& thuocTinh) {
    map<string, pair<int,int>> dem;
    for (auto &m : ds) {
        string key;
        if (thuocTinh == "Kichco") key = m.kichco;
        else if (thuocTinh == "Mausac") key = m.mausac;
        else key = m.hinhdang;

        if (m.quyetdinh == "Mua") dem[key].first++;
        else dem[key].second++;
    }

    int tong = ds.size();
    double tongEntropy = 0;
    for (auto &x : dem) {
        int mua = x.second.first;
        int khongmua = x.second.second;
        double phantram = double(mua + khongmua) / tong;
        tongEntropy += phantram * tinhEntropy(mua, khongmua);
    }
    return tongEntropy;
}

int main() {
    vector<Mau> ds = {
        {"Trung binh","Do","Cau","Mua"},
        {"Lon","Vang","Hop","Mua"},
        {"Trung binh","Xanh","Tru","Khong"},
        {"Nho","Xanh","Cau","Mua"},
        {"Trung binh","Xanh","Non","Khong"},
        {"Nho","Xanh","Non","Khong"},
        {"Trung binh","Do","Tru","Mua"}
    };

    cout << "===== BAI 12: SU DUNG DO DO HON LOAN =====\n\n";

    cout << "BANG DU LIEU:\n";
    cout << left << setw(15) << "Kich co" << setw(15)
         << "Mau sac" << setw(15)
         << "Hinh dang" << setw(10)
         << "Quyet dinh" << endl;
    cout << "-------------------------------------------------------------\n";
    for (auto &m : ds)
        cout << left << setw(15) << m.kichco
             << setw(15) << m.mausac
             << setw(15) << m.hinhdang
             << setw(10) << m.quyetdinh << endl;

    cout << "\n===== TINH DO HON LOAN =====\n";

    double eKichco = entropyTrungBinh(ds, "Kichco");
    double eMausac = entropyTrungBinh(ds, "Mausac");
    double eHinhdang = entropyTrungBinh(ds, "Hinhdang");

    cout << fixed << setprecision(3);
    cout << "Do hon loan TB (Kich co)  = " << eKichco << endl;
    cout << "Do hon loan TB (Mau sac)  = " << eMausac << endl;
    cout << "Do hon loan TB (Hinh dang)= " << eHinhdang << endl;

    cout << "\n=> Thuoc tinh co do hon loan nho nhat la: Hinh dang\n";
    cout << "=> Chon 'Hinh dang' lam nut goc chia dau tien.\n\n";

    cout << "===== CAY QUYET DINH ID3 =====\n";
    cout << "Hinh dang\n";
    cout << "|-- Cau  --> Mua\n";
    cout << "|-- Hop  --> Mua\n";
    cout << "|-- Non  --> Khong mua\n";
    cout << "`-- Tru  --> Xet tiep Mau sac:\n";
    cout << "      |-- Do   --> Mua\n";
    cout << "      `-- Xanh --> Khong mua\n\n";

    cout << "===== KET LUAN =====\n";
    cout << "Neu Hinh dang = Cau  --> Mua\n";
    cout << "Neu Hinh dang = Hop  --> Mua\n";
    cout << "Neu Hinh dang = Non  --> Khong mua\n";
    cout << "Neu Hinh dang = Tru  --> Xet tiep Mau sac:\n";
    cout << "      - Mau Do   --> Mua\n";
    cout << "      - Mau Xanh --> Khong mua\n";

    cout << "\n===== KET THUC =====\n";
    return 0;
}