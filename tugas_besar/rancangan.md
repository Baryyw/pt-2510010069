# Rancangan Top-Down: Rental Kendaraan

Nama / NPM: (isi) / (isi)

## 1. Masalah dan pengguna

Pemilik rental kecil sering lupa kendaraan mana yang sedang disewa dan berapa pendapatan tiap unit. Program ini dipakai petugas rental untuk mendata kendaraan, menyewakan, menerima pengembalian beserta denda, dan merekap pendapatan. Dianggap selesai jika biaya dan denda cocok dengan hitungan tangan dan data tetap ada setelah program ditutup.

## 2. Data yang disimpan

Satu struct `Kendaraan` per catatan, disimpan dalam larik berdaya tampung `MAKS` dengan variabel jumlah terpakai.

| Ruang struct | Tipe | Isi | Berubah? |
|---|---|---|---|
| `plat` | `string` | nomor polisi, unik | tidak |
| `jenis` | `string` | merek atau tipe | tidak |
| `tarif` | `int` | rupiah per hari | tidak |
| `hariSewa` | `int` | 0 berarti tersedia | ya |
| `pendapatan` | `long long` | total pemasukan unit | ya |

Format satu baris berkas (`kendaraan.txt`): `plat|jenis|tarif|hariSewa|pendapatan`

## 3. Bagan hierarki

```
main
|- muatArmada   (tahap 3)
|- bacaBulat
|- tampilkanArmada
|- tambahKendaraan
    |- bacaTeks
    |- cariPlat
    |- bacaBulat
|- sewaKendaraan
    |- cariPlat
    |- bacaTeks
    |- bacaBulat
|- kembalikanKendaraan
    |- cariPlat
    |- bacaTeks
    |- bacaBulat
|- rekapPendapatan
|- cariJenis   (tahap 3)
    |- bacaTeks
|- simpanArmada   (tahap 3)
```

## 4. Tabel fungsi

| Fungsi | Tugas | Parameter | Kembalian | Tahap |
|---|---|---|---|---|
| `main` | Menjalankan menu berulang sampai pilihan 0. | - | `int` | 1 |
| `bacaBulat` | Membaca bilangan bulat dalam rentang sampai sah. | `string label, int bawah, int atas` | `int` | 1 |
| `bacaTeks` | Membaca teks tidak kosong tanpa tanda |. | `string label` | `string` | 2 |
| `cariPlat` | Mencari indeks kendaraan berdasarkan plat. | `const Kendaraan armada[], int n, string plat` | `int` | 2 |
| `tampilkanArmada` | Menampilkan semua kendaraan dan statusnya. | `const Kendaraan armada[], int n` | `void` | 2 |
| `tambahKendaraan` | Mendaftarkan kendaraan baru. | `Kendaraan armada[], int& n` | `void` | 2 |
| `sewaKendaraan` | Menyewakan kendaraan dan menghitung biaya. | `Kendaraan armada[], int n` | `void` | 2 |
| `kembalikanKendaraan` | Menerima pengembalian dan menghitung denda. | `Kendaraan armada[], int n` | `void` | 2 |
| `rekapPendapatan` | Menampilkan pendapatan per unit dan total. | `const Kendaraan armada[], int n` | `void` | 2 |
| `cariJenis` | Mencari kendaraan berdasarkan jenis. | `const Kendaraan armada[], int n` | `void` | 3 (Pertemuan 16) |
| `muatArmada` | Memuat data dari berkas teks. | `Kendaraan armada[], string nama_berkas` | `int` | 3 (Pertemuan 16) |
| `simpanArmada` | Menyimpan data ke berkas teks. | `const Kendaraan armada[], int n, string nama_berkas` | `bool` | 3 (Pertemuan 16) |

## 5. Rencana tahap

1. `main` dan `bacaBulat`, fungsi lain stub. Menu bisa dipilih.
2. bacaTeks, cariPlat, tampilkanArmada, tambahKendaraan, sewaKendaraan, kembalikanKendaraan, rekapPendapatan. Fitur inti bisa dicoba.
3. cariJenis, muatArmada, simpanArmada. Data tersimpan dan fitur tambahan jalan.

## 6. Uji yang direncanakan

- Normal: daftar kendaraan, tambah, sewa, kembalikan, rekap pendapatan.
- Salah tipe: `abc`, `3abc`, `2.5` pada masukan angka ditolak.
- Batas: `MAKS` diubah menjadi 3 lalu diisi sampai penuh.
- Berkas: pilih 0, buka lagi, data masih ada.
