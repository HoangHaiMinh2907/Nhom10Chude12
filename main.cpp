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
