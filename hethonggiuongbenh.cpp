#include <iostream>
#include <string>
#include <map>
#include <iomanip>
using namespace std;

// ==========================================
// 1. LOP TRUU TUONG GIUONG
// ==========================================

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

// ==========================================
// 2. CAC LOP GIUONG KE THUA
// ==========================================

// Giuong thuong
class GiuongThuong : public Giuong {
public:
    GiuongThuong(string ma) : Giuong(ma) {}

    double giaGiuongNgay() override {
        return 200000;
    }

    double tienAn() override {
        return 50000;
    }

    string loaiGiuong() override {
        return "Giuong thuong";
    }

    int maLoaiGiuong() override {
        return 1;
    }
};

// Giuong dich vu
class GiuongDichVu : public GiuongThuong {
public:
    GiuongDichVu(string ma) : GiuongThuong(ma) {}

    double giaGiuongNgay() override {
        return 500000;
    }

    double tienAn() override {
        return 80000;
    }

    string loaiGiuong() override {
        return "Giuong dich vu";
    }

    int maLoaiGiuong() override {
        return 2;
    }
};

// Giuong VIP
class GiuongVIP : public GiuongDichVu {
public:
    GiuongVIP(string ma) : GiuongDichVu(ma) {}

    double giaGiuongNgay() override {
        return 1000000;
    }

    double tienAn() override {
        return 120000;
    }

    string loaiGiuong() override {
        return "Giuong VIP";
    }

    int maLoaiGiuong() override {
        return 3;
    }
};

// ==========================================
// 3. FACTORY PATTERN
// ==========================================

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

// ==========================================
// 4. QUAN LY GIUONG
// ==========================================

class QuanLyGiuong {
private:
    map<string, Giuong*> dsGiuong;

public:
    // Tao danh sach giuong ban dau
    QuanLyGiuong() {
        for (int i = 1; i <= 5; i++) {
            string ma = "T" + to_string(i);
            dsGiuong[ma] = GiuongFactory::taoGiuong(1, ma);
        }

        for (int i = 1; i <= 3; i++) {
            string ma = "DV" + to_string(i);
            dsGiuong[ma] = GiuongFactory::taoGiuong(2, ma);
        }

        for (int i = 1; i <= 2; i++) {
            string ma = "VIP" + to_string(i);
            dsGiuong[ma] = GiuongFactory::taoGiuong(3, ma);
        }
    }

    // Giai phong bo nho
    ~QuanLyGiuong() {
        for (auto& g : dsGiuong)
            delete g.second;
    }

    // Tim giuong
    Giuong* timGiuong(string ma) {
        if (dsGiuong.count(ma))
            return dsGiuong[ma];

        return NULL;
    }

    // Cap nhat trang thai giuong
    void capNhatTrangThai(string ma, bool tt) {
        Giuong* g = timGiuong(ma);

        if (g == NULL) {
            cout << "Khong tim thay giuong!\n";
            return;
        }

        if (g->getTrangThai() == tt) {
            cout << "Trang thai giuong khong hop le!\n";
            return;
        }

        g->setTrangThai(tt);
        cout << "Cap nhat thanh cong!\n";
    }

    // Hien thi tinh trang giuong
    void tinhTrangGiuong() {
        cout << "\n===== TINH TRANG GIUONG =====\n";

        for (auto& it : dsGiuong) {
            Giuong* g = it.second;

            cout << "\nMa giuong: " << g->getMa();
            cout << "\nLoai: " << g->loaiGiuong();

            cout << "\nGia giuong: "
                 << fixed << setprecision(0)
                 << g->giaGiuongNgay() << " VND";

            cout << "\nTien an: "
                 << g->tienAn() << " VND";

            cout << "\nTrang thai: "
                 << (g->getTrangThai()
                     ? "Dang su dung" : "Con trong");

            cout << "\n---------------------------\n";
        }
    }

    // Thong ke cong suat
    void thongKeCongSuat() {
        int tong = dsGiuong.size();
        int dangDung = 0;

        for (auto& it : dsGiuong) {
            if (it.second->getTrangThai())
                dangDung++;
        }

        double congSuat = 0;

        if (tong > 0)
            congSuat = (double)dangDung / tong * 100;

        cout << "\n===== THONG KE CONG SUAT =====\n";
        cout << "Tong so giuong: " << tong << endl;
        cout << "Giuong dang su dung: " << dangDung << endl;
        cout << "Giuong con trong: " << tong - dangDung << endl;
        cout << "Cong suat: "
             << fixed << setprecision(2)
             << congSuat << "%\n";
    }
};
