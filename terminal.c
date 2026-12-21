#include "sawit.h"

#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Untuk membersihkan layar terminal
void bersihkanLayar(void)
{
#ifdef _WIN32
    system("cls");
#else
    system("test -t 1 && clear 2>/dev/null");
#endif
}

// Untuk membaca satu baris masukan
static bool bacaBaris(char *teks, int ukuran)
{
    for (;;) {
        fflush(stdout);
        if (!fgets(teks, ukuran, stdin)) return false;
        if (strchr(teks, '\n') || feof(stdin)) {
            teks[strcspn(teks, "\r\n")] = '\0';
            return true;
        }
        int karakter;
        while ((karakter = getchar()) != '\n' && karakter != EOF) {}
        printf("Masukan terlalu panjang. Ulangi: ");
    }
}

// Untuk mengambil angka dari teks
bool ambilAngka(char **teks, int *hasil)
{
    char *akhir;
    errno = 0;
    long nilai = strtol(*teks, &akhir, 10);
    if (akhir == *teks || errno == ERANGE || nilai < 0 || nilai > INT_MAX) {
        return false;
    }
    if (*akhir && !isspace((unsigned char)*akhir)) return false;
    while (isspace((unsigned char)*akhir)) akhir++;
    *teks = akhir;
    *hasil = (int)nilai;
    return true;
}

// Untuk memvalidasi input angka
int bacaAngka(const char *pesan, int min, int maks)
{
    char baris[128];
    int angka;
    for (;;) {
        printf("%s", pesan);
        if (!bacaBaris(baris, sizeof baris)) return -1;
        char *teks = baris;
        if (ambilAngka(&teks, &angka) && *teks == '\0' && angka >= min && angka <= maks) {
            return angka;
        }
        if (maks == INT_MAX) {
            puts("Masukkan nomor transaksi berupa bilangan bulat positif.");
        } else {
            printf("Masukkan bilangan bulat dari %d sampai %d.\n", min, maks);
        }
    }
}

// Untuk memeriksa nama pemain
bool namaValid(const char *nama)
{
    size_t panjang = strlen(nama);
    if (panjang == 0 || panjang > MAKS_NAMA) return false;
    if (nama[0] == ' ' || nama[panjang - 1] == ' ') return false;
    for (size_t i = 0; i < panjang; i++) {
        if (iscntrl((unsigned char)nama[i])) return false;
    }
    return true;
}

// Untuk membaca nama pemain
bool bacaNama(char *nama)
{
    char teks[128];
    printf("Nama petani: ");
    while (bacaBaris(teks, sizeof teks)) {
        char *awal = teks + strspn(teks, " ");
        size_t panjang = strlen(awal);
        while (panjang > 0 && awal[panjang - 1] == ' ') {
            panjang--;
            awal[panjang] = '\0';
        }
        if (namaValid(awal)) {
            strcpy(nama, awal);
            return true;
        }
        printf("Nama harus berisi 1 sampai %d karakter. Nama: ", MAKS_NAMA);
    }
    return false;
}

// Untuk menampilkan nominal dalam rupiah
void cetakUang(const char *label, int nilai)
{
    printf("%-21s %sRp", label, nilai < 0 ? "-" : "");
    int nominal = abs(nilai);
    if (nominal >= 1000000) {
        printf("%d.%03d.%03d\n", nominal / 1000000, nominal / 1000 % 1000, nominal % 1000);
    } else if (nominal >= 1000) {
        printf("%d.%03d\n", nominal / 1000, nominal % 1000);
    } else {
        printf("%d\n", nominal);
    }
}
