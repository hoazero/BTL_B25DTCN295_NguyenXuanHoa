#include <iostream>
#include <vector>
#include <string>

using namespace std;

class Entity {
public:
    virtual void display() const = 0;
    virtual ~Entity() {}
};

class LopHoc : public Entity {
private:
    string maLop;
    string tenLop;
    string chuyenNganh;
    string phanLoai; // CNTT / ngoai ngu
public:
    LopHoc() {}
    LopHoc(const string &ma, const string &ten, const string &ch, const string &pl)
        : maLop(ma), tenLop(ten), chuyenNganh(ch), phanLoai(pl) {}

    const string& getMaLop() const { return maLop; }
    void setMaLop(const string &s) { maLop = s; }
    void setTenLop(const string &s) { tenLop = s; }
    void setChuyenNganh(const string &s) { chuyenNganh = s; }
    void setPhanLoai(const string &s) { phanLoai = s; }

    void display() const override {
        cout << "Ma lop: " << maLop
             << " | Ten lop: " << tenLop
             << " | Chuyen nganh: " << chuyenNganh
             << " | Phan loai: " << phanLoai << '\n';
    }
};

class SinhVien : public Entity {
private:
    string maSV;
    string tenSV;
    string ngaySinh; // dd/mm/yyyy
    string email;
    string sdt;
    string maLop; // lop cua sinh vien
public:
    SinhVien() {}
    SinhVien(const string &ma, const string &ten, const string &ns, const string &em, const string &phone, const string &ml)
        : maSV(ma), tenSV(ten), ngaySinh(ns), email(em), sdt(phone), maLop(ml) {}

    const string& getMaSV() const { return maSV; }
    void setMaSV(const string &s) { maSV = s; }
    void setTenSV(const string &s) { tenSV = s; }
    void setNgaySinh(const string &s) { ngaySinh = s; }
    void setEmail(const string &s) { email = s; }
    void setSdt(const string &s) { sdt = s; }
    const string& getMaLop() const { return maLop; }
    void setMaLop(const string &s) { maLop = s; }

    void display() const override {
        cout << "Ma SV: " << maSV
             << " | Ten: " << tenSV
             << " | Ngay sinh: " << ngaySinh
             << " | Email: " << email
             << " | SDT: " << sdt
             << " | Ma lop: " << maLop << '\n';
    }
};

int findLopIndex(const vector<LopHoc> &v, const string &ma) {
    for (size_t i = 0; i < v.size(); ++i) if (v[i].getMaLop() == ma) return (int)i;
    return -1;
}

int findSvIndex(const vector<SinhVien> &v, const string &ma) {
    for (size_t i = 0; i < v.size(); ++i) if (v[i].getMaSV() == ma) return (int)i;
    return -1;
}

void menuLop(vector<LopHoc> &lopList) {
    while (true) {
        cout << "\n===== QUAN LY LOP HOC =====\n";
        cout << "1. Hien thi\n2. Them moi\n3. Xoa\n4. Cap nhat\n0. Tro ve\nChon: ";
        int ch; if (!(cin >> ch)) { cin.clear(); cin.ignore(10000,'\n'); continue; }
        cin.ignore();
        if (ch == 0) break;
        if (ch == 1) {
            cout << "\n--- Danh sach lop ---\n";
            for (const auto &lp : lopList) lp.display();
        } else if (ch == 2) {
            string ma, ten, chn, pl;
            cout << "Nhap ma lop: "; getline(cin, ma);
            if (findLopIndex(lopList, ma) != -1) { cout << "Ma lop da ton tai\n"; continue; }
            cout << "Nhap ten lop: "; getline(cin, ten);
            cout << "Nhap chuyen nganh: "; getline(cin, chn);
            cout << "Nhap phan loai (CNTT/ngoai ngu): "; getline(cin, pl);
            lopList.emplace_back(ma, ten, chn, pl);
            cout << "Da them lop.\n";
        } else if (ch == 3) {
            string ma; cout << "Nhap ma lop can xoa: "; getline(cin, ma);
            int idx = findLopIndex(lopList, ma);
            if (idx == -1) { cout << "Khong tim thay ma lop\n"; }
            else { lopList.erase(lopList.begin()+idx); cout << "Da xoa.\n"; }
        } else if (ch == 4) {
            string ma; cout << "Nhap ma lop can cap nhat: "; getline(cin, ma);
            int idx = findLopIndex(lopList, ma);
            if (idx == -1) { cout << "Khong tim thay ma lop\n"; }
            else {
                string ten, chn, pl;
                cout << "Nhap ten lop moi: "; getline(cin, ten);
                cout << "Nhap chuyen nganh moi: "; getline(cin, chn);
                cout << "Nhap phan loai moi: "; getline(cin, pl);
                lopList[idx].setTenLop(ten);
                lopList[idx].setChuyenNganh(chn);
                lopList[idx].setPhanLoai(pl);
                cout << "Da cap nhat.\n";
            }
        } else cout << "Lua chon khong hop le\n";
    }
}

void menuSv(vector<SinhVien> &svList, const vector<LopHoc> &lopList) {
    while (true) {
        cout << "\n===== QUAN LY SINH VIEN =====\n";
        cout << "1. Hien thi\n2. Them moi\n3. Xoa\n4. Cap nhat\n0. Tro ve\nChon: ";
        int ch; if (!(cin >> ch)) { cin.clear(); cin.ignore(10000,'\n'); continue; }
        cin.ignore();
        if (ch == 0) break;
        if (ch == 1) {
            cout << "\n--- Danh sach sinh vien ---\n";
            for (const auto &sv : svList) sv.display();
        } else if (ch == 2) {
            string ma, ten, ns, em, phone, ml;
            cout << "Nhap ma SV: "; getline(cin, ma);
            if (findSvIndex(svList, ma) != -1) { cout << "Ma SV da ton tai\n"; continue; }
            cout << "Nhap ten SV: "; getline(cin, ten);
            cout << "Nhap ngay sinh (dd/mm/yyyy): "; getline(cin, ns);
            cout << "Nhap email: "; getline(cin, em);
            cout << "Nhap SDT: "; getline(cin, phone);
            cout << "Nhap ma lop: "; getline(cin, ml);
            
            svList.emplace_back(ma, ten, ns, em, phone, ml);
            cout << "Da them sinh vien.\n";
        } else if (ch == 3) {
            string ma; cout << "Nhap ma SV can xoa: "; getline(cin, ma);
            int idx = findSvIndex(svList, ma);
            if (idx == -1) { cout << "Khong tim thay ma SV\n"; }
            else { svList.erase(svList.begin()+idx); cout << "Da xoa.\n"; }
        } else if (ch == 4) {
            string ma; cout << "Nhap ma SV can cap nhat: "; getline(cin, ma);
            int idx = findSvIndex(svList, ma);
            if (idx == -1) { cout << "Khong tim thay ma SV\n"; }
            else {
                string ten, ns, em, phone, ml;
                cout << "Nhap ten moi: "; getline(cin, ten);
                cout << "Nhap ngay sinh moi: "; getline(cin, ns);
                cout << "Nhap email moi: "; getline(cin, em);
                cout << "Nhap SDT moi: "; getline(cin, phone);
                cout << "Nhap ma lop moi: "; getline(cin, ml);
                svList[idx].setTenSV(ten);
                svList[idx].setNgaySinh(ns);
                svList[idx].setEmail(em);
                svList[idx].setSdt(phone);
                svList[idx].setMaLop(ml);
                cout << "Da cap nhat.\n";
            }
        } else cout << "Lua chon khong hop le\n";
    }
}

int main() {
    vector<LopHoc> lopList;
    vector<SinhVien> svList;

    lopList.emplace_back("L01", "Khoa hoc may tinh 1", "CNTT", "CNTT");
    lopList.emplace_back("L02", "Tieng Anh co ban", "Ngoai ngu", "ngoai ngu");
    svList.emplace_back("SV01", "Nguyen xuan Hoa", "29/07/2007", "h@gmail.com", "0123456789", "L01");

    while (true) {
        cout << "\n===== HE THONG QUAN LY (KHONG DAU) =====\n";
        cout << "1. Quan ly lop hoc\n2. Quan ly sinh vien\n0. Thoat\nChon: ";
        int ch; if (!(cin >> ch)) { cin.clear(); cin.ignore(10000,'\n'); continue; }
        cin.ignore();
        if (ch == 0) break;
        if (ch == 1) menuLop(lopList);
        else if (ch == 2) menuSv(svList, lopList);
        else cout << "Lua chon khong hop le\n";
    }

    cout << "Thoat chuong trinh.\n";
    return 0;
}
