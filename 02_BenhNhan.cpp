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
