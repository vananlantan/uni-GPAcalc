#include <iostream>   
#include <vector>     
#include <string>     
#include <map>        
#include <iomanip> 
#include <algorithm>  
#include <cmath>      
   
#include "TinhDiem.h"
#include "Struct.h"
using namespace std;  


// true nếu môn đã đủ điểm (diemGK >= 0 và diemCK >= 0)
bool tinhDiemHP(const KetQuaMon& k, const vector<MucDiem>& bang, string& chuOut, double& he4Out) {
    if (k.diemGK < 0.0 || k.diemCK < 0.0) {return false;}
    double qt = k.diemGK + k.diemCC; 
    if (qt < 0.0) qt = 0.0;                
    if (qt > 10.0) qt = 10.0;              

    double w = k.trongSoCK;                
    if (w < 0.0) w = 0.0;                  
    if (w > 1.0) w = 1.0;                 

    double hp = qt * (1.0 - w) + k.diemCK * w; 

    if (k.diemCK < 3.0) {                   
        chuOut = "F";                      
        he4Out = 0.0;
        return true;                       
    }

    chuOut = "F";                         
    he4Out = 0.0;  

    for (size_t i = 0; i < bang.size(); i++) {
        if (hp + 1e-9 >= bang[i].diemMin) { 
            chuOut = bang[i].chu;           
            he4Out = bang[i].he4;       
            break;                          
        }
    }

    return true;                          
}

ThongKeKy thongKeKy(const HocKy& ky, const map<string, MonHoc>& dsMon, const vector<MucDiem>& bang) {
    ThongKeKy tk = {0, 0, 0, 0, 0.0};                          

    for (size_t i = 0; i < ky.dsMon.size(); i++) {
        const KetQuaMon& kq = ky.dsMon[i];  
        map<string, MonHoc>::const_iterator it = dsMon.find(kq.maMon); // Tìm thông tin môn trong map theo mã môn
        if (it == dsMon.end()) {            
            continue;                    
        }
        const MonHoc& mh = it->second;      
        if (!mh.TinhGPA) continue;                 
        string chu;                        
        double he4 = 0.0; 
        if (!tinhDiemHP(kq, bang, chu, he4)) {
    tk.tcConLai += mh.tinChi;
    tk.soMonChuaCo += 1;
} else {
    tk.tcDaCo += mh.tinChi;
    tk.tongDiem += he4 * mh.tinChi;
    if (chu == "F" || he4 <= 0.0) {
        tk.tcTruot += mh.tinChi;
    }
}
    }

    return tk;                              // Trả về struct ThongKeKy đã tổng hợp
}

double tinhGPA(const ThongKeKy& tk) {
    if (tk.tcDaCo <= 0) return 0.0;                       
    return tk.tongDiem / tk.tcDaCo;         
}

double diemCanDat(const ThongKeKy& tk, double gpaMucTieu) {
    int tongTC = tk.tcDaCo + tk.tcConLai;   
    if (tongTC <= 0) return 0.0;                       
    if (tk.tcConLai <= 0) {
        double gpaHienTai = tinhGPA(tk);    
        if (gpaHienTai + 1e-9 >= gpaMucTieu) { 
            return 0.0;                     
        } else {                            
            return 5.0;                     // Trả về > 4.0 để báo hiệu không khả thi
        }
    }
    double can = (gpaMucTieu * tongTC - tk.tongDiem) / tk.tcConLai;
    return can;                             // Trả về điểm hệ 4 trung bình cần đạt trên phần tín chỉ còn lại
}

string chuCanDat(double x, const vector<MucDiem>& bang) {
    if (x > 4.0 + 1e-9) return "Khong kha thi";    
    if (x <= 0.0) x = 0.0;                            
    
    bool timThay = false;                   // Cờ đánh dấu đã tìm thấy ít nhất một mức có he4 >= x
    string ketQua = "Khong kha thi";        // Chuỗi kết quả trả về
    double he4ThapNhat = 1e9;               // Lưu giá trị he4 nhỏ nhất trong các mức thỏa mãn he4 >= x

    for (size_t i = 0; i < bang.size(); ++i) { 
        if (bang[i].he4 + 1e-9 >= x) {      // Nếu mức này có hệ 4 >= mức cần đạt x
            if (!timThay || bang[i].he4 < he4ThapNhat) { 
                timThay = true;             
                he4ThapNhat = bang[i].he4;  
                ketQua = bang[i].chu;       
            }
        }
    }

    return ketQua;                          // Trả về điểm chữ tìm được
}

TongKetSV tinhTongKet(const SinhVien& sv, const map<string, MonHoc>& dsMon, const vector<MucDiem>& bang) {
    struct DiemCaoNhatMon {                 // Tạm lưu kết quả tốt nhất của từng môn qua các kỳ
        bool coDiem = false;                
        double maxHe4 = -1.0;               // Điểm hệ 4 cao nhất đạt được của môn
        string chuCuaMax = "";              
    };

    map<string, DiemCaoNhatMon> bangTotNhat; 

    for (size_t i = 0; i < sv.dsKy.size();i++) { // Duyệt qua tất cả học kỳ của sinh viên
        const HocKy& ky = sv.dsKy[i];     
        for (size_t j = 0; j < ky.dsMon.size();j++) { // Duyệt từng môn trong học kỳ đó
            const KetQuaMon& kq = ky.dsMon[j]; // Lấy kết quả môn

            map<string, MonHoc>::const_iterator it = dsMon.find(kq.maMon); 
            if (it == dsMon.end() || !it->second.TinhGPA) { 
                continue;                                              
            }

            string chu;                    
            double he4 = 0.0;               
            if (!tinhDiemHP(kq, bang, chu, he4)) continue;                  

            DiemCaoNhatMon& totNhat = bangTotNhat[kq.maMon]; // Lấy bản ghi tốt nhất hiện tại của môn
            if (!totNhat.coDiem || he4 > totNhat.maxHe4) { // Nếu chưa có điểm hoặc điểm lần này cao hơn trước
                totNhat.coDiem = true;      
                totNhat.maxHe4 = he4;       
                totNhat.chuCuaMax = chu;    
            }
        }
    }

    TongKetSV tkSV;                         
    double tongHe4NhanTC = 0.0;             
    int tongTCXetCPA = 0;
    for (map<string, DiemCaoNhatMon>::const_iterator it = bangTotNhat.begin(); it != bangTotNhat.end(); ++it) {
        const string& maMon = it->first;    
        const DiemCaoNhatMon& totNhat = it->second; 

        if (!totNhat.coDiem) continue;                      
        int tc = dsMon.at(maMon).tinChi;    
        tongTCXetCPA += tc;                 
        tongHe4NhanTC += totNhat.maxHe4 * tc; 
        if (totNhat.chuCuaMax == "F" || totNhat.maxHe4 <= 0.0) { 
            tkSV.dsMonNo.push_back(maMon);  
        } else {                          
            tkSV.tinChiTichLuy += tc;       
        }
    }

    if (tongTCXetCPA > 0) {
        tkSV.cpa = tongHe4NhanTC / tongTCXetCPA;
    } else {                                
        tkSV.cpa = 0.0;                     
    }

    return tkSV;                            
}


//int main() {return 0; }