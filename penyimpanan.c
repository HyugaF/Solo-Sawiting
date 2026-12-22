#include "sawit.h"

#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <string.h>

#define SIMPANAN "save.txt"
#define SESI_SELESAI "save.txt.selesai"
#define PERINGKAT "rekor.txt"

// Untuk membaca satu baris dari file
static bool barisFile(FILE *file, char *teks, int ukuran)
{
    char baris[128];
    if (!fgets(baris, sizeof baris, file) || !strchr(baris, '\n')) return false;
    size_t panjang = strcspn(baris, "\r\n");
    if (panjang >= (size_t)ukuran) return false;
    if (baris[panjang] == '\r' && baris[panjang + 1] != '\n') return false;
    baris[panjang] = '\0';
    strcpy(teks, baris);
    return true;
}

// Untuk memeriksa angka dalam file
static bool bacaNilai(FILE *file, int nilai[], int jumlah)
{
    char baris[128], *teks = baris;
    if (!barisFile(file, baris, sizeof baris)) return false;
    for (int i = 0; i < jumlah; i++) {
        if (!ambilAngka(&teks, &nilai[i])) return false;
    }
    return !*teks;
}

// Untuk membuka file baru secara aman tanpa menimpa file yang sudah ada
static FILE *bukaFileBaru(const char *jalur)
{
    errno = 0;
    FILE *ada = fopen(jalur, "r");
    if (ada) {
        fclose(ada);
        return NULL;
    }
    if (errno != ENOENT) return NULL;
    return fopen(jalur, "w");
}

// Untuk menyiapkan file penyimpanan
static FILE *bukaFileTulis(const char *tujuan, char namaTulis[64])
{
    strcpy(namaTulis, tujuan);
    FILE *file = bukaFileBaru(tujuan);
    if (file) return file;

    FILE *lama = fopen(tujuan, "r");
    if (!lama) return NULL;
    fgetc(lama);
    bool gagal = ferror(lama);
    fclose(lama);
    if (gagal) return NULL;

    for (int i = 0; i < 10; i++) {
        snprintf(namaTulis, 64, "%s.tmp%d", tujuan, i);
        file = bukaFileBaru(namaTulis);
        if (file) return file;
    }
    return NULL;
}

// Untuk menyelesaikan penulisan file
static bool selesaiMenulis(FILE *file, const char *sementara, const char *tujuan)
{
    bool gagal = ferror(file);
    if (fclose(file) != 0 || gagal) {
        remove(sementara);
        return false;
    }
    if (strcmp(sementara, tujuan) == 0) return true;
    if (rename(sementara, tujuan) == 0) return true;

    char cadangan[64];
    snprintf(cadangan, sizeof cadangan, "%s.bak", tujuan);
    FILE *lama = fopen(cadangan, "r");
    if (lama) {
        fclose(lama);
        remove(sementara);
        return false;
    }
    if (rename(tujuan, cadangan) == 0) {
        if (rename(sementara, tujuan) == 0) {
            remove(cadangan);
            return true;
        }
        if (rename(cadangan, tujuan) != 0) {
            printf("Data lama berada di %s.\n", cadangan);
        }
    }
    remove(sementara);
    return false;
}

// Untuk mengecek file simpanan
bool adaSimpanan(void)
{
    FILE *file = fopen(SIMPANAN, "r");
    if (!file) return false;
    fclose(file);
    return true;
}

// Untuk menyimpan permainan
bool simpanPermainan(const Pemain *pemain)
{
    char namaTulis[64];
    FILE *file = bukaFileTulis(SIMPANAN, namaTulis);
    if (!file) return false;
    fprintf(file, "SAWIT1\n%s\n%d %d %d\n", pemain->nama, pemain->bulan,
            pemain->utang, pemain->idBerikut);

    const Transaksi *transaksi = pemain->daftar;
    for (int bulan = 0; bulan <= pemain->bulan; bulan++) {
        int jumlah = 0;
        const Transaksi *berikutnya = transaksi;
        while (berikutnya && berikutnya->bulan == bulan) {
            jumlah++;
            berikutnya = berikutnya->next;
        }
        fprintf(file, "%d\n", jumlah);
        while (transaksi != berikutnya) {
            fprintf(file, "%d %d %d\n", transaksi->id, transaksi->pembeli, transaksi->berat);
            transaksi = transaksi->next;
        }
    }
    return selesaiMenulis(file, namaTulis, SIMPANAN);
}

// Untuk memverifikasi data simpanan
static bool bacaSimpanan(FILE *file, Pemain *pemain)
{
    char versi[32];
    int data[3];
    if (!barisFile(file, versi, sizeof versi) || strcmp(versi, "SAWIT1") != 0) return false;
    if (!barisFile(file, pemain->nama, sizeof pemain->nama)) return false;
    if (!namaValid(pemain->nama) || !bacaNilai(file, data, 3)) return false;
    int bulan = data[0], utang = data[1], idBerikut = data[2];
    if (bulan >= BULAN || idBerikut < 1 || idBerikut == INT_MAX) return false;

    for (int i = 0; i <= bulan; i++) {
        int jumlah;
        if (!bacaNilai(file, &jumlah, 1) || jumlah > PEMBELI) return false;
        for (int j = 0; j < jumlah; j++) {
            if (!bacaNilai(file, data, 3)) return false;
            int id = data[0], tujuan = data[1], berat = data[2];
            if (id < pemain->idBerikut || id >= idBerikut) return false;
            pemain->idBerikut = id;
            if (!tambahTransaksi(pemain, tujuan, berat)) return false;
        }
        if (i < bulan) {
            if (sisaPanen(pemain) != 0) return false;
            tutupBulan(pemain, hitungPendapatanBulan(pemain));
            if (!pemain->utang) return false;
        }
    }
    pemain->idBerikut = idBerikut;
    return utang == pemain->utang && fgetc(file) == EOF && !ferror(file);
}

// Untuk memuat permainan tersimpan
bool muatPermainan(Pemain *pemain)
{
    FILE *file = fopen(SIMPANAN, "r");
    if (!file) {
        puts("Belum ada permainan tersimpan. Jika save.txt sudah ada, periksa izin bacanya.");
        return false;
    }
    Pemain sementara = {.utang = UTANG_AWAL, .idBerikut = 1};
    bool valid = bacaSimpanan(file, &sementara);
    fclose(file);
    if (!valid) {
        bebaskanTransaksi(&sementara.daftar);
        puts("Simpanan tidak valid. Data tidak dimuat.");
        return false;
    }
    *pemain = sementara;
    return true;
}

// Untuk membaca data rekor
static int bacaRekor(Rekor rekor[])
{
    FILE *file = fopen(PERINGKAT, "r");
    if (!file) return 0;
    int jumlah;
    bool valid = bacaNilai(file, &jumlah, 1) && jumlah <= MAKS_REKOR;
    for (int i = 0; valid && i < jumlah; i++) {
        int data[2];
        valid = barisFile(file, rekor[i].nama, sizeof rekor[i].nama) &&
                namaValid(rekor[i].nama) && bacaNilai(file, data, 2) &&
                data[0] >= 1 && data[0] <= BULAN;
        if (valid) {
            rekor[i].bulan = data[0];
            rekor[i].surplus = data[1];
        }
    }
    valid = valid && fgetc(file) == EOF && !ferror(file);
    fclose(file);
    return valid ? jumlah : -1;
}

// Untuk menampilkan papan peringkat
void tampilRekor(void)
{
    Rekor rekor[MAKS_REKOR];
    int jumlah = bacaRekor(rekor);
    puts("\nPapan peringkat");
    if (jumlah < 0) {
        puts("File rekor rusak atau tidak bisa dibaca.");
        return;
    }
    if (jumlah == 0) {
        puts("Belum ada yang melunasi utang atau rekor belum tersedia.");
        return;
    }
    puts("No  Nama                             Bulan lunas   Surplus (Rp)");
    for (int i = 0; i < jumlah; i++) {
        printf("%2d  %-30s   %-10s %12d\n", i + 1, rekor[i].nama,
               namaBulan[rekor[i].bulan - 1], rekor[i].surplus);
    }
}

// Untuk membandingkan rekor pemain
static bool lebihUnggul(const Pemain *pemain, const Rekor *rekor)
{
    if (pemain->bulan == rekor->bulan) return pemain->surplus > rekor->surplus;
    return pemain->bulan < rekor->bulan;
}

// Untuk menyimpan rekor pemain
static bool simpanRekor(const Pemain *pemain)
{
    Rekor rekor[MAKS_REKOR + 1];
    int jumlah = bacaRekor(rekor);
    if (jumlah < 0) return false;
    int posisi = jumlah;
    while (posisi > 0 && lebihUnggul(pemain, &rekor[posisi - 1])) {
        rekor[posisi] = rekor[posisi - 1];
        posisi--;
    }
    if (posisi == MAKS_REKOR) return true;
    strcpy(rekor[posisi].nama, pemain->nama);
    rekor[posisi].bulan = pemain->bulan;
    rekor[posisi].surplus = pemain->surplus;
    if (jumlah < MAKS_REKOR) jumlah++;

    char namaTulis[64];
    FILE *file = bukaFileTulis(PERINGKAT, namaTulis);
    if (!file) return false;
    fprintf(file, "%d\n", jumlah);
    for (int i = 0; i < jumlah; i++) {
        fprintf(file, "%s\n%d %d\n", rekor[i].nama, rekor[i].bulan, rekor[i].surplus);
    }
    return selesaiMenulis(file, namaTulis, PERINGKAT);
}

// Untuk mengakhiri sesi permainan
void tutupSesi(const Pemain *pemain)
{
    FILE *arsip = fopen(SESI_SELESAI, "r");
    if (arsip) {
        fclose(arsip);
        puts("Pindahkan save.txt.selesai sebelum mengulangi penjualan terakhir.");
        return;
    }
    if (rename(SIMPANAN, SESI_SELESAI) != 0) {
        puts("Gagal menutup save.txt. Papan peringkat belum diubah.");
        return;
    }

    if (pemain->utang == 0 && !simpanRekor(pemain)) {
        puts("Kemenangan tidak dapat disimpan ke rekor.txt.");
        if (rename(SESI_SELESAI, SIMPANAN) == 0) {
            puts("Setelah memperbaiki file rekor, lanjutkan permainan dan konfirmasi lagi.");
        } else {
            puts("Untuk memulihkan sesi, ubah nama save.txt.selesai menjadi save.txt.");
        }
        return;
    }
    if (remove(SESI_SELESAI) != 0) {
        puts("Sesi ditutup, tetapi save.txt.selesai belum bisa dihapus.");
    }
}
