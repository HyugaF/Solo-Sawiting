#include "sawit.h"

#include <stdio.h>

const char *const namaBulan[BULAN] = {
    "Januari", "Februari", "Maret", "April", "Mei", "Juni",
    "Juli", "Agustus", "September", "Oktober", "November", "Desember"
};

// Hasil panen tiap blok (kg)
const int panen[BULAN][BLOK] = {
    {500, 400, 300}, {600, 500, 400}, {700, 600, 500},
    {600, 600, 500}, {700, 700, 600}, {800, 700, 700},
    {900, 800, 700}, {900, 900, 800}, {800, 800, 700},
    {700, 600, 600}, {600, 500, 500}, {500, 500, 400}
};

// Kuota dan ongkos kirim tiap pembeli
const Pembeli pembeli[PEMBELI] = {
    {"Pabrik", 1800, 600000}, {"Koperasi", 1200, 180000}, {"Pengepul", 3000, 0}
};

// Harga beli per triwulan (Rp/kg)
const int harga[4][PEMBELI] = {
    {2700, 2470, 2190}, {2620, 2550, 2160},
    {2590, 2380, 2280}, {2800, 2540, 2240}
};

// Untuk menghitung total panen
int hitungPanen(int bulan)
{
    int total = 0;
    for (int i = 0; i < BLOK; i++) total += panen[bulan][i];
    return total;
}

// Untuk menghitung sisa panen
int sisaPanen(const Pemain *pemain)
{
    int sisa = hitungPanen(pemain->bulan);
    for (const Transaksi *transaksi = pemain->daftar; transaksi; transaksi = transaksi->next) {
        if (!transaksi->selesai) sisa -= transaksi->berat;
    }
    return sisa;
}

// Untuk menghitung persentase pelunasan utang
static double pelunasan(int utang)
{
    return 100.0 * (UTANG_AWAL - utang) / UTANG_AWAL;
}

// Untuk menentukan rank pemain
const char *tentukanRank(int utang)
{
    double persen = pelunasan(utang);
    if (persen >= 100) return "SSS - The Sawit Monarch";
    if (persen >= 85) return "SS - Raja Perkebunan";
    if (persen >= 70) return "S - Juragan Sawit";
    if (persen >= 55) return "A - Pengusaha Sawit";
    if (persen >= 40) return "B - Petani Terampil";
    if (persen >= 25) return "C - Petani Mandiri";
    if (persen >= 10) return "D - Pengelola Kebun";
    return "E - Petani Pemula";
}

// Untuk menampilkan penawaran pembeli
void tampilPenawaran(int bulan)
{
    printf("\nHarga TBS bulan %s\n", namaBulan[bulan]);
    puts("ID  Pembeli      Harga/kg     Kuota     Ongkir");
    for (int i = 0; i < PEMBELI; i++) {
        printf("%d   %-10s   Rp%-6d   %4d kg   Rp%d\n", i + 1, pembeli[i].nama,
               harga[bulan / 3][i], pembeli[i].kuota, pembeli[i].ongkos);
    }
    printf("Biaya operasional Rp%d/kg dari seluruh panen.\n", BIAYA_KG);
}

// Untuk menampilkan kondisi kebun
void tampilKebun(const Pemain *pemain)
{
    int total = hitungPanen(pemain->bulan);
    int sisa = sisaPanen(pemain);
    printf("\nSOLO SAWITING    %s (%d/12)\n", namaBulan[pemain->bulan], pemain->bulan + 1);
    printf("%s | %s\n", pemain->nama, tentukanRank(pemain->utang));
    cetakUang("Sisa utang", pemain->utang);
    double persenTampil = (int)(pelunasan(pemain->utang) * 10) / 10.0;
    printf("Pelunasan             %.1f%%\n\n", persenTampil);
    for (int i = 0; i < BLOK; i++) {
        char kodeBlok = (char)('A' + i);
        printf("Blok %c  %4d kg   ", kodeBlok, panen[pemain->bulan][i]);
    }
    printf("\nPanen %d kg | Dialokasikan %d kg | Tersisa %d kg\n", total, total - sisa, sisa);
    puts("\n1. Lihat penawaran pembeli     5. Riwayat transaksi");
    puts("2. Kelola pengiriman           6. Statistik keuangan");
    puts("3. Estimasi pendapatan         7. Simpan permainan");
    puts("4. Konfirmasi penjualan        0. Kembali ke menu utama");
}
