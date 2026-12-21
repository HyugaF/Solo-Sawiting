#ifndef SAWIT_H
#define SAWIT_H

#include <stdbool.h>

/* Aturan permainan */

#define UTANG_AWAL 17400000
#define BIAYA_KG 1500  // Biaya kebun per kg
#define BULAN 12
#define BLOK 3
#define PEMBELI 3
#define MAKS_NAMA 30
#define MAKS_REKOR 10

// Data pembeli
typedef struct {
    const char *nama;
    int kuota;   // kg per bulan
    int ongkos;  // rupiah per kiriman
} Pembeli;

// Data satu kiriman
typedef struct Transaksi {
    int id;
    int bulan;
    int pembeli;
    int berat;
    int harga;
    int ongkos;
    bool selesai;
    struct Transaksi *next;
} Transaksi;

// Rekap keuangan bulanan
typedef struct {
    int panen;
    int kotor;
    int ongkos;
    int operasional;
    int bersih;
    int sisaUtang;
} Rekap;

// Data pemain dan kebun
typedef struct {
    char nama[MAKS_NAMA + 1];
    int bulan;
    int utang;
    int surplus;
    int idBerikut;
    Transaksi *daftar;
    Rekap rekap[BULAN];
} Pemain;

// Rekor pelunasan utang
typedef struct {
    char nama[MAKS_NAMA + 1];
    int bulan;
    int surplus;
} Rekor;

/* Data kebun */
extern const char *const namaBulan[BULAN];
extern const int panen[BULAN][BLOK];
extern const Pembeli pembeli[PEMBELI];
extern const int harga[4][PEMBELI];

/* kebun.c */
int hitungPanen(int bulan);
int sisaPanen(const Pemain *pemain);
const char *tentukanRank(int utang);
void tampilPenawaran(int bulan);
void tampilKebun(const Pemain *pemain);

/* transaksi.c */
bool tambahTransaksi(Pemain *pemain, int tujuan, int berat);
void bebaskanTransaksi(Transaksi **daftar);
void tampilTransaksi(const Pemain *pemain, bool selesai);
void kelolaPengiriman(Pemain *pemain);

/* keuangan.c */
Rekap hitungPendapatanBulan(const Pemain *pemain);
void tampilEstimasi(const Pemain *pemain, Rekap rekap);
void tutupBulan(Pemain *pemain, Rekap rekap);
void tampilStatistik(const Pemain *pemain);

/* penyimpanan.c */
bool adaSimpanan(void);
bool simpanPermainan(const Pemain *pemain);
bool muatPermainan(Pemain *pemain);
void tampilRekor(void);
void tutupSesi(const Pemain *pemain);

/* terminal.c */
void bersihkanLayar(void);
bool ambilAngka(char **teks, int *hasil);
int bacaAngka(const char *pesan, int min, int maks);
bool namaValid(const char *nama);
bool bacaNama(char *nama);
void cetakUang(const char *label, int nilai);

#endif
