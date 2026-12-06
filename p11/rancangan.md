# Rancangan Top-Down: Perpustakaan Mini

Rancangan ini ditulis SEBELUM `perpustakaan.cpp` dibuat; kode hanya mengikuti apa yang sudah
diputuskan di sini (Format Rancangan Top-Down, enam bagian).

## 1. Masalah dan pengguna

Petugas perpustakaan kecil ingin mencatat status buku tanpa buku catatan. Ia perlu melihat daftar
buku beserta statusnya (tersedia atau dipinjam), mencatat saat buku dipinjam dan dikembalikan,
serta mencari buku dari sebagian judulnya ketika anggota menanyakannya. Pengguna: satu petugas,
di satu komputer, lewat terminal. Selesai berarti: status buku selalu benar, buku yang sedang
dipinjam tidak bisa dipinjam lagi, dan masukan salah tidak membuat program rusak.

## 2. Data yang disimpan (larik sejajar, indeks yang sama = satu buku)

| Larik | Tipe | Isi | Berubah selama program? |
|---|---|---|---|
| `judul[MAKS_BUKU]` | `string` | judul buku | tidak |
| `pengarang[MAKS_BUKU]` | `string` | nama pengarang | tidak |
| `tersedia[MAKS_BUKU]` | `bool` | `true` = ada di rak, `false` = sedang dipinjam | ya, saat pinjam dan kembali |
| `jumlah_buku` | `int` | banyaknya buku terpakai (6 dari daya tampung `MAKS_BUKU` = 20) | tidak |

Tanpa variabel global; hanya konstanta `MAKS_BUKU`. Nomor buku di layar = indeks + 1.

## 3. Bagan hierarki

```
main
 |- bacaBulat               (tingkat 2, dipakai main dan semua fungsi tingkat 1 yang membaca nomor)
 |- tampilkanDaftar         (tingkat 1)
 |    |- cetakKepala        (tingkat 2)
 |    |- cetakBaris         (tingkat 2)
 |    |- hitungTersedia     (tingkat 2)
 |- pinjamBuku              (tingkat 1)
 |    |- tampilkanDaftar
 |    |- bacaBulat
 |- kembalikanBuku          (tingkat 1)
 |    |- tampilkanDaftar
 |    |- bacaBulat
 |- cariJudul               (tingkat 1)
      |- bacaTeks           (tingkat 2)
      |- cetakKepala
      |- cocokJudul         (tingkat 2)
      |- cetakBaris
```

Fungsi yang dipakai dari beberapa tempat digambar di tiap pemakainya.

## 4. Tabel fungsi

| Fungsi | Tugas (satu kalimat) | Parameter | Mengembalikan | Tahap |
|---|---|---|---|---|
| `main` | Menu utama berulang: daftar, pinjam, kembalikan, cari, selesai | - | 0 | 1 |
| `bacaBulat(label, bawah, atas)` | Membaca bilangan bulat dalam rentang sampai sah | label, batas bawah, batas atas | `int` yang sah | 2 |
| `bacaTeks(label)` | Membaca satu baris teks yang tidak kosong | label | `string` | 2 |
| `cetakKepala()` | Mencetak judul kolom daftar buku | - | `void` | 2 |
| `cetakBaris(nomor, judul, pengarang, tersedia)` | Mencetak satu buku beserta statusnya | nilai satu buku | `void` | 2 |
| `hitungTersedia(tersedia, jumlah)` | Menghitung banyaknya buku yang tersedia | `tersedia` `const` | `int` banyak | 2 |
| `tampilkanDaftar(judul, pengarang, tersedia, jumlah)` | Mencetak seluruh buku bernomor dan ringkasan jumlah tersedia | semua `const` | `void` | 2 |
| `pinjamBuku(judul, pengarang, tersedia, jumlah)` | Memilih satu buku lalu menandainya dipinjam bila tersedia | `tersedia` diubah (tanpa `const`); `judul`, `pengarang` `const` | `void` | 3 |
| `kembalikanBuku(judul, pengarang, tersedia, jumlah)` | Memilih satu buku lalu menandainya tersedia bila sedang dipinjam | `tersedia` diubah (tanpa `const`); `judul`, `pengarang` `const` | `void` | 3 |
| `cocokJudul(judul, kata)` | Menentukan apakah judul memuat kata tanpa membedakan huruf besar/kecil | dua `const string&` | `bool` | 4 |
| `cariJudul(judul, pengarang, tersedia, jumlah)` | Mencetak semua buku yang judulnya memuat kata kunci | semua `const` | `void` | 4 |

Pemeriksaan B.5: tidak ada tugas yang memakai kata "dan" sebagai dua pekerjaan; semua nama
berupa kata kerja; `main` hanya menu dan pemanggilan; tidak ada data lewat variabel global.

## 5. Rencana tahap

1. **Tahap 1 (kerangka):** konstanta, semua prototipe sesuai tabel, `main` lengkap, sepuluh fungsi
   berupa stub. Dibangun dan dijalankan; titik awal 26 warning *unused parameter*.
2. **Tahap 2:** `bacaBulat`, `bacaTeks`, `cetakKepala`, `cetakBaris`, `hitungTersedia`, lalu
   `tampilkanDaftar`. Menu 1 sudah benar dan masukan salah sudah ditolak.
3. **Tahap 3:** `pinjamBuku` lalu `kembalikanBuku`. Menu 2 dan 3 bekerja.
4. **Tahap 4:** `cocokJudul` lalu `cariJudul`. Semua menu bekerja; uji dengan `contoh_masukan.txt`.

Setiap fungsi dirinci satu per satu: bangun, jalankan, coba menunya, baru lanjut.

## 6. Uji yang direncanakan

1. **Pinjam:** pinjam nomor 2 (Bumi Manusia) berhasil dan statusnya menjadi `dipinjam`; pinjam
   nomor 2 lagi ditolak ("sedang dipinjam").
2. **Kembalikan:** kembalikan nomor 5 (Dilan 1990, awalnya dipinjam) berhasil; kembalikan nomor 5
   sekali lagi ditolak ("tidak sedang dipinjam").
3. **Masukan salah:** ketik `abc` dan `99` pada nomor buku: ditolak dan diminta ulang, tidak ada
   perulangan tanpa akhir; ketik `0` membatalkan transaksi.
4. **Cari:** kata kunci `LASKAR` menemukan satu buku (huruf besar/kecil diabaikan); kata kunci
   `xyz` mencetak "Tidak ada judul yang memuat".

Keempat uji dijalankan sekaligus dengan `./perpustakaan < contoh_masukan.txt`.

## Catatan perubahan rancangan

- Pembantu `cetakKepala` dan `cetakBaris` dipisah dari `tampilkanDaftar` karena `cariJudul` memakai
  format baris yang sama; bagan dan tabel sudah diperbarui agar cocok dengan kode.
