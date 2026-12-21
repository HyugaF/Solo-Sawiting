#include "sawit.h"

#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

// Untuk mencari transaksi berdasarkan ID
static Transaksi *cariTransaksi(Transaksi *daftar, int id)
{
    while (daftar && daftar->id != id) daftar = daftar->next;
    return daftar;
}

// Untuk memeriksa data pengiriman
static const char *cekPengiriman(const Pemain *pemain, int tujuan, int berat,
                                 const Transaksi *transaksiLama)
{
    if (tujuan < 0 || tujuan >= PEMBELI) return "Pembeli tidak tersedia.";
    if (berat <= 0 || berat % 100 != 0) return "Berat harus kelipatan 100 kg dan positif.";
    if (berat > pembeli[tujuan].kuota) return "Berat melebihi kuota pembeli.";
    int tersedia = sisaPanen(pemain);
    if (transaksiLama != NULL) tersedia += transaksiLama->berat;
    if (berat > tersedia) return "Sisa panen tidak cukup.";

    for (const Transaksi *transaksi = pemain->daftar; transaksi; transaksi = transaksi->next) {
        if (transaksi == transaksiLama || transaksi->selesai) continue;
        if (transaksi->pembeli == tujuan) {
            return "Pembeli sudah dipilih. Gunakan menu ubah berat.";
        }
    }
    return NULL;
}

// Untuk menambah kiriman
bool tambahTransaksi(Pemain *pemain, int tujuan, int berat)
{
    const char *masalah = cekPengiriman(pemain, tujuan, berat, NULL);
    if (masalah) {
        puts(masalah);
        return false;
    }
    if (pemain->idBerikut >= INT_MAX - 1) {
        puts("ID transaksi habis.");
        return false;
    }
    Transaksi *transaksiBaru = malloc(sizeof *transaksiBaru);
    if (!transaksiBaru) {
        puts("Memori tidak cukup untuk pengiriman baru.");
        return false;
    }
    transaksiBaru->id = pemain->idBerikut++;
    transaksiBaru->bulan = pemain->bulan;
    transaksiBaru->pembeli = tujuan;
    transaksiBaru->berat = berat;
    transaksiBaru->harga = harga[pemain->bulan / 3][tujuan];
    transaksiBaru->ongkos = pembeli[tujuan].ongkos;
    transaksiBaru->selesai = false;
    transaksiBaru->next = NULL;

    Transaksi **ujung = &pemain->daftar;
    while (*ujung != NULL) {
        ujung = &(*ujung)->next;
    }
    *ujung = transaksiBaru;
    return true;
}

// Untuk mengubah berat kiriman
static void ubahTransaksi(Pemain *pemain, Transaksi *transaksi)
{
    int berat = bacaAngka("Berat pengganti (kg): ", 1, pembeli[transaksi->pembeli].kuota);
    if (berat < 0) return;
    const char *masalah = cekPengiriman(pemain, transaksi->pembeli, berat, transaksi);
    if (masalah) {
        puts(masalah);
    } else {
        transaksi->berat = berat;
        puts("Berat pengiriman diperbarui.");
    }
}

// Untuk menghapus kiriman
static void hapusTransaksi(Transaksi **tautan, Transaksi *target)
{
    while (*tautan != NULL && *tautan != target) {
        tautan = &(*tautan)->next;
    }
    if (*tautan != NULL) {
        *tautan = target->next;
        free(target);
    }
}

// Untuk membebaskan memori transaksi
void bebaskanTransaksi(Transaksi **daftar)
{
    while (*daftar != NULL) {
        hapusTransaksi(daftar, *daftar);
    }
}

// Untuk menampilkan rincian satu kiriman
static void cetakTransaksi(const Transaksi *transaksi)
{
    printf("#%-4d %-10s %-9s %4d kg x Rp%d  Ongkir Rp%d  %s\n",
           transaksi->id, namaBulan[transaksi->bulan], pembeli[transaksi->pembeli].nama,
           transaksi->berat, transaksi->harga, transaksi->ongkos,
           transaksi->selesai ? "Selesai" : "Rencana");
}

// Untuk menampilkan daftar kiriman
void tampilTransaksi(const Pemain *pemain, bool selesai)
{
    bool ada = false;
    puts(selesai ? "\nRiwayat transaksi" : "\nRencana pengiriman");
    for (const Transaksi *transaksi = pemain->daftar; transaksi; transaksi = transaksi->next) {
        if (transaksi->selesai == selesai) {
            cetakTransaksi(transaksi);
            ada = true;
        }
    }
    if (!ada) puts(selesai ? "Belum ada penjualan." : "Belum ada pengiriman.");
}

// Untuk mengelola pengiriman
void kelolaPengiriman(Pemain *pemain)
{
    for (;;) {
        int sisa = sisaPanen(pemain);
        printf("\nKelola pengiriman | Tersisa %d kg\n", sisa);
        puts("1. Tambah   2. Tampilkan   3. Cari ID   4. Ubah berat   5. Hapus   0. Kembali");
        int pilihan = bacaAngka("Pilihan: ", 0, 5);
        if (pilihan >= 0 && pilihan <= 2) bersihkanLayar();
        if (pilihan <= 0) return;
        if (pilihan == 1) {
            if (sisa == 0) {
                puts("Seluruh panen sudah dialokasikan.");
                continue;
            }
            tampilPenawaran(pemain->bulan);
            int idPembeli = bacaAngka("ID pembeli (0 untuk batal): ", 0, PEMBELI);
            if (idPembeli <= 0) continue;
            int tujuan = idPembeli - 1;
            int berat = bacaAngka("Berat (kelipatan 100 kg): ", 1, pembeli[tujuan].kuota);
            if (berat > 0 && tambahTransaksi(pemain, tujuan, berat)) {
                printf("Pengiriman #%d ditambahkan.\n", pemain->idBerikut - 1);
            }
        } else if (pilihan == 2) {
            tampilTransaksi(pemain, false);
        } else {
            int idTransaksi = bacaAngka("ID transaksi: ", 1, INT_MAX);
            if (idTransaksi < 0) return;
            bersihkanLayar();
            Transaksi *transaksi = cariTransaksi(pemain->daftar, idTransaksi);
            if (!transaksi) {
                puts("Transaksi tidak ditemukan.");
                continue;
            }
            cetakTransaksi(transaksi);
            if (pilihan == 3) continue;
            if (transaksi->selesai) {
                puts("Transaksi sudah dikonfirmasi dan terkunci.");
            } else if (pilihan == 4) {
                ubahTransaksi(pemain, transaksi);
            } else if (bacaAngka("Hapus pengiriman? (1 ya, 0 batal): ", 0, 1) == 1) {
                hapusTransaksi(&pemain->daftar, transaksi);
                puts("Pengiriman dihapus.");
            }
        }
    }
}
