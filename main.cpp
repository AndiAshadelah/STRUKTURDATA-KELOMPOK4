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

void tambahData(Sparepart arr[], int &n, Sparepart newData) {
    if (n < KAPASITAS) {
        arr[n] = newData;
        n++;
    } else {
        cout << "Kapasitas penuh, tidak dapat menambahkan data baru." << endl;
    }
}

void bubbleSort(Sparepart arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j].kode > arr[j + 1].kode) {
                swap(arr[j], arr[j + 1]);
            }
        }
    }
}

void binarySearch(Sparepart arr[], int n, int kode) {
    int left = 0;
    int right = n - 1;
    bool found = false;

    while (left <= right) {
        int mid = left + (right - left) / 2;

        if (arr[mid].kode == kode) {
            cout << "Data ditemukan:\n";
            cout << "Kode: " << arr[mid].kode << "\n"
                 << "Nama: " << arr[mid].nama << "\n"
                 << "Stok: " << arr[mid].stok << "\n"
                 << "Tahun Masuk: " << arr[mid].tahun << endl;
            found = true;
            break;
        } else if (arr[mid].kode < kode) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }

    if (!found) {
        cout << "Data dengan kode " << kode << " tidak ditemukan." << endl;
    }
}

void menuSortDanSearch(Sparepart arr[], int n) {
    int pilihan;
    cout << "\nMenu:\n";
    cout << "1. Urutkan data berdasarkan kode (Bubble Sort)\n";
    cout << "2. Cari data berdasarkan kode (Binary Search)\n";
    cout << "0. Kembali ke menu utama\n";
    cout << "Pilih opsi: ";
    cin >> pilihan;

    switch (pilihan) {
        case 1:
            bubbleSort(arr, n);
            cout << "Data telah diurutkan berdasarkan kode.\n";
            tampilkanData(arr, n);
            break;
        case 2:
            int kodeCari;
            cout << "Masukkan kode yang ingin dicari: ";
            cin >> kodeCari;
            binarySearch(arr, n, kodeCari);
            break;
        case 0:
            return;
        default:
            cout << "Pilihan tidak valid.\n";
            break;
    }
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
