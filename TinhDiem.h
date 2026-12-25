#pragma once
#include <iostream>   
#include <vector>     
#include <string>     
#include <map>        
#include <iomanip> 
#include <algorithm>  
#include <cmath>      
   
#include "Struct.h"

bool tinhDiemHP(const KetQuaMon& k, const vector<MucDiem>& bang, string& chuOut, double& he4Out);
// true nếu môn đã đủ điểm (diemGK >= 0 và diemCK >= 0)

ThongKeKy thongKeKy(const HocKy& ky, const map<string, MonHoc>& dsMon, const vector<MucDiem>& bang);
// Trả về struct ThongKeKy đã tổng hợp

double tinhGPA(const ThongKeKy& tk); // tong GPA / tong Tin

double diemCanDat(const ThongKeKy& tk, double gpaMucTieu); // diem min so can dat de dat muc tieu

string chuCanDat(double x, const vector<MucDiem>& bang); // diem min chu can dat de dat muc tieu

TongKetSV tinhTongKet(const SinhVien& sv, const map<string, MonHoc>& dsMon, const vector<MucDiem>& bang); 
// tra struct tong ket gom CPA, tin chi tich luy, so mon mo