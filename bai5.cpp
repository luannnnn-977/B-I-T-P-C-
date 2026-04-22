#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n = 13; // số tuyến đường
    string ten[13] = {"AB", "AC", "AD", "BA", "BC", "BD", "DA", "DB", "DC", "EA", "EB", "EC", "ED"};

    // Ma trận kề (1 nếu 2 tuyến giao nhau, 0 nếu không)
    int a[13][13] = {
        //AB AC AD BA BC BD DA DB DC EA EB EC ED
        {0,0,0,1,0,1,0,1,1,0,0,0,0}, //AB
        {0,0,0,0,1,0,1,1,1,0,0,0,0}, //AC
        {0,0,0,0,1,1,1,1,1,0,0,0,0}, //AD
        {1,0,0,0,0,0,0,0,0,0,0,0,0}, //BA
        {0,1,1,0,0,0,0,1,1,0,0,0,0}, //BC
        {1,0,1,0,0,0,0,1,1,0,0,0,0}, //BD
        {0,1,1,0,0,0,0,1,1,0,0,0,0}, //DA
        {1,1,1,0,1,1,1,0,0,0,0,0,0}, //DB
        {1,1,1,0,1,1,1,0,0,0,0,0,0}, //DC
        {0,0,0,0,0,0,0,0,0,0,1,0,1}, //EA
        {0,0,0,0,0,0,0,0,0,1,0,0,0}, //EB
        {0,0,0,0,0,0,0,0,0,0,0,0,0}, //EC
        {0,0,0,0,0,0,0,0,0,1,0,0,0}  //ED
    };

    vector<int> mau(n, 0);
    mau[0] = 1;

    for (int i = 1; i < n; i++) {
        bool co[10] = {false};
        for (int j = 0; j < n; j++)
            if (a[i][j] && mau[j] != 0)
                co[mau[j]] = true;

        int c;
        for (c = 1; c <= 10; c++)
            if (!co[c]) break;

        mau[i] = c;
    }

    cout << "Ket qua dung 4 mau cho den giao thong:\n";
    for (int i = 0; i < n; i++) {
        cout << "Mau " << mau[i] << ": " << ten[i] << endl;
    }

    return 0;
}