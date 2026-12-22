A. CAC LOP CHIEN LUOC THANH TOAN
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


B. KHAI BAO FRIEND CAN CO TRONG LOP BenhNhanNoiTru (Phan 2)
Dat dong sau trong phan public cua lop BenhNhanNoiTru:
    friend void xuatBangKeVienPhi(BenhNhanNoiTru& bn);

C. DINH NGHIA HAM BAN LAP HOA DON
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

D. HAI HAM THANH VIEN CUA KhoaDieuTri
Hai doan duoi day hien dang nam ben trong than lop KhoaDieuTri.
Khi tach file that su, can khai bao prototype trong lop KhoaDieuTri va viet dinh
nghia dang KhoaDieuTri::ghiDichVu(...) / KhoaDieuTri::raVien(...) o file .cpp.
Neu chi ghep lai file goc, giu nguyen hai ham nay trong lop KhoaDieuTri.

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

        // Ham ban duoc su dung de lap va in bang ke vien phi chi tiet.
        xuatBangKeVienPhi(*bn);

        g->setTrangThai(false);

        delete bn;
        dsBenhNhan.erase(ma);

        cout << "Ra vien thanh cong!\n";
    }

E. CAC HAM MENU GOI GHI DICH VU VA RA VIEN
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
