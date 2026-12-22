[![Solo Sawiting, proyek akhir Praktikum Konsep Pemrograman.](assets/banner.png)](#cara-kompilasi-dan-menjalankan)

# Solo Sawiting (CLI)

**Solo Sawiting** adalah game simulasi manajemen perkebunan kelapa sawit berbasis *Command Line Interface* (CLI) yang ditulis dalam bahasa C (standar C11). Proyek ini disusun sebagai Tugas Akhir Praktikum Konsep Pemrograman (Responsi 2) di Program Studi Informatika, Universitas Sebelas Maret.

- **Penyusun:** Farrel Hyuga Adeyahyan
- **NIM:** 21114012610050
- **Bahasa / Standar:** C (C11, pustaka standar saja)

---

## Ringkasan Permainan

![Informasi permainan Solo Sawiting](assets/information.png)

Pemain mengelola tiga blok kebun sawit (`Blok A`, `Blok B`, dan `Blok C`) dengan tanggungan utang awal sebesar **Rp17.400.000** (`UTANG_AWAL`). Tugas pemain adalah melunasi seluruh utang tersebut paling lambat pada penutupan bulan ke-12 (`Desember`).

Setiap bulan, pemain mengalokasikan hasil panen Tandan Buah Segar (TBS) ke tiga pilihan pembeli yang memiliki harga triwulanan, batas kuota, dan ongkos kirim masing-masing:

| ID | Pembeli | Kuota per Bulan | Ongkos Kirim per Kiriman | Harga Triwulan I-IV (Rp/kg) |
|----|---------|-----------------|--------------------------|-----------------------------|
| 1 | Pabrik | 1.800 kg | Rp600.000 | 2.700 / 2.620 / 2.590 / 2.800 |
| 2 | Koperasi | 1.200 kg | Rp180.000 | 2.470 / 2.550 / 2.380 / 2.540 |
| 3 | Pengepul | 3.000 kg | Rp0 | 2.190 / 2.160 / 2.280 / 2.240 |

### Aturan Perhitungan dan Alokasi

- Total panen bulanan tetap dari `Januari` sampai `Desember` (dimulai dari `1.200 kg` pada Januari hingga puncak `2.600 kg` pada Agustus).
- Setiap rencana pengiriman harus bernilai positif dan merupakan **kelipatan 100 kg**, tanpa melebihi kuota pembeli maupun sisa panen yang belum dialokasikan.
- Satu pembeli hanya dapat menerima **satu pengiriman per bulan**. Perubahan jumlah dilakukan melalui menu ubah berat atau hapus pengiriman.
- Biaya operasional kebun dikenakan sebesar **Rp1.500/kg** (`BIAYA_KG`) dari total panen bulan berjalan.
- Perhitungan akhir bulan:
  - `Pendapatan bersih = Penjualan kotor - Total ongkos kirim - Biaya operasional`
  - `Sisa utang` otomatis berkurang sebesar pendapatan bersih. Jika pendapatan bersih melebihi sisa utang, selisihnya dicatat sebagai `surplus`.
- Peringkat (*rank*) pemain meningkat mengikuti persentase pelunasan utang, mulai dari `E - Petani Pemula` (< 10%) hingga `SSS - The Sawit Monarch` (100%).

---

## Fitur Program

![Fitur permainan Solo Sawiting](assets/features.png)

1. **Menu Utama:** Memulai permainan baru, melanjutkan sesi tersimpan (`save.txt`), melihat papan peringkat (`rekor.txt`), membuka panduan bermain, dan keluar program.
2. **Dashboard Kebun:** Menampilkan bulan aktif (`1/12` s.d. `12/12`), nama petani, *rank*, sisa utang, persentase pelunasan, rincian hasil panen per blok, dan alokasi TBS.
3. **Informasi Penawaran Pembeli:** Menampilkan harga beli triwulan aktif, kuota maksimal, ongkos kirim tetap, serta tarif biaya operasional per kilogram.
4. **Pengelolaan Pengiriman (Linked List):** Menambah rencana kiriman, menampilkan daftar rencana, mencari transaksi berdasarkan ID (`#`), mengubah berat kiriman, serta menghapus rencana sebelum penjualan dikonfirmasi.
5. **Estimasi Pendapatan:** Menghitung proyeksi penjualan kotor, total ongkos kirim, biaya operasional, pendapatan bersih, dan sisa utang sebelum menutup bulan.
6. **Konfirmasi Penjualan & Tutup Bulan:** Mengunci seluruh transaksi bulan berjalan, memperbarui utang, dan mencatat rekap bulanan.
7. **Riwayat & Statistik Keuangan:** Menampilkan seluruh kiriman yang telah selesai dan tabel rekap produksi serta keuangan dari bulan pertama hingga bulan terakhir yang selesai.
8. **Penyimpanan & Papan Peringkat Lokal:** Menyimpan progres otomatis saat pergantian bulan dan kembali ke menu utama (`save.txt` berformat header `SAWIT1`), serta menyimpan hingga 10 kemenangan terbaik di `rekor.txt` berdasarkan bulan pelunasan tercepat dan surplus tertinggi.

---

## Struktur Proyek

| Berkas | Peran |
|--------|-------|
| `sawit.h` | Definisi konstanta aturan permainan, `struct` (`Pembeli`, `Transaksi`, `Rekap`, `Pemain`, `Rekor`), dan deklarasi fungsi antarmodul. |
| `main.c` | Titik masuk (`main`), alur menu utama, menu kebun, validasi mulai sesi, konfirmasi akhir bulan, dan penentuan menang/kalah. |
| `kebun.c` | Data statis bulan, tabel panen 2D, profil pembeli, harga triwulanan 2D, perhitungan panen, penentuan *rank*, serta tampilan penawaran dan dashboard kebun. |
| `transaksi.c` | Operasi *Single Linked List* (`Transaksi`) untuk tambah, cari berdasarkan ID, ubah berat, hapus, tampilkan daftar, dan pembebasan memori (`free`). |
| `keuangan.c` | Perhitungan rekap bulanan, rekursi akumulasi hasil transaksi selesai (`hitungHasilTransaksi`), tampilan estimasi, tutup bulan, dan tabel statistik. |
| `penyimpanan.c` | Penyimpanan dan pemuatan file `save.txt` dan `rekor.txt` dengan validasi format baris serta penulisan aman lewat file sementara. |
| `terminal.c` | Pembersihan layar lintas platform, pembacaan string aman via `fgets`, konversi angka tervalidasi (`strtol`), validasi nama, dan pemformatan rupiah. |
| `windows/solo-sawiting.exe` | Berkas biner bawaan untuk Windows 64-bit. |

---

## Cara Kompilasi dan Menjalankan

Program hanya menggunakan pustaka standar C (`stdio.h`, `stdlib.h`, `stdbool.h`, `string.h`, `limits.h`, `errno.h`, `ctype.h`) dan dikompilasi dengan standar **C11**.

### Linux, macOS, atau Git Bash

```bash
gcc -std=c11 -Wall -Wextra main.c kebun.c transaksi.c keuangan.c penyimpanan.c terminal.c -o solo-sawiting
./solo-sawiting
```

### Windows (PowerShell)

```powershell
gcc -std=c11 -Wall -Wextra main.c kebun.c transaksi.c keuangan.c penyimpanan.c terminal.c -o solo-sawiting.exe
.\solo-sawiting.exe
```

> **Catatan Teknis Mode Penyimpanan (`fopen` `"wx"`):**
> Fungsi `bukaFileTulis()` di `penyimpanan.c` menggunakan mode `"wx"` (fitur standar C11 untuk membuka file baru secara eksklusif). Pada Windows, pustaka runtime lama `msvcrt.dll` yang digunakan sebagian distribusi MinGW tidak mendukung sub-specifier `"x"`, sehingga pembuatan `save.txt` atau `rekor.txt` bisa gagal dengan pesan periksa izin tulis. Gunakan lingkungan dengan dukungan pustaka C11 penuh (Linux, macOS, WSL, atau toolchain Windows yang mendukung `"wx"`, misalnya UCRT C11) di folder yang memiliki izin baca dan tulis.

---

## Penerapan Materi Praktikum

| No | Materi | Lokasi Penerapan Utama |
|----|--------|------------------------|
| 1 | Data Type & Variable | `sawit.h` (`#define`, `int`, `const char *`, `bool`), `kebun.c` (`double`) |
| 2 | Operators & Expression | `hitungPendapatanBulan()` dan `tutupBulan()` di `keuangan.c` |
| 3 | Conditional | `mainkan()` (`switch-case`), `tentukanRank()` (`if`), `kelolaPengiriman()` |
| 4 | Loop | `main()` (`do-while`), `mainkan()` (`for`), `tampilStatistik()` (*nested loop*), `cariTransaksi()` (`while`) |
| 5 | Array (1D & 2D) | `namaBulan[12]`, `rekap[12]`, `panen[12][3]`, `harga[4][3]` |
| 6 | Function & Procedure | Pemisahan fungsi bernilai balik (`hitungPanen`, `sisaPanen`) dan prosedur `void` (`tampilKebun`, `tampilPenawaran`) |
| 7 | Pointers | Pointer ke struct (`Pemain *`, `Transaksi *`), *pointer-to-pointer* (`Transaksi **`), `malloc` & `free` |
| 8 | String | `fgets`, `strcspn`, `strlen`, `strcpy`, `strcmp`, `strspn`, `strchr` di `terminal.c` dan `penyimpanan.c` |
| 9 | Struct | `Pembeli`, `Transaksi`, `Rekap`, `Pemain`, `Rekor` di `sawit.h` |
| 10 | Single Linked List | `cariTransaksi()`, `tambahTransaksi()`, `ubahTransaksi()`, `hapusTransaksi()`, `tampilTransaksi()`, `bebaskanTransaksi()` di `transaksi.c` |
| 11 | Recursion | `hitungHasilTransaksi()` di `keuangan.c` untuk menjumlahkan hasil bersih transaksi selesai secara rekursif |

---

## Kredit dan Penafian

![Penafian hak cipta. Elemen anime digunakan sebagai referensi dan inspirasi kreatif. Hak cipta tetap milik pemilik masing-masing.](assets/disclaimer-id.png)

Penamaan proyek **Solo Sawiting** dan gelar *rank* dalam permainan terinspirasi secara kreatif dari seri *Solo Leveling* (novel karya Chugong serta adaptasi komik oleh h-goon dan DUBU / REDICE STUDIO). Seluruh hak cipta karya asli tersebut tetap menjadi milik pemegang hak masing-masing; proyek ini merupakan karya akademik independen tanpa afiliasi resmi.
