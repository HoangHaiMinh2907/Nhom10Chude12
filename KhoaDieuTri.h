#ifndef KHOA_DIEU_TRI_H
#define KHOA_DIEU_TRI_H
#include <iostream>
#include <vector>
#include <string>

using namespace std;
class Giuong;
class BenhNhan;
class KhoaDieuTri {
private:
    vector<Giuong*> danhSachGiuong;
    vector<BenhNhan*> danhSachBenhNhan;
public:
    KhoaDieuTri();
    void themGiuong(Giuong* g);
    void hienThiTinhTrangGiuong() const;
    void themBenhNhan(BenhNhan* bn);
    int tongSoGiuong() const;
    int soGiuongDangSuDung() const;
    int soGiuongConTrong() const;
    double tinhCongSuat() const;
    void thongKeCongSuat() const;

    ~KhoaDieuTri();
};

#endif
