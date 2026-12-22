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
