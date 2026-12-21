[![Solo Sawiting, proyek akhir Praktikum Konsep Pemrograman. Klik untuk mulai bermain.](assets/banner.png)](#mulai-bermain)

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
