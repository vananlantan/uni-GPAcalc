#include<iostream>
#include<fstream>
#include<sstream>
#include<string>
#include<vector>
#include<cmath>
#include<map>
using namespace std;

struct nganhHoc{
    string maNganh; // VD: IT1
    string tenNganh;// VD: Khoa hoc May tinh
    int tinChi;// VD: 132
};
struct MonHoc{
    string maMon;
    string tenMon;
    int Nam;
    int Ky;
    bool tinhGPA;
};
// Ket qua cua sinh vien o mot mon (du lieu nguoi dung nhap)
struct KetQua {
    string maMon;
    double trongSoCK;    // vd 0.6 nghia la QT 40% - CK 60%
    double diemGK;       // -1 = chua co
    double diemCK;       // -1 = chua thi
    double congTru;      // diem cong/tru chuyen can, tich cuc
    string mucTieu; // "" = khong dat muc tieu
};

struct HocKy {
    string ten;                 // vd: 20241
    vector<KetQua> dsMon;
};

struct SinhVien {
    string mssv;
    string hoTen;
    string maNganh;
    vector<HocKy> dsKy;
};

int main(){
    
    int MSSV;

}
