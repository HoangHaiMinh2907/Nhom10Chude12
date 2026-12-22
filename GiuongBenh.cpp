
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
