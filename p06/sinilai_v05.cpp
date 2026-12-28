// SiNilai v0.5: laporan kelas dengan tabel nilai, rekap, dan sebaran huruf mutu.
#include <iomanip>
#include <iostream>
#include <string>

using namespace std;

int main()
{
    int n = 0;
    cout << "=== SiNilai v0.5 ===\n";
    do
    {
        cout << "Jumlah mahasiswa (paling sedikit 1): ";
        cin >> n;
    } while (n < 1);

    cout << fixed << setprecision(2);

    // Akumulator, penghitung huruf mutu, dan data tertinggi
    double total_nilai = 0, nilai_tertinggi = -1;
    int jumlah_lulus = 0;
    int jumlah_a = 0, jumlah_b = 0, jumlah_c = 0, jumlah_d = 0, jumlah_e = 0;
    string nama_tertinggi;

    int urutan = 1;
    while (urutan <= n)
    {
        string nama, npm;
        double hadir = 0, tugas = 0, uts = 0, uas = 0;

        cout << "\n--- Mahasiswa ke-" << urutan << " dari " << n << " ---\n";
        cout << "Nama      : ";
        getline(cin >> ws, nama);
        cout << "NPM       : ";
        cin >> npm;
        cout << "Kehadiran : ";
        cin >> hadir;
        cout << "Mingguan  : ";
        cin >> tugas;
        cout << "UTS       : ";
        cin >> uts;
        cout << "UAS       : ";
        cin >> uas;

        const double akhir = 0.10 * hadir + 0.45 * tugas + 0.25 * uts + 0.20 * uas;
        const bool lulus = akhir >= 60;

        // Mulai dari E, lalu naik selama batasnya terpenuhi
        string huruf_mutu = "E";
        if (akhir >= 40) huruf_mutu = "D";
        if (akhir >= 60) huruf_mutu = "C";
        if (akhir >= 65) huruf_mutu = "C+";
        if (akhir >= 70) huruf_mutu = "B";
        if (akhir >= 75) huruf_mutu = "B+";
        if (akhir >= 80) huruf_mutu = "A";

        cout << "  " << left << setw(20) << nama
             << right << setw(7) << akhir << "  "
             << left << setw(3) << huruf_mutu
             << (lulus ? "Lulus" : "Belum lulus") << "\n";

        total_nilai += akhir;
        jumlah_lulus += lulus ? 1 : 0;

        switch (huruf_mutu[0])
        {
        case 'A': jumlah_a++; break;
        case 'B': jumlah_b++; break;
        case 'C': jumlah_c++; break;
        case 'D': jumlah_d++; break;
        default:  jumlah_e++; break;
        }

        if (akhir > nilai_tertinggi)
        {
            nilai_tertinggi = akhir;
            nama_tertinggi = nama;
        }
        urutan++;
    }

    cout << "\n=== Laporan Kelas ===\n"
         << "Jumlah mahasiswa : " << n << "\n"
         << "Lulus            : " << jumlah_lulus << "\n"
         << "Belum lulus      : " << n - jumlah_lulus << "\n"
         << "Rata-rata kelas  : " << total_nilai / n << "\n"
         << "Tertinggi        : " << nama_tertinggi << " (" << nilai_tertinggi << ")\n";

    cout << "\nSebaran huruf mutu:\n";
    for (char huruf = 'A'; huruf <= 'E'; huruf++)
    {
        int banyak = 0;
        if (huruf == 'A') banyak = jumlah_a;
        else if (huruf == 'B') banyak = jumlah_b;
        else if (huruf == 'C') banyak = jumlah_c;
        else if (huruf == 'D') banyak = jumlah_d;
        else banyak = jumlah_e;

        cout << huruf << " | ";
        for (int k = 0; k < banyak; k++)
        {
            cout << '#';
        }
        cout << ' ' << banyak << "\n";
    }
    return 0;
}