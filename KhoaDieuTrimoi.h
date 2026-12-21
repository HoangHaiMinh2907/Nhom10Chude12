#ifndef KHOA_DIEU_TRI_H
#define KHOA_DIEU_TRI_H
#include <string>
#include <map>
#include <vector>

class Giuong;
class CachThanhToan;
class BenhNhanNoiTru;
struct GiaiDoanNamVien;
class KhoaDieuTri {
private:
    std::map<std::string, Giuong*> dsGiuong;
    std::map<std::string, BenhNhanNoiTru*> dsBenhNhan;
public:
    KhoaDieuTri();
    ~KhoaDieuTri();
    Giuong* timGiuong(std::string ma);
    BenhNhanNoiTru* timBenhNhan(std::string ma);
    void nhapVien(std::string ma, std::string ten, std::string ngayNhap,
                  int loaiChon, std::string maGiuong, bool bhyt, std::string the);
    void chuyenGiuong(std::string maBN, std::string maMoi, int soNgay);
    void ghiDichVu(std::string ma, std::string tenDV, double tien);
    void raVien(std::string ma, int soNgay, std::string ngayRa, CachThanhToan* c);
    void tinhTrangGiuong();
    void thongKeCongSuat();
};
#endif
