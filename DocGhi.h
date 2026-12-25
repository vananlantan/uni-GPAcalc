#pragma once

#include <map>
#include <string>
#include <vector>

#include"Struct.h"

using namespace std;

extern const string FOLDER;
string trim(const string &s);

vector<string> tachchuoi(const string& s, char c);
// "|" -> " " , " ",...

vector<Nganh> docnganh(const string& tenfile);

map<string, MonHoc> docmonhoc(const string& tenfile);

vector<MucDiem> docQuyDinh(const string& tenfile);

bool ghiSV(const SinhVien& sv);

bool docSV(const string& mssv, SinhVien& sv);