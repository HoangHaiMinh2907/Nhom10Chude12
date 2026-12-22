#include "KhoaDieuTrimoi.h"
#include <iostream>
#include <string>

using namespace std;

class BenhVien {
private:
    KhoaDieuTri khoa;
public:
    KhoaDieuTri& getKhoa() {
        return khoa;
    }
};
void nhapVien(BenhVien& bv) {
    string ma = nhapChuoi("Ma benh nhan: ");
    string ten = nhapChuoi("Ho ten: ");
    string ngayNhap = nhapNgay("Ngay nhap vien (dd/mm/yyyy): ");
    cout << "1. Giuong thuong\n2. Giuong dich vu\n3. Giuong VIP\n";
    int loai = nhapSoNguyen("Chon loai giuong: ", 1, 3);
    string maGiuong = nhapChuoi("Ma giuong: ");
    cout << "1. Co BHYT\n2. Khong co BHYT\n";
    int chon = nhapSoNguyen("Lua chon: ", 1, 2);
    string the = (chon == 1) ? nhapChuoi("Ma the BHYT: ") : "";
    bv.getKhoa().nhapVien(ma, ten, ngayNhap, loai, maGiuong, chon == 1, the);
}
void chuyenGiuong(BenhVien& bv) {
    string ma = nhapChuoi("Ma benh nhan: ");
    string maMoi = nhapChuoi("Ma giuong moi: ");
    int ngay = nhapSoNguyen("So ngay o giuong cu: ", 1, 10000);
    bv.getKhoa().chuyenGiuong(ma, maMoi, ngay);
}
void ghiDichVu(BenhVien& bv) {
    string ma = nhapChuoi("Ma benh nhan: ");
    string ten = nhapChuoi("Ten dich vu: ");
    double tien = nhapSoThuc("Chi phi dich vu: ", 0.01, 1000000000);
    bv.getKhoa().ghiDichVu(ma, ten, tien);
}
void raVien(BenhVien& bv) {
    string ma = nhapChuoi("Ma benh nhan: ");
    int ngay = nhapSoNguyen("So ngay o giuong hien tai: ", 1, 10000);
    string ngayRa = nhapNgay("Ngay ra vien (dd/mm/yyyy): ");
    cout << "1. Tu chi tra\n2. BHYT\n3. Mien giam\n";
    int chon = nhapSoNguyen("Chon cach thanh toan: ", 1, 3);
    CachThanhToan* c = NULL;
    if (chon == 1) {
        c = new TuChiTra();
    } else if (chon == 2) {
        double tl = nhapSoThuc("Ty le BHYT chi tra (%): ", 0, 100);
        c = new ThanhToanBHYT(tl);
    } else {
        double tl = nhapSoThuc("Ty le mien giam (%): ", 0, 100);
        c = new MienGiam(tl);
    }
    bv.getKhoa().raVien(ma, ngay, ngayRa, c);
}
void xemTinhTrang(BenhVien& bv) {
    bv.getKhoa().tinhTrangGiuong();
}
void thongKe(BenhVien& bv) {
    bv.getKhoa().thongKeCongSuat();
}
int main() {
    BenhVien bv;
    int chon;
    do {
        cout << "\n====================================\n";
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
            case 1: nhapVien(bv); break;
            case 2: chuyenGiuong(bv); break;
            case 3: ghiDichVu(bv); break;
            case 4: raVien(bv); break;
            case 5: xemTinhTrang(bv); break;
            case 6: thongKe(bv); break;
            case 0: cout << "Da thoat chuong trinh!\n"; break;
        }
    } while (chon != 0);
    return 0;
}
