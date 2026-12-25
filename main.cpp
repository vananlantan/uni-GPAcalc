#include<iostream>
#include<fstream>
#include<sstream>
#include<string>
#include<vector>
#include<cmath>
#include<map>

#include"Struct.h"
#include"DocGhi.h"
#include"TinhDiem.h"
#include"GiaoDien.h" 

using namespace std;


int main(){
    DuLieu data;
    data.dsNganh = docnganh("txt/nganh.txt"); // luu toan bo file readonly vao folder txt
    data.bangDiem = docQuyDinh("txt/quydinh.txt");
// log in
    if (!LogIn(data)) return 1;

    // chon 0 se ghi file sv_<MSSV>.txt roi thoat
    MainMenu(data);
    return 0;
}
