#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "filedata.h"

// Fungsi untuk membersihkan enter diinput agar fgets tidak bermasalah
void bersihkanBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// Cek apakah NIM ada (agar KRS valid)
int cekNIM(const char *cari_nim) {
    FILE *fp = fopen(FILE_MHS, "r");
    if (!fp) return 0; // File tidak ada berarti NIM tidak ada
    
    char baris[200], nim_db[20], dummy[200]; 
    while (fgets(baris, sizeof(baris), fp)) {
        sscanf(baris, "%[^,],%[^\n]", nim_db, dummy);
        if (strcmp(nim_db, cari_nim) == 0) {
            fclose(fp);
            return 1; // Ada
        }
    }
    fclose(fp);
    return 0; // Tidak Ada
}

// --- MENU 1: INPUT MATA KULIAH ---
void inputMataKuliah() {
    int jumlah;
    printf("Jumlah Mata Kuliah baru: ");
    scanf("%d", &jumlah);
    bersihkanBuffer();

    FILE *fp = fopen(FILE_MK, "a"); // Mode Append (Tambah)
    
    // Tulis Header jika file kosong
    fseek(fp, 0, SEEK_END);
    if (ftell(fp) == 0) fprintf(fp, "Kode,NamaMK,SKS\n");

    MataKuliah mk;
    for (int i = 0; i < jumlah; i++) {
        printf("\nMK ke-%d\n", i+1);
        printf("Kode MK: ");
        fgets(mk.kode, 20, stdin);
        mk.kode[strcspn(mk.kode, "\n")] = 0; // Hapus enter

        printf("Nama MK: ");
        fgets(mk.nama, MAX_STR, stdin);
        mk.nama[strcspn(mk.nama, "\n")] = 0;

        printf("SKS    : ");
        scanf("%d", &mk.sks);
        bersihkanBuffer();

        fprintf(fp, "%s,%s,%d\n", mk.kode, mk.nama, mk.sks);
    }
    fclose(fp);
    printf("Data MK Disimpan!\n");
}

// --- MENU 2: INPUT MAHASISWA ---
void inputMahasiswa() {
    int jumlah;
    printf("Jumlah Mahasiswa baru: ");
    scanf("%d", &jumlah);
    bersihkanBuffer();

    FILE *fp = fopen(FILE_MHS, "a");
    fseek(fp, 0, SEEK_END);
    if (ftell(fp) == 0) fprintf(fp, "NIM,Nama,Prodi\n");

    Mahasiswa mhs;
    for (int i = 0; i < jumlah; i++) {
        printf("\nMahasiswa ke-%d\n", i+1);
        
        printf("NIM  : ");
        fgets(mhs.nim, 20, stdin);
        mhs.nim[strcspn(mhs.nim, "\n")] = 0;

        // Cek duplikat sederhana
        if (cekNIM(mhs.nim)) {
            printf("Error: NIM sudah ada! Lewati.\n");
            continue;
        }

        printf("Nama : ");
        fgets(mhs.nama, MAX_STR, stdin);
        mhs.nama[strcspn(mhs.nama, "\n")] = 0;

        printf("Prodi: ");
        fgets(mhs.prodi, 50, stdin);
        mhs.prodi[strcspn(mhs.prodi, "\n")] = 0;

        fprintf(fp, "%s,%s,%s\n", mhs.nim, mhs.nama, mhs.prodi);
    }
    fclose(fp);
    printf("Data Mahasiswa Disimpan!\n");
}

// --- MENU 3: INPUT KRS ---
void inputKRS() {
    char nim[20];
    int jumlah;

    printf("Masukkan NIM Mahasiswa: ");
    fgets(nim, 20, stdin);
    nim[strcspn(nim, "\n")] = 0;

    // Validasi NIM wajib ada
    if (!cekNIM(nim)) {
        printf("NIM tidak ditemukan! Input data mahasiswa dulu (Menu 2).\n");
        return;
    }

    printf("Ambil berapa MK? ");
    scanf("%d", &jumlah);
    bersihkanBuffer();

    FILE *fp = fopen(FILE_KRS, "a");
    fseek(fp, 0, SEEK_END);
    if (ftell(fp) == 0) fprintf(fp, "NIM,KodeMK\n");

    char kode[20];
    for (int i = 0; i < jumlah; i++) {
        printf("Kode MK ke-%d: ", i+1);
        fgets(kode, 20, stdin);
        kode[strcspn(kode, "\n")] = 0;

        fprintf(fp, "%s,%s\n", nim, kode);
    }
    fclose(fp);
    printf("KRS Disimpan!\n");
}

// Fungsi Baca File untuk Output
void bacaFile(const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (!fp) {
        printf("File %s belum ada.\n", filename);
        return;
    }
    char buffer[255];
    printf("\n--- ISI FILE %s ---\n", filename);
    while (fgets(buffer, 255, fp)) {
        printf("%s", buffer);
    }
    printf("---------------------------\n");
    fclose(fp);
}