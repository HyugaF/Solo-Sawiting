#include "sawit.h"

#include <stdio.h>

// Untuk memulai permainan baru
static bool mulaiPermainan(Pemain *pemain)
{
    if (adaSimpanan()) {
        int ganti = bacaAngka("Ganti permainan tersimpan? (1 ya, 0 batal): ", 0, 1);
        if (ganti != 1) return false;
    }
    pemain->utang = UTANG_AWAL;
    pemain->idBerikut = 1;
    if (!bacaNama(pemain->nama)) return false;
    if (!simpanPermainan(pemain)) {
        puts("Gagal membuat save.txt. Periksa izin tulis folder permainan.");
        return false;
    }
    puts("Tiga blok sawit kini milikmu. Lunasi Rp17.400.000 sebelum tahun berakhir.");
    return true;
}

// Untuk menampilkan hasil akhir
static void hasilAkhir(const Pemain *pemain)
{
    if (pemain->utang == 0) {
        puts("\nMenang! Utang kebun sudah lunas.");
    } else {
        puts("\nKalah. Tahun berakhir dan utang belum lunas.");
    }
    tampilStatistik(pemain);
    tutupSesi(pemain);
}

// Untuk memproses penjualan bulanan
static bool prosesPenjualan(Pemain *pemain)
{
    int sisa = sisaPanen(pemain);
    if (sisa > 0) {
        printf("Alokasikan dulu sisa panen %d kg.\n", sisa);
        return false;
    }

    Rekap bulanIni = hitungPendapatanBulan(pemain);
    tampilEstimasi(pemain, bulanIni);
    int konfirmasi = bacaAngka("Jual dan kunci transaksi? (1 ya, 0 batal): ", 0, 1);
    if (konfirmasi != 1) return false;
    bersihkanLayar();

    bool penjualanTerakhir = bulanIni.sisaUtang == 0 || pemain->bulan == BULAN - 1;
    if (penjualanTerakhir && !simpanPermainan(pemain)) {
        puts("Gagal menyimpan rencana terakhir. Penjualan belum dikonfirmasi.");
        return false;
    }
    tutupBulan(pemain, bulanIni);
    if (penjualanTerakhir) {
        hasilAkhir(pemain);
        return true;
    }
    if (!simpanPermainan(pemain)) {
        puts("Gagal menyimpan otomatis. Coba lagi melalui menu 7.");
    }
    return false;
}

// Untuk menjalankan menu kebun
static void mainkan(Pemain *pemain)
{
    for (;;) {
        tampilKebun(pemain);
        int pilihan = bacaAngka("Pilihan: ", 0, 7);
        if (pilihan >= 0) bersihkanLayar();
        switch (pilihan) {
            case 1: tampilPenawaran(pemain->bulan); break;
            case 2: kelolaPengiriman(pemain); break;
            case 3: tampilEstimasi(pemain, hitungPendapatanBulan(pemain)); break;
            case 4:
                if (prosesPenjualan(pemain)) return;
                break;
            case 5: tampilTransaksi(pemain, true); break;
            case 6: tampilStatistik(pemain); break;
            case 7:
                if (simpanPermainan(pemain)) {
                    puts("Permainan tersimpan.");
                } else {
                    puts("Gagal menyimpan permainan.");
                }
                break;
            default:
                if (simpanPermainan(pemain)) return;
                puts("Perubahan terakhir belum tersimpan.");
                if (pilihan < 0) return;
                if (bacaAngka("Keluar tanpa menyimpan? (1 ya, 0 batal): ", 0, 1) != 0) return;
        }
    }
}

// Untuk menampilkan panduan bermain
static void panduan(void)
{
    puts("\nPanduan Solo Sawiting");
    puts("Lunasi utang Rp17.400.000 paling lambat pada penjualan Desember.");
    puts("Tiga blok kebun menghasilkan tandan buah segar (TBS) setiap bulan.");
    puts("Harga berganti tiap tiga bulan. Bandingkan harga, kuota dan ongkos.");
    puts("Buka Kelola pengiriman, lalu pilih Tambah. Masukkan kelipatan 100 kg.");
    puts("Untuk mengubah atau menghapus rencana, pakai nomor setelah tanda #.");
    puts("Satu pembeli hanya menerima satu pengiriman per bulan.");
    puts("Ongkos per pengiriman tetap, berapa pun beratnya.");
    puts("Biaya kebun Rp1.500/kg. Cek estimasi sebelum mengonfirmasi penjualan.");
    puts("Setelah seluruh TBS terjual, hasil bersih otomatis membayar utang.");
    puts("Transaksi terkunci dan rank naik sesuai persentase pelunasan.");
    puts("Lunasi lebih awal untuk naik peringkat. Jika seri, surplus terbesar unggul.");
    puts("Satu slot disimpan otomatis tiap bulan dan saat kembali ke menu utama.");
}

// Untuk menjalankan menu utama
int main(void)
{
    int pilihan;
    do {
        puts("\nSOLO SAWITING\nSimulasi Perkebunan Sawit\n");
        puts("1. Permainan baru\n2. Lanjutkan permainan\n3. Papan peringkat");
        puts("4. Panduan bermain\n0. Keluar");
        pilihan = bacaAngka("Pilihan: ", 0, 4);
        if (pilihan > 0) bersihkanLayar();
        Pemain pemain = {0};
        switch (pilihan) {
            case 1:
                if (mulaiPermainan(&pemain)) mainkan(&pemain);
                break;
            case 2:
                if (muatPermainan(&pemain)) mainkan(&pemain);
                break;
            case 3: tampilRekor(); break;
            case 4: panduan(); break;
        }
        bebaskanTransaksi(&pemain.daftar);
    } while (pilihan > 0 && !feof(stdin) && !ferror(stdin));
    return 0;
}
