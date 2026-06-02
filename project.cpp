// Rahadyan Fadhilah Candra - 123250161
// Agung Rahmatullah - 123250199
// Program Catatan Pengeluaran 

#include <iostream>
#include <fstream>
#include <cstring>
#include <limits>
#include <cctype>

using namespace std;

struct Pengeluaran {
    char tanggal[15];
    char kategori[30];
    long long jumlah;

};

Pengeluaran data[100];
int n = 0;

// ===================== CLEAR INPUT =====================

void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

bool validTanggal(const char tanggal[]) {

    
    if (strlen(tanggal) != 10)
        return false;

    
    if (tanggal[2] != '/' || tanggal[5] != '/')
        return false;

    
    for (int i = 0; i < 10; i++) {

        if (i == 2 || i == 5)
            continue;

        if (!isdigit(tanggal[i]))
            return false;
    }

    int hari =
        (tanggal[0] - '0') * 10 +
        (tanggal[1] - '0');

    int bulan =
        (tanggal[3] - '0') * 10 +
        (tanggal[4] - '0');

    int tahun =
        (tanggal[6] - '0') * 1000 +
        (tanggal[7] - '0') * 100 +
        (tanggal[8] - '0') * 10 +
        (tanggal[9] - '0');

    if (hari < 1 || hari > 31)
        return false;

    if (bulan < 1 || bulan > 12)
        return false;

    if (tahun < 1900 || tahun > 3000)
        return false;

    return true;
}

// ===================== LOWERCASE =====================

void toLowerCase(char str[]) {

    for (int i = 0; str[i] != '\0'; i++) {
        str[i] = tolower(str[i]);
    }
}

// ===================== TAMBAH DATA =====================

void tambahData() {

    if (n >= 100) {
        cout << "\nData sudah penuh!\n";
        return;
    }

    
    cout << "\n=== Tambah Pengeluaran ===\n";
    

    // ===================== INPUT TANGGAL =====================

    while (true) {

        cout << "Tanggal (DD/MM/YYYY) : ";
        cin.getline(data[n].tanggal, 15);

        
        if (cin.fail()) {

            cout << "Input terlalu panjang!\n";

            clearInput();

            continue;
        }

        
        if (strlen(data[n].tanggal) == 0) {

            cout << "Tanggal tidak boleh kosong!\n";

            continue;
        }

        
        if (!validTanggal(data[n].tanggal)) {

            cout << "Format tanggal salah!\n";

            continue;
        }

        break;
      
    }

    // ===================== INPUT KATEGORI =====================

    while (true) {

        cout << "Kategori : ";
        cin.getline(data[n].kategori, 30);

        
        if (cin.fail()) {

            cout << "Input kategori terlalu panjang!\n";

            clearInput();

            continue;
        }

        
        if (strlen(data[n].kategori) == 0) {

            cout << "Kategori tidak boleh kosong!\n";

            continue;
        }

        break;
    }

 
    for (int i = 0; i < n; i++) {

        if (
            strcmp(data[i].tanggal, data[n].tanggal) == 0 &&
            strcmp(data[i].kategori, data[n].kategori) == 0
        ) {

            cout << "Data serupa sudah ada!\n";
        }
    }

    // ===================== INPUT JUMLAH =====================

    while (true) {

        cout << "Jumlah : ";

        if (!(cin >> data[n].jumlah)) {

            cout << "Jumlah harus angka!\n";

            clearInput();

            continue;
        }

        
        if (data[n].jumlah > 999999999999LL) {

            cout << "Jumlah terlalu besar!\n";

            clearInput();

            continue;
        }

        
        if (data[n].jumlah < 0) {

            cout << "Jumlah tidak boleh negatif!\n";

            clearInput();

            continue;
        }

        clearInput();

        break;
    }

    n++;

    cout << "Data berhasil ditambahkan!\n";
}

// ===================== TAMPIL DATA =====================

void tampilData() {
    
    cout << "\n=== Data Pengeluaran ===\n";

    if (n == 0) {

        cout << "Belum ada data.\n";

        return;
    }

    for (int i = 0; i < n; i++) {

        cout << i + 1 << ". "
             << data[i].tanggal << " | "
             << data[i].kategori << " | Rp"
             << data[i].jumlah << endl;
    }

}

// ===================== SORTING =====================

void sortingJumlah() {

    if (n == 0) {

        cout << "Data kosong.\n";

        return;
    }

    for (int i = 0; i < n - 1; i++) {

        for (int j = 0; j < n - i - 1; j++) {

            if (data[j].jumlah > data[j + 1].jumlah) {

                Pengeluaran temp = data[j];

                data[j] = data[j + 1];

                data[j + 1] = temp;
            }
        }
    }

    cout << "Data berhasil diurutkan.\n";

}

// ===================== SEARCH =====================

void cariKategori() {

    if (n == 0) {

        cout << "Data kosong.\n";

        return;
    }

    char cari[30];
    bool ditemukan = false;

    cout << "Masukkan kategori : ";
    cin.getline(cari, 30);

    if (cin.fail()) {

        cout << "Input terlalu panjang!\n";

        clearInput();

        return;
    }

    if (strlen(cari) == 0) {

        cout << "Kategori tidak boleh kosong.\n";

        return;
    }

    toLowerCase(cari);

    for (int i = 0; i < n; i++) {

        char temp[30];

        strcpy(temp, data[i].kategori);

        toLowerCase(temp);

        if (strcmp(temp, cari) == 0) {

            cout << data[i].tanggal
                 << " | "
                 << data[i].kategori
                 << " | Rp"
                 << data[i].jumlah << endl;

            ditemukan = true;
        }
    }

    if (!ditemukan) {

        cout << "Data tidak ditemukan.\n";
    }
  
}

// ===================== SIMPAN FILE =====================

void simpanFile() {

    if (n == 0) {

        cout << "Tidak ada data untuk disimpan.\n";

        return;
    }

    ofstream file("pengeluarann.txt");

    if (!file.is_open()) {

        cout << "File gagal dibuka!\n";

        return;
    }

    for (int i = 0; i < n; i++) {

        file << data[i].tanggal << ";"
             << data[i].kategori << ";"
             << data[i].jumlah << endl;

        
        if (file.fail()) {

            cout << "Gagal menulis file!\n";

            file.close();

            return;
        }
    }

    file.close();

    cout << "Data berhasil disimpan.\n";
}

// ===================== BACA FILE =====================

void bacaFile() {

    ifstream file("pengeluarann.txt");

    if (!file.is_open()) {

        cout << "File tidak ditemukan!\n";

        return;
    }

    n = 0;

    while (
        n < 100 &&
        file.getline(data[n].tanggal, 15, ';')
    ) {

        
        if (!validTanggal(data[n].tanggal)) {

            cout << "Format tanggal file rusak!\n";

            break;
        }

        file.getline(data[n].kategori, 30, ';');

        if (file.fail()) {

            cout << "Format kategori file rusak!\n";

            break;
        }

        file >> data[n].jumlah;

        if (file.fail()) {

            cout << "Format jumlah file rusak!\n";

            break;
        }

        file.ignore();

        n++;
    }

    file.close();

    if (n == 0) {

        cout << "File kosong atau rusak.\n";

    } else {

        cout << "Data berhasil dibaca.\n";
    }
   
}

// ===================== RECURSIVE =====================

long long totalRecursive(Pengeluaran *ptr, int index) {

    if (index == n) {
        return 0;
    }

    return (ptr + index)->jumlah +
           totalRecursive(ptr, index + 1);
           
}
// ===================== MAIN =====================

int main() {

    int pilihan;

    do {
        system("pause");
        system("cls");
        cout << "\n===== CATATAN PENGELUARAN =====\n";
        cout << "1. Tambah Data\n";
        cout << "2. Tampilkan Data\n";
        cout << "3. Cari Kategori\n";
        cout << "4. Urutkan Jumlah\n";
        cout << "5. Simpan File\n";
        cout << "6. Baca File\n";
        cout << "7. Total Pengeluaran\n";
        cout << "0. Keluar\n";
        cout << "Pilih : ";

        if (!(cin >> pilihan)) {

            cout << "Menu harus angka!\n";

            clearInput();

            continue;
        }
        
        clearInput();

        switch (pilihan) {

        case 1:
            tambahData();
            break;

        case 2:
            tampilData();
            break;

        case 3:
            cariKategori();
            break;

        case 4:
            sortingJumlah();
            break;

        case 5:
            simpanFile();
            break;

        case 6:
            bacaFile();
            break;

        case 7:

            if (n == 0) {

                cout << "Data kosong.\n";

            } else {

                cout << "Total Pengeluaran : Rp"
                     << totalRecursive(data, 0)
                     << endl;
            }

            break;

        case 0:
            cout << "Program selesai.\n";
            break;

        default:
            cout << "Pilihan tidak valid!\n";
        }

    } while (pilihan != 0);

    return 0;
}