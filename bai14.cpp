#include <iostream>
using namespace std;

int main() {
    // Khai báo 3 biến số thực
    double a, b, c;

    // Nhập 3 số thực từ bàn phím
    cout << "Nhap so thu nhat: ";
    cin >> a;
    cout << "Nhap so thu hai: ";
    cin >> b;
    cout << "Nhap so thu ba: ";
    cin >> c;

    // Giả sử ban đầu số lớn nhất là a
    double max = a;

    // So sánh với b
    if (b > max)
        max = b;

    // So sánh với c
    if (c > max)
        max = c;

    // Xuất kết quả ra màn hình
    cout << "So lon nhat trong ba so la: " << max << endl;

    return 0;
}
