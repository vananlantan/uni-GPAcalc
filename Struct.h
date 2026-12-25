#pragma once

#include<iostream>
#include<string>
#include<map>
#include<vector>
using namespace std;

struct Nganh{
    string ma, ten;
    int tongTC;
};
struct MonHoc{
    string ma, ten;
    int tinChi, nam, ky;
    bool TinhGPA;
};
struct MucDiem{
    string chu;
    double diemMin, he4;
};
struct KetQuaMon{
    string maMon;
    double trongSoCK;
    double diemGK;
    double diemCK;
    double diemCC; // diem chuyen can hoc tap
    string mucTieu;
};
struct HocKy{
    string ten;
    vector<KetQuaMon> dsMon;
};
struct SinhVien{
    string mssv, hoTen, maNganh;
    vector<HocKy> dsKy;
};
struct DuLieu{
    vector<Nganh> dsNganh;
    SinhVien sv;
    map<string, MonHoc> dsMon;
    vector<MucDiem> bangDiem;
};
struct ThongKeKy{
    int tcDaCo, tcConLai, tcTruot, soMonChuaCo;
    double tongDiem;
};

struct TongKetSV {
    double cpa = 0.0;               
    int tinChiTichLuy = 0;          
    vector<string> dsMonNo;         
};