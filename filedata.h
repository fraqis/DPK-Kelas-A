#ifndef FILEDATA_H_
#define FILEDATA_H_

// --- Konstanta ---
#define MAX_STR 100
#define FILE_MHS "mahasiswa_db.csv"
#define FILE_MK  "matakuliah_db.csv"
#define FILE_KRS "krs_db.csv"

// --- Struktur Data ---
typedef struct {
    char nim[20];
    char nama[MAX_STR];
    char prodi[50];
} Mahasiswa;

typedef struct {
    char kode[20];
    char nama[MAX_STR];
    int sks;
} MataKuliah;

// --- Prototipe Fungsi --- deklarasi
void inputMataKuliah();
void inputMahasiswa();
void inputKRS();
void bacaFile(const char *filename);

#endif