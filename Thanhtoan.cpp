// NHIEM VU: Xay dung he thong thanh toan va tinh vien phi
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
