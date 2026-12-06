// Perpustakaan Mini (versi 1), Pertemuan 11: Perancangan Top-Down.
// Rancangan lengkap ada di rancangan.md. main hanya menu dan pemanggilan fungsi;
// seluruh detail ada di fungsi tingkat 1 dan pembantu tingkat 2 sesuai bagan hierarki.
#include <cctype>
#include <iomanip>
#include <iostream>
#include <string>

using namespace std;

const int MAKS_BUKU = 20;

// Tingkat 1: sub-masalah yang dipanggil main
void tampilkanDaftar(const string judul[], const string pengarang[], const bool tersedia[], int jumlah);
void pinjamBuku(const string judul[], const string pengarang[], bool tersedia[], int jumlah);
void kembalikanBuku(const string judul[], const string pengarang[], bool tersedia[], int jumlah);
void cariJudul(const string judul[], const string pengarang[], const bool tersedia[], int jumlah);
// Tingkat 2: pembantu (bacaBulat juga dipakai main)
int bacaBulat(const string &label, int bawah, int atas);
string bacaTeks(const string &label);
void cetakKepala();
void cetakBaris(int nomor, const string &judul, const string &pengarang, bool tersedia);
int hitungTersedia(const bool tersedia[], int jumlah);
bool cocokJudul(const string &judul, const string &kata);

int main() {
    string judul[MAKS_BUKU] = {"Laskar Pelangi", "Bumi Manusia", "Negeri 5 Menara",
                               "Filosofi Teras", "Dilan 1990", "Algoritma dan Pemrograman"};
    string pengarang[MAKS_BUKU] = {"Andrea Hirata", "Pramoedya A. Toer", "Ahmad Fuadi",
                                   "Henry Manampiring", "Pidi Baiq", "Rinaldi Munir"};
    bool tersedia[MAKS_BUKU] = {true, true, true, true, false, true};
    int jumlah_buku = 6;

    int pilihan = 0;
    do {
        cout << "\n=== Perpustakaan Mini ===\n";
        cout << "1. Daftar buku\n";
        cout << "2. Pinjam buku\n";
        cout << "3. Kembalikan buku\n";
        cout << "4. Cari judul\n";
        cout << "0. Selesai\n";
        pilihan = bacaBulat("Pilihan", 0, 4);

        switch (pilihan) {
            case 1:
                tampilkanDaftar(judul, pengarang, tersedia, jumlah_buku);
                break;
            case 2:
                pinjamBuku(judul, pengarang, tersedia, jumlah_buku);
                break;
            case 3:
                kembalikanBuku(judul, pengarang, tersedia, jumlah_buku);
                break;
            case 4:
                cariJudul(judul, pengarang, tersedia, jumlah_buku);
                break;
            default:
                cout << "Perpustakaan ditutup. Terima kasih.\n";
        }
    } while (pilihan != 0);
    return 0;
}

// Mencetak seluruh buku bernomor beserta statusnya dan ringkasan jumlah tersedia.
void tampilkanDaftar(const string judul[], const string pengarang[], const bool tersedia[], int jumlah) {
    cout << "\n";
    cetakKepala();
    for (int i = 0; i < jumlah; i++) {
        cetakBaris(i + 1, judul[i], pengarang[i], tersedia[i]);
    }
    cout << "Tersedia: " << hitungTersedia(tersedia, jumlah) << " dari " << jumlah << " buku\n";
}

// Memilih satu buku dari daftar lalu menandainya dipinjam bila masih tersedia.
void pinjamBuku(const string judul[], const string pengarang[], bool tersedia[], int jumlah) {
    tampilkanDaftar(judul, pengarang, tersedia, jumlah);
    int nomor = bacaBulat("Nomor buku yang dipinjam (0 batal)", 0, jumlah);
    if (nomor == 0) {
        cout << "Peminjaman dibatalkan.\n";
        return;
    }
    int i = nomor - 1;  // nomor 1..jumlah, indeks 0..jumlah-1
    if (!tersedia[i]) {
        cout << "Maaf, \"" << judul[i] << "\" sedang dipinjam.\n";
    } else {
        tersedia[i] = false;
        cout << "Berhasil: \"" << judul[i] << "\" dipinjam.\n";
    }
}

// Memilih satu buku dari daftar lalu menandainya tersedia bila memang sedang dipinjam.
void kembalikanBuku(const string judul[], const string pengarang[], bool tersedia[], int jumlah) {
    tampilkanDaftar(judul, pengarang, tersedia, jumlah);
    int nomor = bacaBulat("Nomor buku yang dikembalikan (0 batal)", 0, jumlah);
    if (nomor == 0) {
        cout << "Pengembalian dibatalkan.\n";
        return;
    }
    int i = nomor - 1;
    if (tersedia[i]) {
        cout << "\"" << judul[i] << "\" tidak sedang dipinjam.\n";
    } else {
        tersedia[i] = true;
        cout << "Berhasil: \"" << judul[i] << "\" dikembalikan.\n";
    }
}

// Mencetak semua buku yang judulnya memuat kata kunci (huruf besar/kecil diabaikan).
void cariJudul(const string judul[], const string pengarang[], const bool tersedia[], int jumlah) {
    string kata = bacaTeks("Kata kunci judul");
    int ditemukan = 0;
    cout << "\n";
    cetakKepala();
    for (int i = 0; i < jumlah; i++) {
        if (cocokJudul(judul[i], kata)) {
            cetakBaris(i + 1, judul[i], pengarang[i], tersedia[i]);
            ditemukan++;
        }
    }
    if (ditemukan == 0) {
        cout << "Tidak ada judul yang memuat \"" << kata << "\".\n";
    }
}

// Pembacaan aman bilangan bulat dalam rentang bawah..atas. Sisa baris dibuang supaya
// getline berikutnya tidak membaca baris kosong. Bila masukan habis (EOF), kembalikan bawah.
int bacaBulat(const string &label, int bawah, int atas) {
    int n = 0;
    cout << label << ": ";
    while (!(cin >> n) || n < bawah || n > atas) {
        if (cin.eof()) {
            return bawah;
        }
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Harus bilangan bulat " << bawah << " sampai " << atas << ". " << label << ": ";
    }
    cin.ignore(1000, '\n');
    return n;
}

// Membaca satu baris teks yang tidak kosong. Bila masukan habis (EOF), kembalikan string kosong.
string bacaTeks(const string &label) {
    string teks;
    cout << label << ": ";
    while (getline(cin, teks) && teks.empty()) {
        cout << "Tidak boleh kosong. " << label << ": ";
    }
    return teks;
}

// Mencetak baris judul kolom daftar buku.
void cetakKepala() {
    cout << left << setw(4) << "No" << setw(28) << "Judul" << setw(20) << "Pengarang" << "Status\n";
}

// Mencetak satu baris buku: nomor, judul, pengarang, dan statusnya.
void cetakBaris(int nomor, const string &judul, const string &pengarang, bool tersedia) {
    cout << left << setw(4) << nomor << setw(28) << judul << setw(20) << pengarang
         << (tersedia ? "tersedia" : "dipinjam") << "\n";
}

// Menghitung banyaknya buku yang berstatus tersedia.
int hitungTersedia(const bool tersedia[], int jumlah) {
    int banyak = 0;
    for (int i = 0; i < jumlah; i++) {
        if (tersedia[i]) {
            banyak++;
        }
    }
    return banyak;
}

// Benar bila judul memuat kata (tanpa membedakan huruf besar/kecil).
bool cocokJudul(const string &judul, const string &kata) {
    string j = judul;
    string k = kata;
    for (char &c : j) {
        c = static_cast<char>(tolower(static_cast<unsigned char>(c)));
    }
    for (char &c : k) {
        c = static_cast<char>(tolower(static_cast<unsigned char>(c)));
    }
    return j.find(k) != string::npos;
}
