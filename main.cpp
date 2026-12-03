#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

const int KAPASITAS = 20;
const int KAP_QUEUE = 3;

struct Sparepart {
    int kode;
    string nama;
    int stok;
    int tahun;
};

struct Queue {
    Sparepart data[KAP_QUEUE];
    int front;
    int rear;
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
        cout << "Data berhasil ditambahkan." << endl;
    } else {
        cout << "Kapasitas penuh, tidak dapat menambahkan data baru." << endl;
    }
}

int cariIndexKode(Sparepart arr[], int n, int kode) {
    for (int i = 0; i < n; i++) {
        if (arr[i].kode == kode) return i;
    }
    return -1;
}

void inputTambahData(Sparepart arr[], int &n, bool &sudahUrut) {
    Sparepart baru;
    cout << "Kode        : ";
    cin >> baru.kode;
    cin.ignore();
    cout << "Nama        : ";
    getline(cin, baru.nama);
    cout << "Stok        : ";
    cin >> baru.stok;
    cout << "Tahun masuk : ";
    cin >> baru.tahun;

    tambahData(arr, n, baru);
    sudahUrut = false;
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

void submenuSortingSearching(Sparepart arr[], int n, bool &sudahUrut) {
    int pilihan;
    do {
        cout << "\nSORTING & SEARCHING\n"
             << "1. Urutkan data berdasarkan kode (Bubble Sort)\n"
             << "2. Cari data berdasarkan kode (Binary Search)\n"
             << "0. Kembali ke menu utama\n"
             << "Pilih: ";
        cin >> pilihan;

        switch (pilihan) {
            case 1:
                bubbleSort(arr, n);
                sudahUrut = true;
                cout << "Data telah diurutkan berdasarkan kode.\n";
                tampilkanData(arr, n);
                break;
            case 2:
                if (!sudahUrut) {
                    cout << "Data belum diurutkan. Lakukan sorting dulu "
                            "sebelum binary search." << endl;
                } else {
                    int kodeCari;
                    cout << "Masukkan kode yang ingin dicari: ";
                    cin >> kodeCari;
                    binarySearch(arr, n, kodeCari);
                }
                break;
            case 0:
                break;
            default:
                cout << "Pilihan tidak valid." << endl;
        }
    } while (pilihan != 0);
}
void initQueue(Queue &q) { q.front = 0; q.rear = -1; }
bool queuePenuh(const Queue &q)  { return q.rear == KAP_QUEUE - 1; }
bool queueKosong(const Queue &q) { return q.front > q.rear; }

void enqueue(Queue &q, Sparepart arr[], int n, int kode) {
    int idx = cariIndexKode(arr, n, kode);
    if (idx == -1) {
        cout << "Data tidak ditemukan." << endl;
        return;
    }
    if (queuePenuh(q)) {
        cout << "Queue penuh" << endl;
        return;
    }
    q.rear++;
    q.data[q.rear] = arr[idx];
    cout << "Berhasil enqueue: " << arr[idx].kode << " - " << arr[idx].nama << endl;
}

void dequeue(Queue &q) {
    if (queueKosong(q)) {
        cout << "Queue kosong" << endl;
        return;
    }
    Sparepart s = q.data[q.front];
    q.front++;
    cout << "Data keluar: " << s.kode << " - " << s.nama << endl;

    // Jika queue sudah kosong, reset supaya slot bisa dipakai lagi
    if (queueKosong(q)) initQueue(q);
}

void tampilkanQueue(const Queue &q) {
    if (queueKosong(q)) {
        cout << "Queue kosong" << endl;
        return;
    }
    cout << "Isi queue (front ke rear): ";
    for (int i = q.front; i <= q.rear; i++) {
        cout << q.data[i].kode << " - " << q.data[i].nama;
        if (i < q.rear) cout << " -> ";
    }
    cout << endl;
    cout << "Front: " << q.data[q.front].kode << " - " << q.data[q.front].nama << endl;
    cout << "Rear : " << q.data[q.rear].kode << " - " << q.data[q.rear].nama << endl;
}

void submenuQueue(Queue &q, Sparepart arr[], int n) {
    int pilih, kode;
    do {
        cout << "\n--- QUEUE ---\n"
             << "1. Enqueue (input Kode)\n"
             << "2. Dequeue\n"
             << "3. Tampilkan queue\n"
             << "0. Kembali\n"
             << "Pilih: ";
        cin >> pilih;

        switch (pilih) {
            case 1:
                cout << "Masukkan kode: ";
                cin >> kode;
                enqueue(q, arr, n, kode);
                break;
            case 2: dequeue(q); break;
            case 3: tampilkanQueue(q); break;
            case 0: break;
            default: cout << "Pilihan tidak valid." << endl;
        }
    } while (pilih != 0);
}

void tampilkanMenuUtama() {
    cout << "\nMENU DATA SPAREPART BENGKEL" << endl;
    cout << "1. Tampilkan data" << endl;
    cout << "2. Sorting dan Searching" << endl;
    cout << "3. Queue" << endl;
    cout << "4. Tambah data" << endl;
    cout << "0. Keluar" << endl;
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
    bool sudahUrut = false;   // false = belum di-sort (dipakai binary search)

    Queue antrian;
    initQueue(antrian);

    int pilihan;
    do {
        tampilkanMenuUtama();
        cout << "Pilih menu: ";
        cin >> pilihan;

        switch (pilihan) {
            case 1:
                tampilkanData(data, jumlah);
                break;
            case 2:
                submenuSortingSearching(data, jumlah, sudahUrut);
                break;
            case 3:
                submenuQueue(antrian, data, jumlah);
                break;
            case 4:
                inputTambahData(data, jumlah, sudahUrut);
                break;
            case 0:
                cout << "Program selesai" << endl;
                break;
            default:
                cout << "Pilihan tidak valid" << endl;
        }
    } while (pilihan != 0);

    return 0;
}