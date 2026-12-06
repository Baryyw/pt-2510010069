// Perpustakaan Mini (kerangka stub), Pertemuan 11: Perancangan Top-Down.
// Hanya main (menu + pemanggilan) yang lengkap. Semua fungsi tingkat 1 dan 2
// masih STUB: tidak punya logika, hanya mencetak penanda dan mengembalikan nilai tiruan.
// Isi satu per satu stub (TODO) setelah kerangka terbukti bisa dikompilasi dan dijalankan.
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

// ---------------- Stub tingkat 1 ----------------

// TODO: cetak seluruh buku bernomor beserta statusnya dan ringkasan jumlah tersedia.
void tampilkanDaftar(const string[], const string[], const bool[], int) {
    cout << "[STUB] tampilkanDaftar dipanggil\n";
}

// TODO: pilih satu buku dari daftar lalu tandai dipinjam bila masih tersedia.
void pinjamBuku(const string[], const string[], bool[], int) {
    cout << "[STUB] pinjamBuku dipanggil\n";
}

// TODO: pilih satu buku dari daftar lalu tandai tersedia bila memang sedang dipinjam.
void kembalikanBuku(const string[], const string[], bool[], int) {
    cout << "[STUB] kembalikanBuku dipanggil\n";
}

// TODO: cetak semua buku yang judulnya memuat kata kunci (huruf besar/kecil diabaikan).
void cariJudul(const string[], const string[], const bool[], int) {
    cout << "[STUB] cariJudul dipanggil\n";
}

// ---------------- Stub tingkat 2 ----------------

// TODO: pembacaan aman bilangan bulat dalam rentang bawah..atas (validasi, bersihkan sisa baris, tangani EOF).
// Stub sementara: baca apa adanya tanpa validasi; gagal baca/EOF menghasilkan 0 sehingga menu berhenti.
int bacaBulat(const string &label, int, int) {
    int n = 0;
    cout << "[STUB] bacaBulat. " << label << ": ";
    cin >> n;
    return n;
}

// TODO: baca satu baris teks yang tidak kosong; EOF mengembalikan string kosong.
string bacaTeks(const string &) {
    cout << "[STUB] bacaTeks dipanggil\n";
    return "stub";
}

// TODO: cetak baris judul kolom daftar buku.
void cetakKepala() {
    cout << "[STUB] cetakKepala dipanggil\n";
}

// TODO: cetak satu baris buku: nomor, judul, pengarang, dan statusnya.
void cetakBaris(int, const string &, const string &, bool) {
    cout << "[STUB] cetakBaris dipanggil\n";
}

// TODO: hitung banyaknya buku yang berstatus tersedia.
int hitungTersedia(const bool[], int) {
    cout << "[STUB] hitungTersedia dipanggil\n";
    return 0;
}

// TODO: benar bila judul memuat kata (tanpa membedakan huruf besar/kecil).
bool cocokJudul(const string &, const string &) {
    cout << "[STUB] cocokJudul dipanggil\n";
    return false;
}