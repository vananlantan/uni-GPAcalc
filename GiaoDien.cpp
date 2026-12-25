#include "GiaoDien.h"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdlib>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <vector>

#include "DocGhi.h"
#include "Struct.h"
#include "TinhDiem.h"

using namespace std;

namespace {
    string vietHoa(const string& s) {
        string kq = s;
        for (size_t i = 0; i < kq.size(); i++) {
            kq[i] = static_cast<char>(toupper(static_cast<unsigned char>(kq[i])));
        }
        return kq;
    }
    bool docSo(string s, double& kq) {
        s = trim(s);
        replace(s.begin(), s.end(), ',', '.');
        if (s.empty()) return false;
        istringstream iss(s);
        double v;
        char thua;
        if (!(iss >> v) || (iss >> thua)) return false;
        kq = v;
        return true;
    }

    bool laChuoiSo(const string& s) {
        if (s.empty()) return false;
        for (size_t i = 0; i < s.size(); i++) {
            if (!isdigit(static_cast<unsigned char>(s[i]))) return false;
        }
        return true;
    }

    string inDiem(double x) {
        if (x < 0.0) return "-";
        if (fabs(x) < 1e-9) x = 0.0;
        ostringstream ss;
        ss << fixed << setprecision(1) << x;
        return ss.str();
    }

    string inGPA(double x) {
        if (fabs(x) < 1e-9) x = 0.0;
        ostringstream ss;
        ss << fixed << setprecision(2) << x;
        return ss.str();
    }

    string tenfile_Mon(const string& maNganh) {
        return "txt/monhoc_" + maNganh + ".txt";
    }

    string tenfile_SV(const string& mssv) {
        return FOLDER + "sinhvien_" + mssv + ".txt";
    }

    string tenfile_BaoCao(const string& mssv) {
        return FOLDER + "baocao_" + mssv + ".txt";
    }
    double chuanHoaTrongSo(double w) {
        if (w < 0.0) return 0.0;
        if (w > 1.0) return 1.0;
        return w;
    }
    double tinhQT(const KetQuaMon& k) {
        if (k.diemGK < 0.0) return -1.0;
        double qt = k.diemGK + k.diemCC;
        if (qt < 0.0) qt = 0.0;
        if (qt > 10.0) qt = 10.0;
        return qt;
    }

    double tinhHPTuQTvaCK(double qt, double ck, double w) {
        w = chuanHoaTrongSo(w);
        return qt * (1.0 - w) + ck * w;
    }
    double tinhHP(const KetQuaMon& k) {
        if (k.diemGK < 0.0 || k.diemCK < 0.0) return -1.0;
        return tinhHPTuQTvaCK(tinhQT(k), k.diemCK, k.trongSoCK);
    }

    bool timMucDiemTheoChu(const string& chu, const vector<MucDiem>& bang, MucDiem& mucOut) {
        string key = vietHoa(trim(chu));
        for (size_t i = 0; i < bang.size(); i++) {
            if (vietHoa(bang[i].chu) == key) {
                mucOut = bang[i];
                return true;
            }
        }
        return false;
    }

    bool laChuHopLe(const string& chu, const vector<MucDiem>& bang) {
        MucDiem tmp;
        return timMucDiemTheoChu(chu, bang, tmp);
    }

double timCKToiThieu(const KetQuaMon& k, const vector<MucDiem>& bang) {
    if (k.diemGK < 0.0) return -1.0;

    MucDiem mucTarget;
    if (!timMucDiemTheoChu(k.mucTieu, bang, mucTarget)) return -1.0;

    KetQuaMon kTam = k;
    for (int i = 0; i <= 100; i++) {
        kTam.diemCK = i / 10.0;
        string chu;
        double he4 = 0.0;
        if (!tinhDiemHP(kTam, bang, chu, he4)) continue;

        MucDiem mucDat;
        if (timMucDiemTheoChu(chu, bang, mucDat) &&
            mucDat.diemMin + 1e-9 >= mucTarget.diemMin) {
            return kTam.diemCK;
        }
    }
    return -1.0;
}
    int timNganh(const vector<Nganh>& ds, const string& ma) {
        for (size_t i = 0; i < ds.size(); i++) {
            if (ds[i].ma == ma) return static_cast<int>(i);
        }
        return -1;
    }
    int timMonTrongKy(const HocKy& ky, const string& maMon) {
        for (size_t i = 0; i < ky.dsMon.size(); i++) {
            if (ky.dsMon[i].maMon == maMon) return static_cast<int>(i);
        }
        return -1;
    }
    void inDanhSachNganh(const vector<Nganh>& ds) {
        cout << left << setw(10) << "Ma" << setw(40) << "Ten nganh" << "Tong TC\n";
        for (size_t i = 0; i < ds.size(); i++) {
            cout << left << setw(10) << ds[i].ma << setw(40) << ds[i].ten << ds[i].tongTC << "\n";
        }
    }

    string nhapMaNganh(const vector<Nganh>& ds, bool choPhepThoat) {
        while (true) {
            string ma = vietHoa(nhapchuoi(choPhepThoat
                                              ? "Nhap ma nganh (Enter de quay lai): "
                                              : "Nhap ma nganh: "));
            if (ma.empty() && choPhepThoat) return "";
            if (timNganh(ds, ma) >= 0) return ma;
            cout << "  -> Ma nganh khong hop le, nhap lai.\n";
        }
    }

    KetQuaMon taoKetQuaMoi(const string& maMon) {
        KetQuaMon k;
        k.maMon = maMon;
        k.trongSoCK = 0.5;
        k.diemGK = -1.0;
        k.diemCK = -1.0;
        k.diemCC = 0.0;
        k.mucTieu = "";
        return k;
    }

    bool soSanhKy(const HocKy& a, const HocKy& b) {
        return a.ten < b.ten;
    }

    bool maKyHopLe(const string& ten) {
        return ten.size() == 5 && laChuoiSo(ten) &&
               (ten[4] == '1' || ten[4] == '2' || ten[4] == '3');
    }

    void inBangKy(ostream& out, const HocKy& ky, const DuLieu& dl) {
        if (ky.dsMon.empty()) {
            out << "(chua co mon nao)\n";
            return;
        }
        bool coMonKhongTinhGPA = false;
        out << left << setw(9) << "Ma mon" << setw(30) << "Ten mon"
            << right << setw(4) << "TC" << setw(5) << "%CK"
            << setw(6) << "QT" << setw(6) << "CK"
            << setw(6) << "HP" << setw(5) << "Chu" << setw(9) << "MucTieu" << "\n";

        for (size_t i = 0; i < ky.dsMon.size(); i++) {
            const KetQuaMon& k = ky.dsMon[i];
            map<string, MonHoc>::const_iterator it = dl.dsMon.find(k.maMon);
            string ten = (it != dl.dsMon.end()) ? it->second.ten : "(khong ro)";
            int tc = (it != dl.dsMon.end()) ? it->second.tinChi : 0;
            bool tinhGPAFlag = (it != dl.dsMon.end()) ? it->second.TinhGPA : false;
            if (!tinhGPAFlag) coMonKhongTinhGPA = true;
            if (ten.size() > 28) ten = ten.substr(0, 27) + ".";

            ostringstream tcStr;
            tcStr << tc;
            if (it != dl.dsMon.end() && !tinhGPAFlag) tcStr << "*";

            string chuOut = "-";
            double he4Out = 0.0;
            bool duDiem = tinhDiemHP(k, dl.bangDiem, chuOut, he4Out);
            double qt = tinhQT(k);
            double hp = duDiem ? tinhHP(k) : -1.0;

            out << left << setw(9) << k.maMon << setw(30) << ten
                << right << setw(4) << tcStr.str()
                << setw(5) << static_cast<int>(chuanHoaTrongSo(k.trongSoCK) * 100.0 + 0.5)
                << setw(6) << inDiem(qt)
                << setw(6) << inDiem(k.diemCK)
                << setw(6) << inDiem(hp)
                << setw(5) << (duDiem ? chuOut : "-")
                << setw(9) << (k.mucTieu.empty() ? "-" : k.mucTieu) << "\n";
        }

        if (coMonKhongTinhGPA) {
            out << "  (Ghi chu: dau * la mon khong tinh GPA)\n";
        }
    }

    int chonKy(DuLieu& dl, bool choPhepTaoMoi) {
        vector<HocKy>& dsKy = dl.sv.dsKy;
        if (dsKy.empty() && !choPhepTaoMoi) {
            cout << "Chua co hoc ky nao. Hay nhap diem o chuc nang 2 truoc.\n";
            return -1;
        }
        if (!dsKy.empty()) {
            cout << "Cac hoc ky da co:";
            for (size_t i = 0; i < dsKy.size(); i++) cout << " " << dsKy[i].ten;
            cout << "\n";
        }

        string ten = nhapchuoi("Nhap hoc ky (vd 20241, 20242, 20243; Enter de quay lai): ");
        if (ten.empty()) return -1;

        for (size_t i = 0; i < dsKy.size(); i++) {
            if (dsKy[i].ten == ten) return static_cast<int>(i);
        }

        if (!choPhepTaoMoi) {
            cout << "Khong co hoc ky " << ten << ".\n";
            return -1;
        }
        if (!maKyHopLe(ten)) {
            cout << "  -> Ma hoc ky gom 5 chu so, ky cuoi la 1, 2 hoac 3 (vd 20241).\n";
            return -1;
        }

        HocKy kyMoi;
        kyMoi.ten = ten;
        if (YesNo("Hoc ky moi. Them san cac mon theo chuong trinh dao tao?")) {
            int nam = nhapInt("  Nam hoc theo CTDT (1-5): ", 1, 5);
            int ky = nhapInt("  Ky hoc trong nam (1-2): ", 1, 2);
            for (map<string, MonHoc>::iterator it = dl.dsMon.begin(); it != dl.dsMon.end(); ++it) {
                if (it->second.nam == nam && it->second.ky == ky) {
                    kyMoi.dsMon.push_back(taoKetQuaMoi(it->first));
                }
            }
            cout << "  Da them " << kyMoi.dsMon.size() << " mon.\n";
        }

        dsKy.push_back(kyMoi);
        sort(dsKy.begin(), dsKy.end(), soSanhKy);
        for (size_t i = 0; i < dsKy.size(); i++) {
            if (dsKy[i].ten == ten) return static_cast<int>(i);
        }
        return -1;
    }

    string nhapMucTieu(const vector<MucDiem>& bang) {
        while (true) {
            string s = vietHoa(nhapchuoi("Muc tieu diem chu (vd B+, A; bo trong neu khong co): "));
            if (s.empty() || (laChuHopLe(s, bang) && s != "F")) return s;
            cout << "  -> Diem chu khong hop le.\n";
        }
    }

    double nhapGPAMucTieu(const vector<MucDiem>& bang) {
        while (true) {
            string s = vietHoa(nhapchuoi("GPA muc tieu (diem chu vd B+, hoac so he 4 vd 3.2): "));
            MucDiem muc;
            if (timMucDiemTheoChu(s, bang, muc) && vietHoa(muc.chu) != "F" && muc.he4 > 0.0) {
                return muc.he4;
            }
            double x;
            if (docSo(s, x) && x > 0.0 && x <= 4.0) return x;
            cout << "  -> Khong hop le. Nhap diem chu (tru F) hoac so trong (0, 4].\n";
        }
    }

    void hienKetQuaMon(const KetQuaMon& k, const vector<MucDiem>& bang) {
        double qt = tinhQT(k);
        cout << "\n  >> KET QUA:\n";
        if (qt < 0.0) {
            cout << "  Chua co diem giua ky nen chua tinh duoc diem QT / diem HP.\n";
            return;
        }
        cout << "  Diem qua trinh (GK + CC, gioi han 0..10): " << inDiem(qt) << "\n";

        string chu;
        double he4 = 0.0;
        if (tinhDiemHP(k, bang, chu, he4)) {
            double hp = tinhHP(k);
            cout << "  Diem hoc phan: " << inDiem(hp) << " -> " << chu
                 << " (he 4: " << inDiem(he4) << ")\n";
            if (k.diemCK < 3.0) {
                cout << "  Luu y: bi diem liet (F) do diem cuoi ky < 3.0.\n";
            }
            if (!k.mucTieu.empty()) {
                MucDiem mucTarget;
                if (timMucDiemTheoChu(k.mucTieu, bang, mucTarget)) {
                    bool dat = (vietHoa(chu) != "F" && he4 + 1e-9 >= mucTarget.he4);
                    cout << "  Muc tieu " << k.mucTieu << ": "
                         << (dat ? "DA DAT" : "KHONG DAT") << "\n";
                }
            }
        } else {
            KetQuaMon kMax = k;
            kMax.diemCK = 10.0;
            string chuMax = "F";
            double he4Max = 0.0;
            tinhDiemHP(kMax, bang, chuMax, he4Max);
            cout << "  Neu CK = 10, diem HP toi da: " << inDiem(tinhHP(kMax))
                 << " -> " << chuMax << "\n";
            if (!k.mucTieu.empty()) {
                double ck = timCKToiThieu(k, bang);
                if (ck < 0.0) {
                    cout << "  Muc tieu " << k.mucTieu
                         << ": KHONG KHA THI (du CK = 10 van chua du).\n";
                } else {
                    cout << "  Muc tieu " << k.mucTieu
                         << ": can dat diem cuoi ky >= " << inDiem(ck) << "\n";
                }
            }
        }
    }
} // namespace

string nhapchuoi(const string& hienthi) {
    cout << hienthi;
    string s;
    if (!getline(cin, s)) {
        cout << "\nKet thuc chuong trinh.\n";
        exit(0);
    }
    return trim(s);
}

double nhapso(const string& hienthi, double mins, double maxs) {
    while (true) {
        string s = nhapchuoi(hienthi);
        double x;
        if (docSo(s, x) && x >= mins && x <= maxs) return x;
        cout << "  -> Khong hop le. Nhap so tu " << mins << " den " << maxs << ".\n";
    }
}

int nhapInt(const string& hienthi, int mins, int maxs) {
    while (true) {
        double x = nhapso(hienthi, mins, maxs);
        if (floor(x) == x) return static_cast<int>(x);
        cout << "  -> Hay nhap so nguyen.\n";
    }
}

double nhapdiem(const string& hienthi) {
    while (true) {
        string s = nhapchuoi(hienthi + " (bo trong neu chua co): ");
        if (s.empty()) return -1.0;
        double x;
        if (docSo(s, x) && x >= 0.0 && x <= 10.0) return x;
        cout << "  -> Diem phai trong khoang 0 den 10.\n";
    }
}

bool YesNo(const string& thongBao) {
    while (true) {
        string s = vietHoa(nhapchuoi(thongBao + " (c/k): "));
        if (s == "C" || s == "CO" || s == "Y" || s == "YES") return true;
        if (s == "K" || s == "KHONG" || s == "N" || s == "NO") return false;
        cout << "  -> Chi nhap c (co) hoac k (khong).\n";
    }
}

bool LogIn(DuLieu& dl) {
    cout << "===== CHUONG TRINH TINH DIEM VA LAP KE HOACH HOC TAP =====\n";

    if (dl.dsNganh.empty()) {
        cout << "LOI: khong doc duoc danh sach nganh (txt/nganh.txt).\n";
        return false;
    }
    if (dl.bangDiem.empty()) {
        cout << "LOI: khong doc duoc bang quy doi diem (txt/quydinh.txt).\n";
        return false;
    }

    string mssv;
    while (true) {
        mssv = nhapchuoi("Nhap MSSV: ");
        if (laChuoiSo(mssv) && mssv.size() >= 6 && mssv.size() <= 10) break;
        cout << "  -> MSSV chi gom 6-10 chu so (vd 20231234).\n";
    }

    if (docSV(mssv, dl.sv)) {
        sort(dl.sv.dsKy.begin(), dl.sv.dsKy.end(), soSanhKy);
        cout << "Chao " << dl.sv.hoTen << "! Da tai " << dl.sv.dsKy.size()
             << " hoc ky tu file " << tenfile_SV(mssv) << ".\n";
    } else {
        cout << "Chua co ho so, tao ho so moi.\n";
        dl.sv = SinhVien();
        dl.sv.mssv = mssv;
        string ten;
        do {
            ten = nhapchuoi("Ho ten: ");
        } while (ten.empty());
        replace(ten.begin(), ten.end(), '|', ' ');
        dl.sv.hoTen = ten;
        inDanhSachNganh(dl.dsNganh);
        dl.sv.maNganh = nhapMaNganh(dl.dsNganh, false);
    }

    dl.dsMon = docmonhoc(tenfile_Mon(dl.sv.maNganh));
    if (dl.dsMon.empty()) {
        cout << "LOI: khong doc duoc " << tenfile_Mon(dl.sv.maNganh) << ".\n";
        return false;
    }
    return true;
}

void MainMenu(DuLieu& dl) {
    while (true) {
        cout << "\n================ MENU ================\n"
             << "1. Tra cuu nganh va hoc phan\n"
             << "2. Nhap diem / du doan diem hoc phan\n"
             << "3. Du doan GPA hoc ky (khi chua du mon)\n"
             << "4. Tinh GPA hoc ky (khi da du mon)\n"
             << "5. Tong ket CPA va xuat bao cao\n"
             << "0. Luu va thoat\n";
        int chon = nhapInt("Chon: ", 0, 5);
        switch (chon) {
            case 1: chucnang1(dl); break;
            case 2: chucnang2(dl); break;
            case 3: chucnang3(dl); break;
            case 4: chucnang4(dl); break;
            case 5: chucnang5(dl); break;
            case 0:
                if (ghiSV(dl.sv)) {
                    cout << "Da luu vao " << tenfile_SV(dl.sv.mssv) << ". Tam biet!\n";
                } else {
                    cout << "LOI: khong luu duoc file " << tenfile_SV(dl.sv.mssv) << "!\n";
                }
                return;
        }
    }
}

void chucnang1(DuLieu& dl) {
    cout << "\n=== TRA CUU NGANH VA HOC PHAN ===\n";
    inDanhSachNganh(dl.dsNganh);
    string ma = nhapMaNganh(dl.dsNganh, true);
    if (ma.empty()) return;

    map<string, MonHoc> dsMon = docmonhoc(tenfile_Mon(ma));
    if (dsMon.empty()) {
        cout << "Chua co du lieu mon hoc cua nganh " << ma
             << " (" << tenfile_Mon(ma) << ").\n";
        return;
    }

    int nam = nhapInt("Nam hoc (1-5, 0 de xem tat ca): ", 0, 5);
    int ky = nhapInt("Ky hoc (1-2, 0 de xem tat ca): ", 0, 2);

    vector<MonHoc> loc;
    for (map<string, MonHoc>::const_iterator it = dsMon.begin(); it != dsMon.end(); ++it) {
        bool khopNam = (nam == 0 || it->second.nam == nam);
        bool khopKy = (ky == 0 || it->second.ky == ky);
        if (khopNam && khopKy) loc.push_back(it->second);
    }

    if (loc.empty()) {
        cout << "Khong co hoc phan nao phu hop dieu kien loc.\n";
        return;
    }

    int tongTC = 0;
    cout << "\nHoc phan nganh " << ma << ":\n";
    cout << left << setw(9) << "Ma mon" << setw(34) << "Ten mon"
         << setw(4) << "TC" << setw(5) << "Nam" << setw(4) << "Ky" << "Tinh GPA\n";
    for (size_t i = 0; i < loc.size(); i++) {
        string ten = loc[i].ten;
        if (ten.size() > 32) ten = ten.substr(0, 31) + ".";
        cout << left << setw(9) << loc[i].ma << setw(34) << ten
             << setw(4) << loc[i].tinChi
             << setw(5) << loc[i].nam
             << setw(4) << loc[i].ky
             << (loc[i].TinhGPA ? "Co" : "Khong") << "\n";
        tongTC += loc[i].tinChi;
    }
    cout << "Tong: " << loc.size() << " hoc phan, " << tongTC << " tin chi.\n";
}

void chucnang2(DuLieu& dl) {
    cout << "\n=== NHAP DIEM / DU DOAN DIEM HOC PHAN ===\n";
    int idx = chonKy(dl, true);
    if (idx < 0) return;

    while (true) {
        HocKy& ky = dl.sv.dsKy[idx];
        cout << "\n--- Hoc ky " << ky.ten << " ---\n";
        inBangKy(cout, ky, dl);

        string ma = vietHoa(nhapchuoi(
            "\nNhap ma mon de nhap/sua (go XOA de xoa mon, Enter de quay lai): "));
        if (ma.empty()) return;

        if (ma == "XOA") {
            string maXoa = vietHoa(nhapchuoi("Nhap ma mon muon xoa khoi ky " + ky.ten + ": "));
            int vtXoa = timMonTrongKy(ky, maXoa);
            if (vtXoa < 0) {
                cout << "  -> Khong tim thay mon " << maXoa << " trong hoc ky nay.\n";
            } else if (YesNo("Xac nhan xoa mon " + maXoa + "?")) {
                ky.dsMon.erase(ky.dsMon.begin() + vtXoa);
                cout << "  Da xoa mon " << maXoa << ".\n";
            }
            continue;
        }

        map<string, MonHoc>::const_iterator it = dl.dsMon.find(ma);
        if (it == dl.dsMon.end()) {
            cout << "  -> Ma mon khong co trong chuong trinh dao tao nganh "
                 << dl.sv.maNganh << ".\n";
            continue;
        }

        int vt = timMonTrongKy(ky, ma);
        bool monMoi = (vt < 0);
        if (monMoi) {
            ky.dsMon.push_back(taoKetQuaMoi(ma));
            vt = static_cast<int>(ky.dsMon.size()) - 1;
        }
        KetQuaMon& k = ky.dsMon[vt];

        cout << "\n-- " << it->second.ma << " " << it->second.ten
             << " (" << it->second.tinChi << " TC)\n";
        if (!it->second.TinhGPA) {
            cout << "  (Luu y: mon nay khong tinh vao GPA/CPA)\n";
        }
        if (!monMoi) {
            cout << "  Hien tai: %CK=" << static_cast<int>(k.trongSoCK * 100.0 + 0.5)
                 << " | GK=" << inDiem(k.diemGK)
                 << " | CC=" << k.diemCC
                 << " | CK=" << inDiem(k.diemCK)
                 << " | MucTieu=" << (k.mucTieu.empty() ? "-" : k.mucTieu) << "\n";
        }

        double ptCK = nhapso("Trong so cuoi ky, % (vd 50, 60, 70): ", 0, 100);
        k.trongSoCK = ptCK / 100.0;
        k.diemGK = nhapdiem("Diem giua ky");
        k.diemCC = nhapso("Diem cong/tru chuyen can (-5 den 5, 0 neu khong co): ", -5, 5);
        k.diemCK = nhapdiem("Diem cuoi ky");
        k.mucTieu = nhapMucTieu(dl.bangDiem);

        hienKetQuaMon(k, dl.bangDiem);
    }
}

void chucnang3(DuLieu& dl) {
    cout << "\n=== DU DOAN GPA HOC KY ===\n";
    int idx = chonKy(dl, false);
    if (idx < 0) return;

    const HocKy& ky = dl.sv.dsKy[idx];
    ThongKeKy tk = thongKeKy(ky, dl.dsMon, dl.bangDiem);

    if (tk.tcDaCo + tk.tcConLai == 0) {
        cout << "Hoc ky " << ky.ten << " khong co mon nao tinh GPA.\n";
        return;
    }

    cout << "TC da co diem: " << tk.tcDaCo << " | TC chua co diem: " << tk.tcConLai
         << " (" << tk.soMonChuaCo << " mon)\n";
    if (tk.tcDaCo > 0) {
        cout << "GPA tam tinh (cac mon da co diem): " << inGPA(tinhGPA(tk)) << "\n";
    }

    if (tk.tcConLai == 0) {
        cout << "Tat ca mon tinh GPA da co diem. Hay dung chuc nang 4 de xem GPA ky.\n";
        return;
    }

    cout << "Cac mon chua co du diem (tinh GPA):";
    for (size_t i = 0; i < ky.dsMon.size(); i++) {
        const KetQuaMon& k = ky.dsMon[i];
        map<string, MonHoc>::const_iterator it = dl.dsMon.find(k.maMon);
        if (it == dl.dsMon.end() || !it->second.TinhGPA) continue;
        string chuTmp;
        double he4Tmp = 0.0;
        if (!tinhDiemHP(k, dl.bangDiem, chuTmp, he4Tmp)) {
            cout << " " << k.maMon << "(" << it->second.tinChi << "TC)";
        }
    }
    cout << "\n";

    double mucTieu = nhapGPAMucTieu(dl.bangDiem);
    double can = diemCanDat(tk, mucTieu);

    cout << "\n  >> KET QUA:\n";
    if (can > 4.0 + 1e-9) {
        int tongTC = tk.tcDaCo + tk.tcConLai;
        double gpaMax = (tk.tongDiem + 4.0 * tk.tcConLai) / tongTC;
        cout << "  KHONG KHA THI: cac mon con lai can trung binh " << inGPA(can) << " (> 4.0).\n"
             << "  GPA toi da co the dat neu cac mon con lai deu dat 4.0: " << inGPA(gpaMax) << "\n";
    } else if (can <= 0.0 + 1e-9) {
        cout << "  CHAC CHAN DAT muc tieu GPA " << inGPA(mucTieu)
             << " voi so diem da co (can luu y khong bi no mon neu muon tich luy TC).\n";
    } else {
        cout << "  KHA THI: cac mon con lai (" << tk.tcConLai << " TC) can trung binh he 4 >= "
             << inGPA(can) << ",\n  tuong duong moi mon dat it nhat "
             << chuCanDat(can, dl.bangDiem) << ".\n";
    }
}

void chucnang4(DuLieu& dl) {
    cout << "\n=== TINH GPA HOC KY ===\n";
    int idx = chonKy(dl, false);
    if (idx < 0) return;

    const HocKy& ky = dl.sv.dsKy[idx];
    cout << "\n--- Hoc ky " << ky.ten << " ---\n";
    inBangKy(cout, ky, dl);

    ThongKeKy tk = thongKeKy(ky, dl.dsMon, dl.bangDiem);
    if (tk.soMonChuaCo > 0) {
        cout << "\nCon " << tk.soMonChuaCo
             << " mon tinh GPA chua du diem (GK hoac CK) nen chua tinh duoc GPA chinh thuc.\n"
             << "Hay nhap tiep o chuc nang 2, hoac dung chuc nang 3 de du doan.\n";
        return;
    }
    if (tk.tcDaCo == 0) {
        cout << "\nHoc ky nay khong co mon nao tinh GPA.\n";
        return;
    }

    cout << "\nGPA hoc ky " << ky.ten << ": " << inGPA(tinhGPA(tk)) << "\n"
         << "TC dat: " << (tk.tcDaCo - tk.tcTruot) << "/" << tk.tcDaCo
         << " | TC truot: " << tk.tcTruot << "\n";
}

void print_tongket(ostream& ofs, const DuLieu& dl) {
    const SinhVien& sv = dl.sv;
    int vt = timNganh(dl.dsNganh, sv.maNganh);
    int tongTCNganh = (vt >= 0) ? dl.dsNganh[vt].tongTC : 0;

    ofs << "===== BAO CAO HOC TAP =====\n"
        << "MSSV: " << sv.mssv << " | Ho ten: " << sv.hoTen
        << " | Nganh: " << sv.maNganh
        << (vt >= 0 ? " - " + dl.dsNganh[vt].ten : "") << "\n";

    for (size_t i = 0; i < sv.dsKy.size(); i++) {
        const HocKy& ky = sv.dsKy[i];
        ThongKeKy tk = thongKeKy(ky, dl.dsMon, dl.bangDiem);
        ofs << "\n--- Hoc ky " << ky.ten << " ---\n";
        inBangKy(ofs, ky, dl);
        ofs << "GPA ky: " << (tk.tcDaCo > 0 ? inGPA(tinhGPA(tk)) : "-");
        if (tk.soMonChuaCo > 0) {
            ofs << " (tam tinh, con " << tk.soMonChuaCo << " mon chua co diem)";
        }
        ofs << " | TC dat: " << (tk.tcDaCo - tk.tcTruot) << "/" << tk.tcDaCo << "\n";
    }

    TongKetSV t = tinhTongKet(sv, dl.dsMon, dl.bangDiem);
    ofs << "\nCPA: " << inGPA(t.cpa)
        << " | TC tich luy: " << t.tinChiTichLuy << "/" << tongTCNganh << "\n";

    if (!t.dsMonNo.empty()) {
        ofs << "Mon dang no (F, chua hoc lai dat):\n";
        for (size_t i = 0; i < t.dsMonNo.size(); i++) {
            const string& maMon = t.dsMonNo[i];
            map<string, MonHoc>::const_iterator it = dl.dsMon.find(maMon);
            ofs << "  - " << maMon;
            if (it != dl.dsMon.end()) {
                ofs << ": " << it->second.ten << " (" << it->second.tinChi << " TC)";
            }
            ofs << "\n";
        }
    }
}

void chucnang5(DuLieu& dl) {
    cout << "\n";
    if (dl.sv.dsKy.empty()) {
        cout << "Chua co hoc ky nao.\n";
        return;
    }
    print_tongket(cout, dl);
    string tenFile = tenfile_BaoCao(dl.sv.mssv);
    if (!YesNo("\nBan co muon xuat bao cao ra file " + tenFile + "?")) return;

    ofstream f(tenFile.c_str());
    if (!f) {
        cout << "LOI: khong mo duoc file " << tenFile << " de ghi.\n";
        return;
    }
    print_tongket(f, dl);
    f.close();
    if (f.fail()) {
        cout << "LOI: ghi file " << tenFile << " that bai.\n";
    } else {
        cout << "Da xuat bao cao ra file " << tenFile << ".\n";
    }
}