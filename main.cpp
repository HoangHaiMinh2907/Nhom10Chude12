// Branch main: menu va ham main, include cac module theo thu tu phu thuoc.
// Bien dich duy nhat file nay: g++ main.cpp -o benhvien
#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <sstream>
#include <iomanip>
#include <cmath>
#include <cstdio>
using namespace std;

#include "GiuongBenh.cpp"
#include "Thanhtoan.cpp"
#include "02_BenhNhan.cpp"
#include "KhoaDieuTri.cpp"

int main() {
    BenhVien bv;

    int chon;

    do {
        cout << "\n";
        cout << "====================================\n";
        cout << "       QUAN LY BENH VIEN NOI TRU\n";
        cout << "====================================\n";

        cout << "1. Nhap vien va xep giuong\n";
        cout << "2. Chuyen giuong\n";
        cout << "3. Ghi dich vu phat sinh\n";
        cout << "4. Ra vien va tinh vien phi\n";
        cout << "5. Tinh trang giuong\n";
        cout << "6. Thong ke cong suat\n";
        cout << "0. Thoat\n";

        cout << "====================================\n";

        chon = nhapSoNguyen("Nhap lua chon: ", 0, 6);

        switch (chon) {
            case 1:
                nhapVien(bv);
                break;

            case 2:
                chuyenGiuong(bv);
                break;

            case 3:
                ghiDichVu(bv);
                break;

            case 4:
                raVien(bv);
                break;

            case 5:
                xemTinhTrang(bv);
                break;

            case 6:
                thongKe(bv);
                break;

            case 0:
                cout << "Da thoat chuong trinh!\n";
                break;
        }

    } while (chon != 0);

    return 0;
}
