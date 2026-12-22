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
