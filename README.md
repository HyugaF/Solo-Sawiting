[![Solo Sawiting, proyek akhir Praktikum Konsep Pemrograman. Klik untuk mulai bermain.](assets/banner.png)](#mulai-bermain)

[Read in English](#english)

Di **Solo Sawiting (CLI)**, tiga blok kebun sawit dan utang **Rp17.400.000** datang satu paket. Kamu punya waktu sampai penjualan Desember untuk melunasinya. Setiap bulan, kamu menentukan berapa kilogram sawit yang akan dijual ke pabrik, koperasi, atau pengepul. Uang yang tersisa setelah membayar biaya kebun dan ongkos kirim langsung menjadi cicilan bulan itu.

![Informasi permainan Solo Sawiting](assets/information.png)

## Mulai bermain

Pengguna Windows 64-bit (x64) bisa [**mengunduh solo-sawiting.exe**](https://github.com/HyugaF/Solo-Sawiting/raw/refs/heads/main/windows/solo-sawiting.exe) dan langsung bermain tanpa memasang GCC. Kalau kamu sudah mengunduh ZIP proyek ini, ekstrak dulu isinya. Klik dua kali `solo-sawiting.exe` di folder [windows](windows/) untuk menjalankan game.

### Kompilasi dari kode sumber

Untuk mengompilasi Solo Sawiting di Linux, macOS, atau Windows, kamu perlu GCC yang mendukung C11 beserta pustaka standar C. Di Windows, kamu bisa memakai GCC dari MinGW-w64.

Di halaman GitHub proyek ini, pilih **Code → Download ZIP**. Ekstrak isinya ke folder yang memberi kamu akses baca dan tulis agar game bisa menyimpan kemajuanmu. Buka terminal di folder yang berisi `main.c` dan `sawit.h`, lalu ketik `gcc --version` untuk memastikan GCC sudah terpasang.

Begitu nomor versi GCC muncul, kamu bisa mengompilasi keenam file `.c` menjadi satu program. Jika kamu menggunakan terminal Linux, macOS, atau Git Bash, jalankan kedua perintah berikut secara berurutan.

```bash
gcc -std=c11 *.c -o solo-sawiting
./solo-sawiting
```

Di Windows PowerShell, gunakan perintah berikut sebagai gantinya. Setelah kompilasi selesai, baris kedua akan membuka menu utama Solo Sawiting.

```powershell
gcc -std=c11 main.c kebun.c transaksi.c keuangan.c penyimpanan.c terminal.c -o solo-sawiting.exe
.\solo-sawiting.exe
```

![Fitur permainan Solo Sawiting](assets/features.png)

**Solo Sawiting ringan dan bisa dimainkan tanpa internet.** Laptop yang biasa kamu pakai untuk kuliah pun cukup untuk mengelola tiga blok kebun sawit. Berkat penyimpanan otomatis setiap pergantian bulan, kamu bisa bermain sebentar di sela kuliah dan melanjutkannya di rumah.

Harga jual tertinggi belum tentu memberi keuntungan terbesar. Dengan **estimasi pendapatan**, kamu bisa mencoba berbagai strategi penjualan dan membandingkan hasil bersihnya sebelum mengambil keputusan. Biaya kebun dan ongkos kirim sudah masuk hitungan, jadi kalkulator boleh istirahat.

**Statistik keuangan** memperlihatkan seberapa cepat utangmu berkurang dari bulan ke bulan. Begitu lunas, kamu menyandang gelar **The Sawit Monarch (SSS)**. Papan peringkat lokal menyimpan sepuluh kemenangan terbaik, jadi kamu bisa mengejar rekor pribadi atau menantang teman untuk melunasi utang lebih cepat.

![Penafian hak cipta. Elemen anime digunakan sebagai referensi dan inspirasi kreatif. Hak cipta tetap milik pemilik masing-masing.](assets/disclaimer-id.png)

---

## English

In **Solo Sawiting (CLI)**, you get three plots of oil palm trees and **Rp17,400,000** in debt to go with them. You have until the December sale to pay it off. Each month, you decide how much of your harvest to sell to the mill, the cooperative, or a local trader. Once you cover farm and delivery costs, the rest goes straight toward your debt.

### Getting started

On 64-bit Windows (x64), you can [**download solo-sawiting.exe**](https://github.com/HyugaF/Solo-Sawiting/raw/refs/heads/main/windows/solo-sawiting.exe) and play without installing GCC. If you already have the project ZIP, extract it and double-click `solo-sawiting.exe` in the [windows folder](windows/). The game menus are in Indonesian. Choose **Permainan baru** to start a new game or **Lanjutkan permainan** to resume a saved game.

#### Building from source

To build Solo Sawiting on Linux, macOS, or Windows, you’ll need GCC with C11 support and the C standard library. On Windows, you can use GCC from MinGW-w64.

On the project’s GitHub page, select **Code → Download ZIP**. Extract the archive to a folder where you have read and write access so the game can save your progress. Open a terminal in the folder containing `main.c` and `sawit.h`, then run `gcc --version` to check that GCC is installed.

Once you see the version number, you’re ready to compile all six `.c` files into a single program. On Linux, macOS, or Git Bash, run these commands in order.

```bash
gcc -std=c11 *.c -o solo-sawiting
./solo-sawiting
```

If you’re using Windows PowerShell, use the commands below. The first builds the executable, and the second opens the main menu.

```powershell
gcc -std=c11 main.c kebun.c transaksi.c keuangan.c penyimpanan.c terminal.c -o solo-sawiting.exe
.\solo-sawiting.exe
```

### Features

**Solo Sawiting is lightweight and runs offline.** The same laptop you take to class can handle all three plots. The game saves automatically at the end of each month, so you can play between classes and pick up where you left off at home.

The highest offer doesn’t always leave you with the most money. **Earnings estimates** let you compare different ways to split your harvest before you commit to a sale. They already account for farm and delivery costs, so you can give your calculator a break.

**Monthly financial reports** show how quickly you’re paying down your debt. Pay it off and you’ll earn the title of **The Sawit Monarch (SSS)**. The local leaderboard records the ten best finishes on your device, so you can try to beat your own record or challenge a friend to pay off the debt sooner.

![Copyright disclaimer. Anime elements are used for reference and creative inspiration. All rights belong to their respective owners.](assets/disclaimer-en.png)

---

## Hak cipta dan kredit

**Solo Sawiting** adalah proyek tugas akhir independen yang terinspirasi oleh *Solo Leveling*, novel karya Chugong. h-goon mengadaptasi novel tersebut menjadi [komik](https://yenpress.com/series/solo-leveling-comic) dengan ilustrasi karya DUBU (REDICE STUDIO). Versi digital komik ini juga tersedia di [Tappytoon](https://www.tappytoon.com/en/book/solo-leveling-official).

Hak cipta atas karya asli, karakter, dan ilustrasi *Solo Leveling* tetap berada pada pemegang hak masing-masing. Proyek ini tidak berafiliasi dengan kreator, penerbit, maupun tim produksi anime *Solo Leveling*.

[Anime Solo Leveling](https://sololeveling-anime.net/) © Solo Leveling Animation Partners

## Copyright and credits

**Solo Sawiting** is an independent student project inspired by *Solo Leveling*, a novel by Chugong. h-goon adapted the novel into a [comic](https://yenpress.com/series/solo-leveling-comic) illustrated by DUBU (REDICE STUDIO). The digital comic is also available on [Tappytoon](https://www.tappytoon.com/en/book/solo-leveling-official).

The respective rights holders retain all rights to the original *Solo Leveling* story, characters, and artwork. This project has no affiliation with the creators, publishers, or anime production team behind *Solo Leveling*.

[Official Solo Leveling anime](https://sololeveling-anime.net/) © Solo Leveling Animation Partners
