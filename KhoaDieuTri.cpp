#include "KhoaDieuTri.h"
#include "Giuong.h"
#include <iomanip>

KhoaDieuTri::KhoaDieuTri() {
    danhSachGiuong.clear();
    danhSachBenhNhan.clear();
}
void KhoaDieuTri::themGiuong(Giuong* g) {
    if (g == nullptr) {
        cout << "Loi: Khong the them giuong rong!\n";
        return;
    }
    danhSachGiuong.push_back(g);
    cout << "Them giuong thanh cong!\n";
}
void KhoaDieuTri::themBenhNhan(BenhNhan* bn) {
    if (bn == nullptr) {
        cout << "Loi: Khong the them benh nhan rong!\n";
        return;
    }
    danhSachBenhNhan.push_back(bn);
    cout << "Them benh nhan thanh cong!\n";
}

int KhoaDieuTri::tongSoGiuong() const {
    int dem = 0;
    for (Giuong* g : danhSachGiuong) {
        if (g != nullptr) {
            dem++;
        }
    }
    return dem;
}

int KhoaDieuTri::soGiuongDangSuDung() const {
    int dem = 0;
    for (Giuong* g : danhSachGiuong) {
        if (g != nullptr && g->getTrangThai()) {
            dem++;
        }
    }
    return dem;
}

int KhoaDieuTri::soGiuongConTrong() const {
    return tongSoGiuong() - soGiuongDangSuDung();
}

double KhoaDieuTri::tinhCongSuat() const {
    int tong = tongSoGiuong();
    if (tong == 0) {
        return 0.0;
    }
    return (double)soGiuongDangSuDung() / tong * 100.0;
}

void KhoaDieuTri::hienThiTinhTrangGiuong() const {
    cout << "TINH TRANG GIUONG";
    if (tongSoGiuong() == 0) {
        cout << "Hien tai chua co giuong nao!\n";
        return;
    }
    cout << left
         << setw(15) << "Ma giuong"
         << setw(20) << "Loai giuong"
         << setw(20) << "Trang thai" << endl;
    cout << "-----------------------------------------------\n";

    for (Giuong* g : danhSachGiuong) {
        if (g == nullptr) {
            continue;
        }
        cout << left
             << setw(15) << g->getMaGiuong()
             << setw(20) << g->getLoaiGiuong()
             << setw(20)
             << (g->getTrangThai() ? "Dang su dung" : "Con trong")
             << endl;
    }
    cout << "===============================================\n";
}

void KhoaDieuTri::thongKeCongSuat() const {
    cout << "\nTHONG KE CONG SUAT\n";
    cout << "Tong so giuong: "
         << tongSoGiuong() << endl;
    cout << "So giuong dang su dung: "
         << soGiuongDangSuDung() << endl;
    cout << "So giuong con trong: "
         << soGiuongConTrong() << endl;
    cout << fixed << setprecision(2);
    cout << "Cong suat su dung: "
         << tinhCongSuat() << "%" << endl;
    cout << "========================================\n";
}

KhoaDieuTri::~KhoaDieuTri() {
    danhSachGiuong.clear();
    danhSachBenhNhan.clear();
}
