[![Solo Sawiting, game simulasi perkebunan sawit berbasis CLI.](assets/banner.png)](#cara-kompilasi-dan-menjalankan)

[Read in English](#english)

# Solo Sawiting (CLI)

**Solo Sawiting** adalah game simulasi manajemen perkebunan kelapa sawit berbasis *Command Line Interface* (CLI) yang ditulis dalam bahasa C (standar C11).

Pemain mengelola tiga blok kebun sawit (`Blok A`, `Blok B`, dan `Blok C`) dengan utang awal sebesar **Rp17.400.000** yang harus dilunasi paling lambat pada penutupan penjualan bulan ke-12 (`Desember`). Setiap bulan, pemain mengatur alokasi panen Tandan Buah Segar (TBS) ke pembeli yang tersedia; pendapatan bersih setelah biaya kebun dan ongkos kirim langsung digunakan untuk mencicil utang.

![Informasi permainan Solo Sawiting](assets/information.png)

## Ringkasan Permainan

Setiap bulan dari `Januari` hingga `Desember`, ketiga blok kebun menghasilkan jumlah panen tetap (mulai dari `1.200 kg` pada Januari hingga puncak `2.600 kg` pada Agustus). Pemain dapat menjual TBS ke tiga pembeli dengan kuota bulanan, ongkos kirim tetap per pengiriman, dan harga beli per kilogram yang berubah tiap triwulan (setiap 3 bulan):

| ID | Pembeli | Kuota per Bulan | Ongkos Kirim per Kiriman | Harga Triwulan I-IV (Rp/kg) |
|----|---------|-----------------|--------------------------|-----------------------------|
| 1 | Pabrik | 1.800 kg | Rp600.000 | 2.700 / 2.620 / 2.590 / 2.800 |
| 2 | Koperasi | 1.200 kg | Rp180.000 | 2.470 / 2.550 / 2.380 / 2.540 |
| 3 | Pengepul | 3.000 kg | Rp0 | 2.190 / 2.160 / 2.280 / 2.240 |

### Aturan Penjualan dan Perhitungan

- Berat tiap rencana pengiriman harus bernilai positif dan merupakan **kelipatan 100 kg**, tanpa melebihi kuota pembeli maupun sisa panen yang tersedia.
- Satu pembeli hanya menerima **satu pengiriman per bulan**. Perubahan alokasi dilakukan lewat menu ubah berat atau hapus pengiriman sebelum penjualan dikonfirmasi.
- Seluruh panen bulan berjalan dikenakan biaya operasional kebun sebesar **Rp1.500/kg**.
- Perhitungan akhir bulan:
  - `Pendapatan bersih = Penjualan kotor - Total ongkos kirim - Biaya operasional`
  - Sisa utang berkurang sebesar pendapatan bersih. Kelebihan pembayaran di atas sisa utang dicatat sebagai `surplus`.
- *Rank* pemain naik seiring persentase pelunasan utang, mulai dari `E - Petani Pemula` (< 10%) hingga `SSS - The Sawit Monarch` (100%).

## Fitur Program

![Fitur permainan Solo Sawiting](assets/features.png)

1. **Menu Utama:** Memulai permainan baru, melanjutkan sesi tersimpan (`save.txt`), menampilkan papan peringkat (`rekor.txt`), membaca panduan bermain, dan keluar.
2. **Dashboard Kebun:** Menampilkan bulan berjalan (`1/12` s.d. `12/12`), nama petani, *rank*, sisa utang, persentase pelunasan, hasil panen per blok, dan sisa alokasi TBS.
3. **Penawaran Pembeli:** Menampilkan daftar harga triwulan aktif, kuota maksimal, ongkos kirim tetap, serta tarif biaya operasional per kilogram.
4. **Pengelolaan Pengiriman:** Menambah rencana kiriman, melihat daftar rencana, mencari kiriman berdasarkan ID (`#`), mengubah berat, dan menghapus rencana sebelum bulan ditutup.
5. **Estimasi Pendapatan:** Menghitung proyeksi penjualan kotor, total ongkos kirim, biaya operasional, pendapatan bersih, dan sisa utang sebelum penjualan dikonfirmasi.
6. **Konfirmasi Penjualan & Tutup Bulan:** Mengunci transaksi bulan aktif, memotong utang, menyimpan rekap bulanan, dan memeriksa kondisi menang atau kalah.
7. **Riwayat & Statistik Keuangan:** Menampilkan seluruh kiriman yang telah selesai serta tabel rekap panen dan keuangan bulanan.
8. **Penyimpanan Otomatis & Papan Peringkat:** Menyimpan progres otomatis ke `save.txt` saat pergantian bulan maupun kembali ke menu utama, serta mencatat maksimal 10 kemenangan terbaik di `rekor.txt` (diurutkan dari bulan pelunasan tercepat lalu surplus terbesar).

## Struktur Berkas

| Berkas | Peran |
|--------|-------|
| `sawit.h` | Konstanta aturan permainan, definisi `struct` (`Pembeli`, `Transaksi`, `Rekap`, `Pemain`, `Rekor`), dan deklarasi fungsi antarmodul. |
| `main.c` | Titik masuk (`main`), alur menu utama, menu kebun, validasi sesi baru, konfirmasi tutup bulan, dan hasil akhir permainan. |
| `kebun.c` | Tabel panen 2D, data pembeli, tabel harga triwulanan 2D, fungsi perhitungan panen, penentuan *rank*, serta tampilan penawaran dan dashboard kebun. |
| `transaksi.c` | Pengelolaan daftar rencana dan riwayat pengiriman berbasis *single linked list* (`Transaksi`), termasuk tambah, cari ID, ubah berat, hapus, dan `free`. |
| `keuangan.c` | Perhitungan estimasi dan rekap keuangan bulanan, fungsi rekursif akumulasi penjualan (`hitungHasilTransaksi`), tutup bulan, dan tampilan statistik. |
| `penyimpanan.c` | Pembacaan dan penulisan `save.txt` serta `rekor.txt` dengan validasi format dan penulisan aman menggunakan berkas sementara. |
| `terminal.c` | Pembersihan layar lintas sistem operasi, pembacaan input aman berbasis `fgets`, parsing angka tervalidasi (`strtol`), validasi nama, dan format rupiah. |
| [`windows/solo-sawiting.exe`](windows/solo-sawiting.exe) | Berkas biner bawaan untuk Windows 64-bit. |

## Cara Kompilasi dan Menjalankan

Pengguna Windows 64-bit dapat mengekstrak arsip proyek lalu menjalankan `solo-sawiting.exe` di folder [windows](windows/). Untuk membangun langsung dari kode sumber di Linux, macOS, atau Windows, dibutuhkan kompiler GCC yang mendukung standar **C11** beserta pustaka standar C (tanpa library eksternal).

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

> **Catatan Mode Penyimpanan (`fopen` `"wx"`):**
> Modul `penyimpanan.c` menggunakan mode `"wx"` dari standar C11 untuk membuat berkas secara eksklusif. Pada Windows, pustaka runtime lama `msvcrt.dll` yang dipakai sebagian build MinGW belum mendukung sub-specifier `"x"`, sehingga penulisan `save.txt` atau `rekor.txt` dapat gagal. Jalankan di lingkungan yang mendukung penuh `fopen("wx")` (seperti Linux, macOS, WSL, atau toolchain Windows berbasis UCRT C11) pada folder dengan izin baca dan tulis.

![Penafian hak cipta. Elemen anime digunakan sebagai referensi dan inspirasi kreatif. Hak cipta tetap milik pemilik masing-masing.](assets/disclaimer-id.png)

## Hak Cipta dan Kredit

**Solo Sawiting** terinspirasi oleh *Solo Leveling*, novel karya Chugong yang diadaptasi menjadi komik oleh h-goon dengan ilustrasi DUBU (REDICE STUDIO). Seluruh hak cipta atas cerita, karakter, dan ilustrasi asli tetap berada pada pemegang hak masing-masing. Proyek ini merupakan karya independen dan tidak berafiliasi dengan kreator, penerbit, maupun tim produksi anime *Solo Leveling*.

---

## English

**Solo Sawiting** is a terminal-based (CLI) oil palm plantation management simulation written in C (C11 standard).

You manage three oil palm plots (`Blok A`, `Blok B`, and `Blok C`) alongside a starting debt of **Rp17,400,000**, which must be paid off by the end of `December` (month 12). Each month, you allocate your Fresh Fruit Bunch (TBS) harvest across available buyers; net earnings after farm operating costs and delivery fees go directly toward paying down the debt. Note that all in-game menus and messages are in Indonesian.

### Game Rules and Buyers

Every month from `Januari` to `Desember`, the three plots yield a fixed harvest (`1,200 kg` in January up to a peak of `2,600 kg` in August). Three buyers are available with monthly quotas, flat delivery fees per shipment, and quarterly buying prices that update every three months:

| ID | Buyer | Monthly Quota | Flat Delivery Fee | Quarterly Price Q1-Q4 (Rp/kg) |
|----|-------|---------------|-------------------|-------------------------------|
| 1 | Pabrik (Mill) | 1,800 kg | Rp600,000 | 2,700 / 2,620 / 2,590 / 2,800 |
| 2 | Koperasi (Cooperative) | 1,200 kg | Rp180,000 | 2,470 / 2,550 / 2,380 / 2,540 |
| 3 | Pengepul (Trader) | 3,000 kg | Rp0 | 2,190 / 2,160 / 2,280 / 2,240 |

- Every planned shipment must be positive and a **multiple of 100 kg**, within both the buyer's quota and your remaining unallocated harvest.
- Each buyer accepts at most **one shipment per month**. You can adjust weight or remove a planned shipment before confirming monthly sales.
- Farm operating expenses are fixed at **Rp1,500/kg** of the total monthly harvest.
- Monthly settlement:
  - `Net income = Gross sales - Total delivery fees - Operating expenses`
  - Your remaining debt decreases by the net income; any excess after clearing the debt is recorded as `surplus`.
- Player rank advances with debt repayment percentage, from `E - Petani Pemula` (< 10%) up to `SSS - The Sawit Monarch` (100%).

### Features

- **Main Menu:** Start a new game, resume from `save.txt`, view the local leaderboard (`rekor.txt`), read in-game instructions, or exit.
- **Plantation Dashboard:** Displays the current month (`1/12` to `12/12`), farmer name, rank, remaining debt, repayment percentage, per-plot yields, and unallocated harvest.
- **Buyer Offers:** Lists active quarterly prices, monthly quotas, delivery fees, and operating cost per kilogram.
- **Shipment Management:** Add planned shipments, inspect current plans, search by shipment ID (`#`), update weights, or delete entries prior to closing the month.
- **Earnings Estimates:** Previews gross revenue, delivery fees, operating expenses, net income, and projected remaining debt before committing sales.
- **Sales Confirmation & Month Closing:** Locks monthly transactions, applies net earnings to debt, logs monthly summaries, and checks win/loss conditions.
- **Transaction History & Financial Statistics:** Reviews completed shipments and monthly yield/financial tables.
- **Autosave & Local Leaderboard:** Automatically writes progress to `save.txt` after closing a month or returning to the main menu, and stores up to 10 winning runs in `rekor.txt` sorted by earliest completion month and highest surplus.

### Project Structure

| File | Responsibility |
|------|----------------|
| `sawit.h` | Game constants, `struct` definitions (`Pembeli`, `Transaksi`, `Rekap`, `Pemain`, `Rekor`), and module prototypes. |
| `main.c` | Entry point (`main`), main menu, plantation menu loop, session setup, sales confirmation, and win/loss handling. |
| `kebun.c` | 2D harvest schedule, buyer profiles, 2D quarterly price table, harvest calculation, rank evaluation, offers, and dashboard rendering. |
| `transaksi.c` | Singly linked list (`Transaksi`) operations for adding, ID lookup, editing weights, deleting, listing, and freeing shipments. |
| `keuangan.c` | Monthly settlement calculations, recursive completed-sales total (`hitungHasilTransaksi`), estimates, month closing, and financial summary table. |
| `penyimpanan.c` | Save/load logic for `save.txt` and `rekor.txt` with strict line validation and temporary-file safe replacement. |
| `terminal.c` | Cross-platform screen clearing, `fgets`-based safe input reading, `strtol` integer validation, name checks, and currency formatting. |
| [`windows/solo-sawiting.exe`](windows/solo-sawiting.exe) | Prebuilt 64-bit Windows executable. |

### Building and Running

On 64-bit Windows, extract the archive and run `solo-sawiting.exe` inside the [windows](windows/) directory. To compile from source on Linux, macOS, or Windows, use GCC with **C11** support and the standard C library (no external dependencies).

#### Linux, macOS, or Git Bash

```bash
gcc -std=c11 -Wall -Wextra main.c kebun.c transaksi.c keuangan.c penyimpanan.c terminal.c -o solo-sawiting
./solo-sawiting
```

#### Windows (PowerShell)

```powershell
gcc -std=c11 -Wall -Wextra main.c kebun.c transaksi.c keuangan.c penyimpanan.c terminal.c -o solo-sawiting.exe
.\solo-sawiting.exe
```

> **Note on `"wx"` File Mode (`fopen`):**
> `penyimpanan.c` opens save files with the C11 exclusive write mode `"wx"`. On Windows, older `msvcrt.dll` runtimes used by some MinGW builds do not support the `"x"` sub-specifier, causing `save.txt` or `rekor.txt` creation to fail. Run the program in an environment with full C11 `fopen("wx")` support (such as Linux, macOS, WSL, or a UCRT-based Windows C11 toolchain) inside a writable directory.

![Copyright disclaimer. Anime elements are used for reference and creative inspiration. All rights belong to their respective owners.](assets/disclaimer-en.png)

### Copyright and Credits

**Solo Sawiting** draws creative inspiration from *Solo Leveling*, a novel by Chugong adapted into a comic by h-goon and illustrated by DUBU (REDICE STUDIO). All rights to the original story, characters, and artwork remain with their respective owners. This project is an independent work with no affiliation to the creators, publishers, or anime production team behind *Solo Leveling*.
