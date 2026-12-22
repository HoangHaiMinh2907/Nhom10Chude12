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
// 2. LOP GIUONG
// ==================================================

class Giuong {
protected:
    string maGiuong;
    bool dangSuDung;

public:
    Giuong(string ma) {
        maGiuong = ma;
        dangSuDung = false;
    }

    virtual ~Giuong() {}

    virtual double giaGiuongNgay() = 0;
    virtual double tienAn() = 0;
    virtual string loaiGiuong() = 0;
    virtual int maLoaiGiuong() = 0;

    string getMa() {
        return maGiuong;
    }

    bool getTrangThai() {
        return dangSuDung;
    }

    void setTrangThai(bool tt) {
        dangSuDung = tt;
    }
};

// ==================================================
// 3. CAC LOP GIUONG KE THUA
// ==================================================

class GiuongThuong : public Giuong {
public:
    GiuongThuong(string ma) : Giuong(ma) {}

    double giaGiuongNgay() {
        return 200000;
    }

    double tienAn() {
        return 50000;
    }

    string loaiGiuong() {
        return "Giuong thuong";
    }

    int maLoaiGiuong() { return 1; }
};

class GiuongDichVu : public GiuongThuong {
public:
    GiuongDichVu(string ma) : GiuongThuong(ma) {}

    double giaGiuongNgay() {
        return 500000;
    }

    double tienAn() {
        return 80000;
    }

    string loaiGiuong() {
        return "Giuong dich vu";
    }

    int maLoaiGiuong() { return 2; }
};

class GiuongVIP : public GiuongDichVu {
public:
    GiuongVIP(string ma) : GiuongDichVu(ma) {}

    double giaGiuongNgay() {
        return 1000000;
    }

    double tienAn() {
        return 120000;
    }

    string loaiGiuong() {
        return "Giuong VIP";
    }

    int maLoaiGiuong() { return 3; }
};

// ==================================================
// 4. GIUONG FACTORY
// ==================================================

class GiuongFactory {
public:
    static Giuong* taoGiuong(int loai, string ma) {
        if (loai == 1)
            return new GiuongThuong(ma);

        if (loai == 2)
            return new GiuongDichVu(ma);

        if (loai == 3)
            return new GiuongVIP(ma);

        return NULL;
    }
};

// ==================================================
// 5. STRATEGY PATTERN - CACH THANH TOAN
// ==================================================

class CachThanhToan {
public:
    virtual ~CachThanhToan() {}

    virtual double tinhThanhToan(double tongTien) = 0;

    virtual double tienGiam(double tongTien) = 0;

    virtual string tenPhuongThuc() = 0;
};

// --------------------------------------------------

class TuChiTra : public CachThanhToan {
public:
    double tinhThanhToan(double tongTien) {
        return tongTien;
    }

    double tienGiam(double) {
        return 0;
    }

    string tenPhuongThuc() {
        return "Tu chi tra";
    }
};

// --------------------------------------------------

class ThanhToanBHYT : public CachThanhToan {
private:
    double tyLe;

public:
    ThanhToanBHYT(double tl) {
        tyLe = tl;
    }

    double tinhThanhToan(double tongTien) {
        return tongTien * (100 - tyLe) / 100;
    }

    double tienGiam(double tongTien) {
        return tongTien * tyLe / 100;
    }

    string tenPhuongThuc() {
        return "Thanh toan BHYT";
    }
};

// --------------------------------------------------

class MienGiam : public CachThanhToan {
private:
    double tyLe;

public:
    MienGiam(double tl) {
        tyLe = tl;
    }

    double tinhThanhToan(double tongTien) {
        return tongTien * (100 - tyLe) / 100;
    }

    double tienGiam(double tongTien) {
        return tongTien * tyLe / 100;
    }

    string tenPhuongThuc() {
        return "Mien giam";
    }
};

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
};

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
// 10. KHOA DIEU TRI
// ==================================================

class KhoaDieuTri {
private:
    map<string, Giuong*> dsGiuong;
    map<string, BenhNhanNoiTru*> dsBenhNhan;

public:

    KhoaDieuTri() {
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

    ~KhoaDieuTri() {
        map<string, Giuong*>::iterator it1;
        for (it1 = dsGiuong.begin(); it1 != dsGiuong.end(); ++it1)
            delete it1->second;

        map<string, BenhNhanNoiTru*>::iterator it2;
        for (it2 = dsBenhNhan.begin(); it2 != dsBenhNhan.end(); ++it2)
            delete it2->second;
    }

    Giuong* timGiuong(string ma) {
        if (dsGiuong.find(ma) == dsGiuong.end())
            return NULL;

        return dsGiuong[ma];
    }

    BenhNhanNoiTru* timBenhNhan(string ma) {
        if (dsBenhNhan.find(ma) == dsBenhNhan.end())
            return NULL;

        return dsBenhNhan[ma];
    }

    // ----------------------------------------------
    // 1. NHAP VIEN
    // ----------------------------------------------

    void nhapVien(string ma, string ten, string ngayNhap, int loaiChon,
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

        BenhNhanNoiTru* bn;

        if (bhyt)
            bn = new BenhNhanBHYT(ma, ten, ngayNhap, the);
        else
            bn = new BenhNhanNoiTru(ma, ten, ngayNhap);

        bn->batDauGiaiDoan(g);

        g->setTrangThai(true);

        dsBenhNhan[ma] = bn;

        cout << "Nhap vien thanh cong!\n";
    }

    // ----------------------------------------------
    // 2. CHUYEN GIUONG
    // ----------------------------------------------

    void chuyenGiuong(string maBN, string maMoi, int soNgay) {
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

    // ----------------------------------------------
    // 3. GHI DICH VU
    // ----------------------------------------------

    void ghiDichVu(string ma, string tenDV, double tien) {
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

    // ----------------------------------------------
    // 4. RA VIEN
    // ----------------------------------------------

    void raVien(string ma, int soNgay, string ngayRa, CachThanhToan* c) {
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
            double tien = ls[i].soNgay *
                (ls[i].giaGiuong + ls[i].tienAn);

            cout << ls[i].loaiGiuong
                 << " - " << ls[i].soNgay << " ngay: ";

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

    // ----------------------------------------------
    // 5. TINH TRANG GIUONG
    // ----------------------------------------------

    void tinhTrangGiuong() {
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

    // ----------------------------------------------
    // 6. THONG KE CONG SUAT
    // ----------------------------------------------

    void thongKeCongSuat() {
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

        cout << "Cong suat: " << fixed << setprecision(2)
             << congSuat << "%\n";
    }
};

// ==================================================
// 11. LOP BENH VIEN
// ==================================================

class BenhVien {
private:
    KhoaDieuTri khoa;

public:
    KhoaDieuTri& getKhoa() {
        return khoa;
    }
};

// ==================================================
// 12. CAC HAM CHUC NANG
// ==================================================

void nhapVien(BenhVien& bv) {
    string ma = nhapChuoi("Ma benh nhan: ");
    string ten = nhapChuoi("Ho ten: ");
    string ngayNhap = nhapNgay("Ngay nhap vien (dd/mm/yyyy): ");

    cout << "1. Giuong thuong\n";
    cout << "2. Giuong dich vu\n";
    cout << "3. Giuong VIP\n";

    int loai = nhapSoNguyen("Chon loai giuong: ", 1, 3);

    string maGiuong = nhapChuoi("Ma giuong: ");

    cout << "1. Co BHYT\n";
    cout << "2. Khong co BHYT\n";

    int chon = nhapSoNguyen("Lua chon: ", 1, 2);

    string the = "";

    if (chon == 1)
        the = nhapChuoi("Ma the BHYT: ");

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

    cout << "1. Tu chi tra\n";
    cout << "2. BHYT\n";
    cout << "3. Mien giam\n";

    int chon = nhapSoNguyen("Chon cach thanh toan: ", 1, 3);

    CachThanhToan* c = NULL;

    if (chon == 1) {
        c = new TuChiTra();
    }
    else if (chon == 2) {
        double tl = nhapSoThuc("Ty le BHYT chi tra (%): ", 0, 100);
        c = new ThanhToanBHYT(tl);
    }
    else {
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

// ==================================================
// 13. HAM MAIN
// ==================================================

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
