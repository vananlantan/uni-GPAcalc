#include<iostream>
#include<sstream>
#include<fstream>
#include<iomanip> //-> setprecision
#include<algorithm> // -> stable_sort
#include <cstdio> // remove, rename
#include <cctype> //-> isspace
#include<vector>
#include<map>

#include"DocGhi.h"
#include "Struct.h"

using namespace std;
const string FOLDER = "";

namespace{
    bool StrtoInt(const string& s, int& kq){
        string t = trim(s);
        if(t.empty()) return false;
        istringstream iss(t);
        int v;
        char thua;
        if(!(iss >> v) || (iss >> thua)) return false;
        kq = v;
        return true;
    }
    bool StrtoDouble(const string& s, double& kq){
        string t = trim(s);
        if(t.empty()) return false;
        istringstream iss(t);
        double v;
        char thua;
        if(!(iss >> v) || (iss >> thua)) return false;
        kq = v;
        return true;
    }

    bool readLine(const string& tenfile, vector<string>& cacDong){
        ifstream in(tenfile.c_str());
        if(!in) return false;
        string buffer;
        while(getline(in, buffer)){
            buffer = trim(buffer);
            if(!buffer.empty()) cacDong.push_back(buffer);
        }
        return true;
    }
    bool mssvHopLe(const string& mssv){
        if(mssv.empty()) return false;
        for(size_t i = 0; i < mssv.size(); i++){
            char ch = (char)mssv[i];
            if(ch < '0' || ch > '9') return false;
        }
        return true;
    }
    string tenfileSV(const string& mssv){
        return FOLDER + "sinhvien_" + mssv + ".txt";
    }

    string lamSach(string s){
        for(size_t i = 0; i < s.size(); i++){
            if(s[i] == '|' || s[i] == '\n' || s[i] == '\r') s[i] = ' ';
           
        } return s;
    }

    string NumToString(double x){
        ostringstream os;
        os << setprecision(10) << x;
        return os.str();
    }
    bool sortDiemMin(const MucDiem& a, const MucDiem&b){
        return a.diemMin > b.diemMin;
    }
}
    string trim(const string &s){
        size_t dau = 0;
        size_t cuoi = s.length();
        while(dau < cuoi && isspace((char)s[dau])) dau++;
        while(cuoi > dau && isspace((char)s[cuoi - 1])) cuoi--;
        return s.substr(dau, cuoi - dau);
    };

vector<string> tachchuoi(const string& s, char c){
    vector<string> kq;
    size_t dau = 0;
    while(true){
        size_t vt = s.find(c, dau);
        if(vt == string::npos){
            kq.push_back(s.substr(dau));
            break;
        }
        kq.push_back(s.substr(dau, vt - dau));
        dau = vt + 1;
    }
    return kq;
}

vector<Nganh> docnganh(const string& tenfile){
    vector<Nganh> ds;
    vector<string> cacDong;
    if(!readLine(tenfile, cacDong)) return ds;
    for(size_t i = 0; i < cacDong.size(); i++){
        vector<string> f = tachchuoi(cacDong[i], '|');
        if(f.size() < 3) continue;
        Nganh n;
        n.ma = trim(f[0]);
        n.ten = trim(f[1]);
        if(n.ma.empty() || !StrtoInt(f[2], n.tongTC)) continue;
        if(n.ten.empty()|| !StrtoInt(f[2], n.tongTC)) continue;
        ds.push_back(n);
    }
    return ds;
}
map<string, MonHoc> docmonhoc(const string& tenfile){
    map<string, MonHoc> ds;
    vector<string> cacDong;
    if(!readLine(tenfile, cacDong)) return ds;
    for(size_t i = 0; i < cacDong.size(); i++){
        vector<string> f = tachchuoi(cacDong[i], '|');
        if(f.size() < 6) continue;
        MonHoc m;
        m.ma = trim(f[0]);
        m.ten = trim(f[1]);
        int gpa;
        if(m.ma.empty() || !StrtoInt(f[2], m.tinChi) || !StrtoInt(f[3], m.nam) || !StrtoInt(f[4], m.ky) || !StrtoInt(f[5], gpa) || (gpa != 0 && gpa != 1)) continue;
        m.TinhGPA = (gpa != 0);
        ds[m.ma] = m;
    }
    return ds;
}

vector<MucDiem> docQuyDinh(const string& tenfile){
    vector<MucDiem> ds;
    vector<string> cacDong;
    if(!readLine(tenfile, cacDong)) return ds;
    for(size_t i = 0; i < cacDong.size(); i++){
        vector<string> f = tachchuoi(cacDong[i], '|');
        if(f.size() < 3) continue;
        MucDiem m;
        m.chu = trim(f[0]);
        if(m.chu.empty() || !StrtoDouble(f[1], m.diemMin) || !StrtoDouble(f[2], m.he4)) continue;
        ds.push_back(m);
    }
    stable_sort(ds.begin(), ds.end(), sortDiemMin);
    return ds;
}

bool ghiSV(const SinhVien& sv){
    if(!mssvHopLe(sv.mssv)) return false;
    const string dich = tenfileSV(sv.mssv);
    const string tam = dich + ".tmp";
    ofstream ofs(tam.c_str());
    if(!ofs) return false;
    ofs << "SV|" << lamSach(sv.mssv) << '|' << lamSach(sv.hoTen) << '|' << lamSach(sv.maNganh) << '\n';
    for(size_t i = 0; i < sv.dsKy.size(); i++){
        const HocKy& ky = sv.dsKy[i];
        ofs << "KY|" << lamSach(ky.ten) << '\n';
        for(size_t j = 0; j < ky.dsMon.size(); j++){
            const KetQuaMon& k = ky.dsMon[j];
            ofs << "MON|" << lamSach(k.maMon) << '|' << NumToString(k.trongSoCK) << '|' << NumToString(k.diemGK) << '|' << NumToString(k.diemCK) << '|' << NumToString(k.diemCC) << '|' << lamSach(k.mucTieu) << '\n';
        }
    }
    ofs.close();
    if(ofs.fail()){
        remove(tam.c_str());
        return false;
    }

    remove(dich.c_str());
    if(rename(tam.c_str(), dich.c_str())!= 0){remove(tam.c_str()); return false;}// rename không ghi đè được file đã tồn tại -> xóa file cũ trước. 
    return true;
}

bool docSV(const string& mssv, SinhVien& sv) {
    if (!mssvHopLe(mssv)) return false;

    vector<string> cacDong;
    if (!readLine(tenfileSV(mssv), cacDong)) return false;

    SinhVien tam;
    bool daCoSV = false;

    for (size_t i = 0; i < cacDong.size(); i++) {
        vector<string> f = tachchuoi(cacDong[i], '|');

        if (f[0] == "SV") {
            if (daCoSV || f.size() != 4) return false;
            tam.mssv = f[1];
            tam.hoTen = f[2];
            tam.maNganh = f[3];
            daCoSV = true;

        }
        else if (f[0] == "KY") {
            if (!daCoSV || f.size() != 2) return false;
            HocKy ky;
            ky.ten = f[1];
            tam.dsKy.push_back(ky);

        }
        else if (f[0] == "MON") {
            if (tam.dsKy.empty() || f.size() != 7) return false;       
            KetQuaMon k;
            k.maMon = f[1];
            if (!StrtoDouble(f[2], k.trongSoCK) || !StrtoDouble(f[3], k.diemGK) ||
                !StrtoDouble(f[4], k.diemCK) || !StrtoDouble(f[5], k.diemCC))
                return false;
            k.mucTieu = f[6];
            tam.dsKy.back().dsMon.push_back(k);

        }
        else {
            return false;                                              
        }
    }

    if (!daCoSV) return false;
    sv = tam;
    return true;
}

//int main(){}