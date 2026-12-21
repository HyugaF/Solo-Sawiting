#include "sawit.h"

#include <stdio.h>

// Untuk menghitung hasil penjualan
static int hitungHasilTransaksi(const Transaksi *transaksi)
{
    if (transaksi == NULL) return 0;

    int pendapatan = 0;
    if (transaksi->selesai) {
        pendapatan = transaksi->berat * transaksi->harga - transaksi->ongkos;
    }
    return pendapatan + hitungHasilTransaksi(transaksi->next);
}

// Untuk menghitung pendapatan bulanan
Rekap hitungPendapatanBulan(const Pemain *pemain)
{
    Rekap rekap = {.panen = hitungPanen(pemain->bulan)};
    for (const Transaksi *transaksi = pemain->daftar; transaksi; transaksi = transaksi->next) {
        if (!transaksi->selesai) {
            rekap.kotor += transaksi->berat * transaksi->harga;
            rekap.ongkos += transaksi->ongkos;
        }
    }
    rekap.operasional = rekap.panen * BIAYA_KG;
    rekap.bersih = rekap.kotor - rekap.ongkos - rekap.operasional;
    rekap.sisaUtang = pemain->utang - rekap.bersih;
    if (rekap.sisaUtang < 0) rekap.sisaUtang = 0;
    return rekap;
}

// Untuk menampilkan estimasi pendapatan
void tampilEstimasi(const Pemain *pemain, Rekap rekap)
{
    int sisa = sisaPanen(pemain);
    tampilTransaksi(pemain, false);
    if (sisa > 0) {
        printf("Masih ada %d kg tanpa pembeli. Estimasi belum final.\n", sisa);
    }
    cetakUang("Penjualan kotor", rekap.kotor);
    cetakUang("Ongkos pengiriman", rekap.ongkos);
    cetakUang("Biaya operasional", rekap.operasional);
    cetakUang("Pendapatan bersih", rekap.bersih);
    if (sisa == 0) {
        cetakUang("Utang sebelumnya", pemain->utang);
        cetakUang("Sisa utang", rekap.sisaUtang);
        if (rekap.bersih > pemain->utang) cetakUang("Surplus", rekap.bersih - pemain->utang);
    }
}

// Untuk mencatat penjualan dan pembayaran utang
void tutupBulan(Pemain *pemain, Rekap rekap)
{
    for (Transaksi *transaksi = pemain->daftar; transaksi; transaksi = transaksi->next) {
        if (transaksi->bulan == pemain->bulan) transaksi->selesai = true;
    }
    if (rekap.bersih > pemain->utang) {
        pemain->surplus = rekap.bersih - pemain->utang;
    }
    pemain->utang = rekap.sisaUtang;
    pemain->rekap[pemain->bulan] = rekap;
    pemain->bulan++;
}

// Untuk menampilkan statistik keuangan
void tampilStatistik(const Pemain *pemain)
{
    printf("\nRekap %s | %d bulan | %s\n",
           pemain->nama, pemain->bulan, tentukanRank(pemain->utang));
    if (!pemain->bulan) {
        puts("Belum ada bulan yang selesai.");
        return;
    }
    int total = 0, kotor = 0, ongkos = 0, biaya = 0;
    puts("Bulan       A/kg B/kg C/kg   TBS/kg   Bersih (Rp)   Sisa utang (Rp)");
    for (int i = 0; i < pemain->bulan; i++) {
        const Rekap *rekap = &pemain->rekap[i];
        printf("%-10s", namaBulan[i]);
        for (int j = 0; j < BLOK; j++) {
            printf("%5d", panen[i][j]);
        }
        printf("%9d%14d%18d\n", rekap->panen, rekap->bersih, rekap->sisaUtang);
        total += rekap->panen;
        kotor += rekap->kotor;
        ongkos += rekap->ongkos;
        biaya += rekap->operasional;
    }
    printf("Total panen           %d kg\n", total);
    cetakUang("Penjualan kotor", kotor);
    cetakUang("Ongkos pengiriman", ongkos);
    cetakUang("Biaya operasional", biaya);
    cetakUang("Pendapatan bersih", hitungHasilTransaksi(pemain->daftar) - biaya);
    cetakUang("Sisa utang", pemain->utang);
    if (!pemain->utang) cetakUang("Surplus", pemain->surplus);
}
