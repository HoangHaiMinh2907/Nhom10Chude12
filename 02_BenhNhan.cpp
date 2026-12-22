// NHIEM VU: Xay dung he thong benh nhan va nhap vien
#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <sstream>
#include <iomanip>
#include <cmath>
#include <cstdio>

using namespace std;

// ==================================================
// 1. HAM NHAP DU LIEU
// ==================================================

string nhapChuoi(string thongBao) {
    string s;

    while (true) {
        cout << thongBao;
        getline(cin, s);

        if (s.find_first_not_of(" \t\r\n") != string::npos)
            return s;

        cout << "Khong duoc de trong!\n";
    }
}

int nhapSoNguyen(string thongBao, int min, int max) {
    string s;
    int x;
    char c;

    while (true) {
        cout << thongBao;
        getline(cin, s);

        stringstream ss(s);

        if ((ss >> x) && !(ss >> c) && x >= min && x <= max)
            return x;

        cout << "Du lieu khong hop le! Nhap lai.\n";
    }
}

double nhapSoThuc(string thongBao, double min, double max) {
    string s;
    double x;
    char c;

    while (true) {
        cout << thongBao;
        getline(cin, s);

        stringstream ss(s);

        if ((ss >> x) && !(ss >> c) &&
            x == x && x >= min && x <= max)
            return x;

        cout << "Du lieu khong hop le! Nhap lai.\n";
    }
}

void inTien(double tien) {
    cout << fixed << setprecision(0) << tien << " VND";
}

int giaTriNgay(string ngay) {
    int d = 0, m = 0, y = 0;
    char c1, c2;
    stringstream ss(ngay);
    ss >> d >> c1 >> m >> c2 >> y;
    return y * 10000 + m * 100 + d;
}

bool ngayHopLe(string ngay) {
    if (ngay.length() != 10 || ngay[2] != '/' || ngay[5] != '/')
        return false;

    int d, m, y;
    char c1, c2;
    stringstream ss(ngay);
    if (!(ss >> d >> c1 >> m >> c2 >> y) || c1 != '/' || c2 != '/')
        return false;
    if (ss.peek() != EOF || y < 1900 || y > 2200 || m < 1 || m > 12)
        return false;

    int ngayTrongThang[] = {0,31,28,31,30,31,30,31,31,30,31,30,31};
    bool namNhuan = (y % 400 == 0) || (y % 4 == 0 && y % 100 != 0);
    if (namNhuan) ngayTrongThang[2] = 29;
    return d >= 1 && d <= ngayTrongThang[m];
}

string nhapNgay(string thongBao) {
    while (true) {
        string ngay = nhapChuoi(thongBao);
        if (ngayHopLe(ngay)) return ngay;
        cout << "Ngay khong hop le! Nhap theo dinh dang dd/mm/yyyy.\n";
    }
}

// ==================================================
// 6. LOP BENH NHAN
// ==================================================

class BenhNhan {
protected:
    string maBN;
    string hoTen;
    string ngayNhapVien;
    string ngayRaVien;

public:
    BenhNhan(string ma, string ten, string ngayNhap) {
        maBN = ma;
        hoTen = ten;
        ngayNhapVien = ngayNhap;
        ngayRaVien = "Chua ra vien";
    }

    virtual ~BenhNhan() {}

    string getMa() {
        return maBN;
    }

    string getTen() {
        return hoTen;
    }

    string getNgayNhapVien() { return ngayNhapVien; }
    string getNgayRaVien() { return ngayRaVien; }
    void setNgayRaVien(string ngay) { ngayRaVien = ngay; }
    void capNhatHoTen(string ten) { hoTen = ten; }

    virtual string loaiBenhNhan() = 0;
};

// ==================================================
// 7. LUU LICH SU GIUONG
// ==================================================

struct GiaiDoanNamVien {
    string maGiuong;
    string loaiGiuong;
    int soNgay;
    double giaGiuong;
    double tienAn;
};

// ==================================================
// 8. BENH NHAN NOI TRU
// ==================================================

class BenhNhanNoiTru : public BenhNhan {
protected:
    vector<GiaiDoanNamVien> lichSu;
    double dichVu;
    CachThanhToan* cachTT;

public:
    BenhNhanNoiTru(string ma, string ten, string ngayNhap)
        : BenhNhan(ma, ten, ngayNhap) {
        dichVu = 0;
        cachTT = NULL;
    }

    ~BenhNhanNoiTru() {
        delete cachTT;
    }

    string loaiBenhNhan() {
        return "Benh nhan noi tru";
    }

    void batDauGiaiDoan(Giuong* g) {
        GiaiDoanNamVien gd;

        gd.maGiuong = g->getMa();
        gd.loaiGiuong = g->loaiGiuong();
        gd.soNgay = 0;
        gd.giaGiuong = g->giaGiuongNgay();
        gd.tienAn = g->tienAn();

        lichSu.push_back(gd);
    }

    void capNhatSoNgay(int ngay) {
        if (!lichSu.empty())
            lichSu.back().soNgay = ngay;
    }

    void themDichVu(double tien) {
        dichVu += tien;
    }

    double tinhVienPhi() {
        double tong = dichVu;

        for (int i = 0; i < (int)lichSu.size(); i++) {
            tong += lichSu[i].soNgay *
                    (lichSu[i].giaGiuong + lichSu[i].tienAn);
        }

        return tong;
    }

    void setCachThanhToan(CachThanhToan* c) {
        delete cachTT;
        cachTT = c;
    }

    double tinhTienPhaiTra() {
        if (cachTT == NULL)
            return tinhVienPhi();

        return cachTT->tinhThanhToan(tinhVienPhi());
    }

    double tinhTienGiam() {
        if (cachTT == NULL)
            return 0;

        return cachTT->tienGiam(tinhVienPhi());
    }

    string getPhuongThuc() {
        if (cachTT == NULL)
            return "Chua co";

        return cachTT->tenPhuongThuc();
    }

    double getDichVu() {
        return dichVu;
    }

    vector<GiaiDoanNamVien>& getLichSu() {
        return lichSu;
    }

    string getMaGiuongHienTai() {
        if (lichSu.empty()) return "Chua xep giuong";
        return lichSu.back().maGiuong;
    }

    void xuatThongTin() {
        cout << "Ma benh nhan: " << getMa() << "\n";
        cout << "Ho ten: " << getTen() << "\n";
        cout << "Ngay nhap vien: " << getNgayNhapVien() << "\n";
        cout << "Ngay ra vien: " << getNgayRaVien() << "\n";
        cout << "Ma giuong hien tai: " << getMaGiuongHienTai() << "\n";
    }


    // Khai bao ham ban de lap bang ke vien phi tu cac du lieu noi bo.
    friend void xuatBangKeVienPhi(BenhNhanNoiTru& bn);
};

// ==================================================
// HAM BAN: XUAT BANG KE VIEN PHI
// ==================================================
// Ham tu do nay khong phai ham thanh vien. Tu khoa friend cho phep
// ham truy cap truc tiep lichSu, dichVu va cachTT cua BenhNhanNoiTru.
void xuatBangKeVienPhi(BenhNhanNoiTru& bn) {
    cout << "\n========== HOA DON VIEN PHI ==========\n";
    bn.xuatThongTin();

    double tong = 0;
    for (int i = 0; i < (int)bn.lichSu.size(); i++) {
        const GiaiDoanNamVien& gd = bn.lichSu[i];
        double tienGiuong = gd.soNgay * gd.giaGiuong;
        double tienAn = gd.soNgay * gd.tienAn;
        double thanhTien = tienGiuong + tienAn;
        tong += thanhTien;

        cout << "\nGiai doan " << i + 1 << ": " << gd.maGiuong
             << " - " << gd.loaiGiuong << " (" << gd.soNgay << " ngay)\n";
        cout << "  Tien giuong: "; inTien(tienGiuong);
        cout << "\n  Tien an: "; inTien(tienAn);
        cout << "\n  Cong giai doan: "; inTien(thanhTien);
        cout << "\n";
    }

    cout << "\nDich vu phat sinh: ";
    inTien(bn.dichVu);
    tong += bn.dichVu;

    double giam = 0;
    double phaiTra = tong;
    string phuongThuc = "Tu chi tra mac dinh";
    if (bn.cachTT != NULL) {
        phuongThuc = bn.cachTT->tenPhuongThuc();
        giam = bn.cachTT->tienGiam(tong);
        phaiTra = bn.cachTT->tinhThanhToan(tong);
    }

    cout << "\nTong vien phi: "; inTien(tong);
    cout << "\nPhuong thuc thanh toan: " << phuongThuc;
    cout << "\nSo tien duoc ho tro/mien giam: "; inTien(giam);
    cout << "\nBenh nhan thuc te phai tra: "; inTien(phaiTra);
    cout << "\n======================================\n";
}

// ==================================================
// 9. BENH NHAN BHYT
// ==================================================

class BenhNhanBHYT : public BenhNhanNoiTru {
private:
    string maBHYT;

public:
    BenhNhanBHYT(string ma, string ten, string ngayNhap, string the)
        : BenhNhanNoiTru(ma, ten, ngayNhap) {
        maBHYT = the;
    }

    string loaiBenhNhan() {
        return "Benh nhan co BHYT";
    }
};

// ==================================================
