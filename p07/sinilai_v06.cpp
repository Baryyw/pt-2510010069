// SiNilai v0.6: laporan kelas yang tahan terhadap masukan salah.
#include <cctype>
#include <iomanip>
#include <iostream>
#include <string>

using namespace std;

int main()
{
    const double BOBOT_KEHADIRAN = 0.10;
    const double BOBOT_MINGGUAN = 0.45;
    const double BOBOT_UTS = 0.25;
    const double BOBOT_UAS = 0.20;

    int jumlah_mahasiswa = 0;
    cout << "=== SiNilai v0.6 ===\n";
    cout << "Jumlah mahasiswa: ";
    cin >> jumlah_mahasiswa;
    while (cin.fail() || jumlah_mahasiswa < 1)
    {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Input tidak valid. Masukkan jumlah mahasiswa: ";
        cin >> jumlah_mahasiswa;
    }
    cin.ignore(1000, '\n');

    cout << fixed << setprecision(2);

    double total_nilai = 0, nilai_tertinggi = -1;
    int jumlah_lulus = 0;
    int jumlah_a = 0, jumlah_b = 0, jumlah_c = 0, jumlah_d = 0, jumlah_e = 0;
    string nama_tertinggi;

    for (int i = 1; i <= jumlah_mahasiswa; i++)
    {
        string nama, npm;
        double kehadiran = 0, mingguan = 0, uts = 0, uas = 0;

        cout << "\n--- Mahasiswa ke-" << i << " dari " << jumlah_mahasiswa << " ---\n";

        // Validasi nama: harus ada huruf dan tidak boleh ada angka
        bool valid;
        cout << "Nama      : ";
        do
        {
            getline(cin, nama);
            bool ada_huruf = false;
            bool ada_angka = false;
            for (unsigned char c : nama)
            {
                if (isalpha(c)) ada_huruf = true;
                if (isdigit(c)) ada_angka = true;
            }
            valid = ada_huruf && !ada_angka;
            if (!valid) cout << "Nama tidak valid. Masukkan nama lagi: ";
        } while (!valid);

        // Rapikan nama: huruf pertama tiap kata kapital
        bool awal_kata = true;
        for (char &c : nama)
        {
            if (c == ' ')
            {
                awal_kata = true;
                continue;
            }
            c = awal_kata ? toupper(static_cast<unsigned char>(c))
                          : tolower(static_cast<unsigned char>(c));
            awal_kata = false;
        }

        cout << "NPM       : ";
        getline(cin, npm);

        cout << "Kehadiran : ";
        cin >> kehadiran;
        while (cin.fail() || kehadiran < 0 || kehadiran > 100)
        {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Kehadiran harus 0-100. Masukkan lagi: ";
            cin >> kehadiran;
        }

        cout << "Mingguan  : ";
        cin >> mingguan;
        while (cin.fail() || mingguan < 0 || mingguan > 100)
        {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Mingguan harus 0-100. Masukkan lagi: ";
            cin >> mingguan;
        }

        cout << "UTS       : ";
        cin >> uts;
        while (cin.fail() || uts < 0 || uts > 100)
        {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "UTS harus 0-100. Masukkan lagi: ";
            cin >> uts;
        }

        cout << "UAS       : ";
        cin >> uas;
        while (cin.fail() || uas < 0 || uas > 100)
        {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "UAS harus 0-100. Masukkan lagi: ";
            cin >> uas;
        }
        cin.ignore(1000, '\n');

        double nilai_akhir = kehadiran * BOBOT_KEHADIRAN + mingguan * BOBOT_MINGGUAN
                           + uts * BOBOT_UTS + uas * BOBOT_UAS;

        string huruf_mutu;
        if (nilai_akhir >= 80)      huruf_mutu = "A";
        else if (nilai_akhir >= 75) huruf_mutu = "B+";
        else if (nilai_akhir >= 70) huruf_mutu = "B";
        else if (nilai_akhir >= 65) huruf_mutu = "C+";
        else if (nilai_akhir >= 60) huruf_mutu = "C";
        else if (nilai_akhir >= 40) huruf_mutu = "D";
        else                        huruf_mutu = "E";

        bool lulus = nilai_akhir >= 60;

        cout << "  " << left << setw(20) << nama
             << right << setw(7) << nilai_akhir
             << "  " << left << setw(3) << huruf_mutu
             << (lulus ? "Lulus" : "Belum lulus") << "\n";

        total_nilai += nilai_akhir;
        if (lulus) jumlah_lulus++;

        switch (huruf_mutu[0])
        {
        case 'A': jumlah_a++; break;
        case 'B': jumlah_b++; break;
        case 'C': jumlah_c++; break;
        case 'D': jumlah_d++; break;
        default:  jumlah_e++; break;
        }

        if (nilai_akhir > nilai_tertinggi)
        {
            nilai_tertinggi = nilai_akhir;
            nama_tertinggi = nama;
        }
    }

    cout << "\n=== Laporan Kelas ===\n";
    cout << "Jumlah mahasiswa : " << jumlah_mahasiswa << "\n";
    cout << "Lulus            : " << jumlah_lulus << "\n";
    cout << "Belum lulus      : " << jumlah_mahasiswa - jumlah_lulus << "\n";
    cout << "Rata-rata kelas  : " << total_nilai / jumlah_mahasiswa << "\n";
    cout << "Tertinggi        : " << nama_tertinggi << " (" << nilai_tertinggi << ")\n";

    cout << "\nSebaran huruf mutu:\n";
    for (char huruf = 'A'; huruf <= 'E'; huruf++)
    {
        int banyak = 0;
        if (huruf == 'A')      banyak = jumlah_a;
        else if (huruf == 'B') banyak = jumlah_b;
        else if (huruf == 'C') banyak = jumlah_c;
        else if (huruf == 'D') banyak = jumlah_d;
        else                   banyak = jumlah_e;

        cout << huruf << " | ";
        for (int j = 1; j <= banyak; j++)
        {
            cout << "#";
        }
        cout << " " << banyak << "\n";
    }
    return 0;
}