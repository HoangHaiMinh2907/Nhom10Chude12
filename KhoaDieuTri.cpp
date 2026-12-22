// NHIEM VU: Xay dung khoa dieu tri
class KhoaDieuTri {
private:
    map<string, Giuong*> dsGiuong;
    map<string, BenhNhanNoiTru*> dsBenhNhan;

public:

    KhoaDieuTri() {
        int i;

        for (i = 1; i <= 5; i++) {
            string ma = "T" + to_string(i);
            dsGiuong[ma] = GiuongFactory::taoGiuong(1, ma);
        }

        for (i = 1; i <= 3; i++) {
            string ma = "DV" + to_string(i);
            dsGiuong[ma] = GiuongFactory::taoGiuong(2, ma);
        }

        for (i = 1; i <= 2; i++) {
            string ma = "VIP" + to_string(i);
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

        // Ham ban duoc su dung de lap va in bang ke vien phi chi tiet.
        xuatBangKeVienPhi(*bn);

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
