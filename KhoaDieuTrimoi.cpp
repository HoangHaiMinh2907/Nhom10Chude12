#include "KhoaDieuTrimoi.h"
#include <iostream>
#include <sstream>
#include <iomanip>

using namespace std;

KhoaDieuTri::KhoaDieuTri() {
    int i;
    for (i = 1; i <= 5; i++) {
        string ma = "T" + static_cast<ostringstream&>(
            ostringstream() << i).str();
        dsGiuong[ma] = GiuongFactory::taoGiuong(1, ma);
    }
    for (i = 1; i <= 3; i++) {
        string ma = "DV" + static_cast<ostringstream&>(
            ostringstream() << i).str();
        dsGiuong[ma] = GiuongFactory::taoGiuong(2, ma);
    }
    for (i = 1; i <= 2; i++) {
        string ma = "VIP" + static_cast<ostringstream&>(
            ostringstream() << i).str();
        dsGiuong[ma] = GiuongFactory::taoGiuong(3, ma);
    }
}
KhoaDieuTri::~KhoaDieuTri() {
    map<string, Giuong*>::iterator it1;
    for (it1 = dsGiuong.begin(); it1 != dsGiuong.end(); ++it1)
        delete it1->second;
    map<string, BenhNhanNoiTru*>::iterator it2;
    for (it2 = dsBenhNhan.begin(); it2 != dsBenhNhan.end(); ++it2)
        delete it2->second;
}
Giuong* KhoaDieuTri::timGiuong(string ma) {
    if (dsGiuong.find(ma) == dsGiuong.end())
        return NULL;
    return dsGiuong[ma];
}
BenhNhanNoiTru* KhoaDieuTri::timBenhNhan(string ma) {
    if (dsBenhNhan.find(ma) == dsBenhNhan.end())
        return NULL;
    return dsBenhNhan[ma];
}
void KhoaDieuTri::nhapVien(string ma, string ten, string ngayNhap, int loaiChon,
                           string maGiuong, bool bhyt, string the) {
    if (timBenhNhan(ma) != NULL) {
        cout << "Ma benh nhan da ton tai!\n";
        return;
    }
    Giuong* g = timGiuong(maGiuong);
    if (g == NULL) {
        cout << "Khong tim thay giuong!\n";
        return;
    }
    if (g->getTrangThai()) {
        cout << "Giuong da co nguoi!\n";
        return;
    }
    if (g->maLoaiGiuong() != loaiChon) {
        cout << "Loai giuong da chon khong khop voi ma giuong!\n";
        return;
    }
    if (bhyt && the.find_first_not_of(" \t\r\n") == string::npos) {
        cout << "Ma the BHYT khong duoc de trong!\n";
        return;
    }
    BenhNhanNoiTru* bn = bhyt
        ? new BenhNhanBHYT(ma, ten, ngayNhap, the)
        : new BenhNhanNoiTru(ma, ten, ngayNhap);
    bn->batDauGiaiDoan(g);
    g->setTrangThai(true);
    dsBenhNhan[ma] = bn;
    cout << "Nhap vien thanh cong!\n";
}
void KhoaDieuTri::chuyenGiuong(string maBN, string maMoi, int soNgay) {
    BenhNhanNoiTru* bn = timBenhNhan(maBN);
    if (bn == NULL) {
        cout << "Khong tim thay benh nhan!\n";
        return;
    }
    Giuong* gMoi = timGiuong(maMoi);
    if (gMoi == NULL) {
        cout << "Khong tim thay giuong moi!\n";
        return;
    }
    if (gMoi->getTrangThai()) {
        cout << "Giuong moi da co nguoi!\n";
        return;
    }
    vector<GiaiDoanNamVien>& ls = bn->getLichSu();
    if (ls.empty()) {
        cout << "Khong co lich su giuong!\n";
        return;
    }
    if (ls.back().maGiuong == maMoi) {
        cout << "Benh nhan dang nam o giuong nay!\n";
        return;
    }
    Giuong* gCu = timGiuong(ls.back().maGiuong);
    if (gCu == NULL || !gCu->getTrangThai()) {
        cout << "Giuong cu khong hop le!\n";
        return;
    }
    bn->capNhatSoNgay(soNgay);
    gCu->setTrangThai(false);
    gMoi->setTrangThai(true);
    bn->batDauGiaiDoan(gMoi);
    cout << "Chuyen giuong thanh cong!\n";
}
void KhoaDieuTri::ghiDichVu(string ma, string tenDV, double tien) {
    BenhNhanNoiTru* bn = timBenhNhan(ma);
    if (bn == NULL) {
        cout << "Khong tim thay benh nhan!\n";
        return;
    }
    bn->themDichVu(tien);
    cout << "Da ghi dich vu: " << tenDV << "\n";
    cout << "Chi phi: ";
    inTien(tien);
    cout << "\n";
}
void KhoaDieuTri::raVien(string ma, int soNgay, string ngayRa, CachThanhToan* c) {
    BenhNhanNoiTru* bn = timBenhNhan(ma);
    if (bn == NULL) {
        cout << "Khong tim thay benh nhan!\n";
        delete c;
        return;
    }
    if (c == NULL) {
        cout << "Chua chon cach thanh toan!\n";
        return;
    }
    if (dynamic_cast<ThanhToanBHYT*>(c) != NULL &&
        dynamic_cast<BenhNhanBHYT*>(bn) == NULL) {
        cout << "Benh nhan khong co BHYT!\n";
        delete c;
        return;
    }
    vector<GiaiDoanNamVien>& ls = bn->getLichSu();
    if (ls.empty()) {
        cout << "Khong co lich su giuong!\n";
        delete c;
        return;
    }
    Giuong* g = timGiuong(ls.back().maGiuong);
    if (g == NULL || !g->getTrangThai()) {
        cout << "Giuong hien tai khong hop le!\n";
        delete c;
        return;
    }
    if (giaTriNgay(ngayRa) < giaTriNgay(bn->getNgayNhapVien())) {
        cout << "Ngay ra vien khong the truoc ngay nhap vien!\n";
        delete c;
        return;
    }
    bn->capNhatSoNgay(soNgay);
    bn->setNgayRaVien(ngayRa);
    bn->setCachThanhToan(c);
    double tong = bn->tinhVienPhi();
    double giam = bn->tinhTienGiam();
    double phaiTra = bn->tinhTienPhaiTra();
    cout << "\n========== HOA DON VIEN PHI ==========\n";
    bn->xuatThongTin();
    for (int i = 0; i < (int)ls.size(); i++) {
        double tien = ls[i].soNgay * (ls[i].giaGiuong + ls[i].tienAn);
        cout << ls[i].loaiGiuong << " - " << ls[i].soNgay << " ngay: ";
        inTien(tien);
        cout << "\n";
    }
    cout << "Dich vu phat sinh: ";
    inTien(bn->getDichVu());
    cout << "\nTong vien phi: ";
    inTien(tong);
    cout << "\nPhuong thuc: " << bn->getPhuongThuc();
    cout << "\nSo tien duoc giam/BHYT chi tra: ";
    inTien(giam);
    cout << "\nBenh nhan phai tra: ";
    inTien(phaiTra);
    cout << "\n======================================\n";
    g->setTrangThai(false);
    delete bn;
    dsBenhNhan.erase(ma);
    cout << "Ra vien thanh cong!\n";
}
void KhoaDieuTri::tinhTrangGiuong() {
    cout << "\n========== TINH TRANG GIUONG ==========\n";
    map<string, Giuong*>::iterator it;
    for (it = dsGiuong.begin(); it != dsGiuong.end(); ++it) {
        Giuong* g = it->second;
        cout << "\nMa giuong: " << g->getMa();
        cout << "\nLoai: " << g->loaiGiuong();
        cout << "\nGia giuong: ";
        inTien(g->giaGiuongNgay());
        cout << "\nTien an: ";
        inTien(g->tienAn());
        cout << "\nTrang thai: "
             << (g->getTrangThai() ? "Dang su dung" : "Con trong");
        cout << "\n----------------------------------\n";
    }
}
void KhoaDieuTri::thongKeCongSuat() {
    int tong = dsGiuong.size();
    int dangDung = 0;
    map<string, Giuong*>::iterator it;
    for (it = dsGiuong.begin(); it != dsGiuong.end(); ++it) {
        if (it->second->getTrangThai())
            dangDung++;
    }
    cout << "\n========== THONG KE CONG SUAT ==========\n";
    cout << "Tong so giuong: " << tong << "\n";
    cout << "Giuong dang su dung: " << dangDung << "\n";
    cout << "Giuong con trong: " << tong - dangDung << "\n";
    double congSuat = 0;
    if (tong > 0)
        congSuat = (double)dangDung / tong * 100;
    cout << "Cong suat: " << fixed << setprecision(2) << congSuat << "%\n";
}
