// rental.cpp: sewa dan pengembalian kendaraan.
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

using namespace std;

const int MAKS = 40;
const string BERKAS = "kendaraan.txt";
const int DENDA_PERSEN = 120; // hari telat dihitung 120% tarif

struct Kendaraan {
    string plat;
    string jenis;
    int tarif;             // per hari
    int hariSewa;          // 0 berarti tersedia
    long long pendapatan;  // total uang dari kendaraan ini
};

int bacaBulat(string label, int bawah, int atas);
string bacaTeks(string label);
int cariPlat(const Kendaraan armada[], int n, string plat);
void tampilkanArmada(const Kendaraan armada[], int n);
void tambahKendaraan(Kendaraan armada[], int& n);
void sewaKendaraan(Kendaraan armada[], int n);
void kembalikanKendaraan(Kendaraan armada[], int n);
void rekapPendapatan(const Kendaraan armada[], int n);
void cariJenis(const Kendaraan armada[], int n);
int muatArmada(Kendaraan armada[], string nama_berkas);
bool simpanArmada(const Kendaraan armada[], int n, string nama_berkas);

int main() {
    Kendaraan armada[MAKS];
    int n = muatArmada(armada, BERKAS);
    int menu = 0;
    cout << "=== Rental Kendaraan ===\nKendaraan dimuat: " << n << "\n";
    do {
        cout << "\n1. Daftar kendaraan\n2. Tambah kendaraan\n3. Sewa\n4. Kembalikan\n"
             << "5. Rekap pendapatan\n6. Cari jenis\n0. Simpan dan keluar\n";
        menu = bacaBulat("Pilih", 0, 6);
        switch (menu) {
            case 1: tampilkanArmada(armada, n); break;
            case 2: tambahKendaraan(armada, n); break;
            case 3: sewaKendaraan(armada, n); break;
            case 4: kembalikanKendaraan(armada, n); break;
            case 5: rekapPendapatan(armada, n); break;
            case 6: cariJenis(armada, n); break;
            case 0:
                cout << (simpanArmada(armada, n, BERKAS) ? "Tersimpan.\n" : "Gagal menyimpan.\n");
                break;
        }
    } while (menu != 0);
    return 0;
}

int bacaBulat(string label, int bawah, int atas) {
    string baris;
    while (true) {
        cout << label << " [" << bawah << ".." << atas << "]: ";
        if (!getline(cin, baris)) {
            exit(1);
        }
        istringstream uji(baris);
        int angka = 0;
        char lebih = ' ';
        if (uji >> angka && !(uji >> lebih) && angka >= bawah && angka <= atas) {
            return angka;
        }
        cout << "Harus angka bulat dalam rentang.\n";
    }
}

// Tanda | dipakai sebagai pemisah berkas, jadi ditolak.
string bacaTeks(string label) {
    string teks;
    while (true) {
        cout << label << ": ";
        if (!getline(cin, teks)) {
            exit(1);
        }
        if (teks.find_first_not_of(" \t\r") != string::npos && teks.find('|') == string::npos) {
            return teks;
        }
        cout << "Tidak boleh kosong atau memakai tanda |.\n";
    }
}

int cariPlat(const Kendaraan armada[], int n, string plat) {
    for (int i = 0; i < n; i++) {
        if (armada[i].plat == plat) {
            return i;
        }
    }
    return -1;
}

void tampilkanArmada(const Kendaraan armada[], int n) {
    if (n == 0) {
        cout << "Belum ada kendaraan.\n";
        return;
    }
    for (int i = 0; i < n; i++) {
        cout << armada[i].plat << " | " << armada[i].jenis << " | Rp" << armada[i].tarif << "/hari | ";
        if (armada[i].hariSewa == 0) {
            cout << "tersedia\n";
        } else {
            cout << "disewa " << armada[i].hariSewa << " hari\n";
        }
    }
}

void tambahKendaraan(Kendaraan armada[], int& n) {
    if (n >= MAKS) {
        cout << "Garasi penuh.\n";
        return;
    }
    string plat = bacaTeks("Plat");
    if (cariPlat(armada, n, plat) != -1) {
        cout << "Plat sudah terdaftar.\n";
        return;
    }
    armada[n].plat = plat;
    armada[n].jenis = bacaTeks("Jenis");
    armada[n].tarif = bacaBulat("Tarif per hari", 10000, 5000000);
    armada[n].hariSewa = 0;
    armada[n].pendapatan = 0;
    n++;
    cout << "Kendaraan ditambahkan.\n";
}

void sewaKendaraan(Kendaraan armada[], int n) {
    int p = cariPlat(armada, n, bacaTeks("Plat"));
    if (p == -1) {
        cout << "Plat tidak ditemukan.\n";
        return;
    }
    if (armada[p].hariSewa > 0) {
        cout << "Kendaraan sedang disewa.\n";
        return;
    }
    int hari = bacaBulat("Lama sewa (hari)", 1, 30);
    long long biaya = static_cast<long long>(hari) * armada[p].tarif;
    armada[p].hariSewa = hari;
    armada[p].pendapatan += biaya;
    cout << "Biaya sewa Rp" << biaya << "\n";
}

void kembalikanKendaraan(Kendaraan armada[], int n) {
    int p = cariPlat(armada, n, bacaTeks("Plat"));
    if (p == -1 || armada[p].hariSewa == 0) {
        cout << "Kendaraan itu tidak sedang disewa.\n";
        return;
    }
    int telat = bacaBulat("Terlambat (hari)", 0, 30);
    long long denda = static_cast<long long>(telat) * armada[p].tarif * DENDA_PERSEN / 100;
    armada[p].pendapatan += denda;
    armada[p].hariSewa = 0;
    cout << "Kendaraan kembali. Denda Rp" << denda << "\n";
}

void rekapPendapatan(const Kendaraan armada[], int n) {
    long long total = 0;
    int disewa = 0;
    for (int i = 0; i < n; i++) {
        cout << armada[i].plat << ": Rp" << armada[i].pendapatan << "\n";
        total += armada[i].pendapatan;
        if (armada[i].hariSewa > 0) {
            disewa++;
        }
    }
    cout << "Total Rp" << total << ", sedang disewa " << disewa << " dari " << n << "\n";
}

// Fitur tambahan dan berkas (Pertemuan 16)
void cariJenis(const Kendaraan armada[], int n) {
    string kata = bacaTeks("Jenis yang dicari");
    int ketemu = 0;
    for (int i = 0; i < n; i++) {
        if (armada[i].jenis.find(kata) != string::npos) {
            cout << armada[i].plat << " - " << armada[i].jenis
                 << (armada[i].hariSewa == 0 ? " (tersedia)" : " (disewa)") << "\n";
            ketemu++;
        }
    }
    cout << "Ditemukan " << ketemu << " kendaraan.\n";
}

// Format baris: plat|jenis|tarif|hariSewa|pendapatan
int muatArmada(Kendaraan armada[], string nama_berkas) {
    ifstream masuk(nama_berkas);
    if (!masuk.is_open()) {
        return 0;
    }
    int n = 0;
    string baris;
    while (n < MAKS && getline(masuk, baris)) {
        istringstream pecah(baris);
        Kendaraan k;
        char g1 = ' ';
        char g2 = ' ';
        if (getline(pecah, k.plat, '|') && getline(pecah, k.jenis, '|')
            && pecah >> k.tarif >> g1 >> k.hariSewa >> g2 >> k.pendapatan
            && g1 == '|' && g2 == '|' && k.tarif > 0 && k.hariSewa >= 0) {
            armada[n] = k;
            n++;
        } else {
            cout << "Baris rusak dilewati: " << baris << "\n";
        }
    }
    return n;
}

bool simpanArmada(const Kendaraan armada[], int n, string nama_berkas) {
    ofstream keluar(nama_berkas);
    if (!keluar.is_open()) {
        return false;
    }
    for (int i = 0; i < n; i++) {
        keluar << armada[i].plat << '|' << armada[i].jenis << '|' << armada[i].tarif << '|'
               << armada[i].hariSewa << '|' << armada[i].pendapatan << '\n';
    }
    return true;
}
