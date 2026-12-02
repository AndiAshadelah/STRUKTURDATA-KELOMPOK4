#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

const int KAPASITAS = 20;

struct Sparepart {
    int kode;
    string nama;
    int stok;
    int tahun;
};

void tampilkanData(Sparepart arr[], int n) {
    cout << "\n" << left
         << setw(5)  << "No"
         << setw(8)  << "Kode"
         << setw(22) << "Nama Sparepart"
         << setw(8)  << "Stok"
         << setw(12) << "Tahun Masuk" << endl;
    cout << string(55, '-') << endl;
    for (int i = 0; i < n; i++) {
        cout << left
             << setw(5)  << (i + 1)
             << setw(8)  << arr[i].kode
             << setw(22) << arr[i].nama
             << setw(8)  << arr[i].stok
             << setw(12) << arr[i].tahun << endl;
    }
    cout << string(55, '-') << endl;
}

int main() {
    Sparepart data[KAPASITAS] = {
        {318, "Kampas Rem",       25, 2023},
        {305, "Busi Iridium",     40, 2024},
        {322, "Filter Oli",       30, 2022},
        {310, "Rantai Motor",     12, 2021},
        {301, "Aki Kering",        8, 2024},
        {315, "Lampu Depan LED",  18, 2023},
        {327, "Shockbreaker",      6, 2022},
        {308, "Kabel Gas",        22, 2021}
    };
    int jumlah = 8;  

    tampilkanData(data, jumlah);
    return 0;
}
