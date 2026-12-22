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
