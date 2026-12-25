#pragma once

#include <map>
#include <ostream>
#include <string>
#include <vector>

#include "Struct.h"
#include "DocGhi.h"
#include "TinhDiem.h"


std::string nhapchuoi(const std::string& hienthi);
double nhapso(const std::string& hienthi, double mins, double maxs);
int nhapInt(const std::string& hienthi, int mins, int maxs);
double nhapdiem(const std::string& hienthi);
bool YesNo(const std::string& thongBao);

bool LogIn(DuLieu& dl);
void MainMenu(DuLieu& dl);

void chucnang1(DuLieu& dl); // Tra cuu nganh va hoc phan
void chucnang2(DuLieu& dl); // Nhap diem / du doan diem hoc phan
void chucnang3(DuLieu& dl); // Du doan GPA hoc ky
void chucnang4(DuLieu& dl); // Tinh GPA hoc ky
void chucnang5(DuLieu& dl); // Tong ket CPA va xuat bao cao

// In bao cao tong ket ra man hinh (cout) / file (ofstream)
void print_tongket(std::ostream& ofs, const DuLieu& dl);


