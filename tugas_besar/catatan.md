# Catatan Tugas Besar: Rental Kendaraan

Nama / NPM: (isi) / (isi)
Berkas: `rental.cpp`, `kendaraan.txt`
Tautan GitHub (folder tugas_besar): (isi)
Tautan video demo (YouTube, tidak publik): (isi)
Nomor kartu tantangan: (isi)

## 1. Apa yang dikerjakan program

Fitur inti: daftar kendaraan, tambah, sewa, kembalikan, rekap pendapatan. Fitur tambahan: cari berdasarkan jenis.

## 2. Cara kerja singkat

Data berupa larik struct `Kendaraan`. Saat dibuka, program memuat `kendaraan.txt` (jika belum ada, mulai kosong),
menjalankan menu berulang, lalu menyimpan saat pilihan 0.

## 3. Yang berubah dari Pertemuan 15 ke 16

Menambah cariJenis, muatArmada, simpanArmada. Rancangan tidak diganti.

## 4. Uji yang dilakukan

| Uji | Masukan | Hasil |
|---|---|---|
| Normal | daftar kendaraan, tambah, sewa, kembalikan, rekap pendapatan | sesuai hitungan |
| Salah tipe | `abc`, `3abc`, `2.5` pada angka | ditolak, ditanya ulang |
| Batas | MAKS = 3, tambah data ke-4 | muncul "Garasi penuh" |
| Berkas | simpan lalu buka lagi | data masih ada |

## 5. Yang belum selesai atau masih lemah

- Tarif belum bisa diubah dan kendaraan belum bisa dihapus.
- Tanggal sewa tidak dicatat, keterlambatan diketik manual.
- Baris berkas yang rusak dilewati saat dimuat dan hilang ketika disimpan ulang.

## 6. Deklarasi penggunaan AI

(isi)
