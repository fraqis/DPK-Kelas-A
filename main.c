#include <stdio.h>
#include <stdlib.h>
#include "filedata.h"

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Cara Pakai:\n");
        printf("  %s 1 : Input MK\n", argv[0]);
        printf("  %s 2 : Input Mahasiswa\n", argv[0]);
        printf("  %s 3 : Input KRS\n", argv[0]);
        return 1;
    }

    int menu = atoi(argv[1]); //mengubah string menjadi integer
// --- Eksekusi Menu --- memilih aksi berdasarkan input user
    switch (menu) {
        case 1:
            inputMataKuliah();
            bacaFile(FILE_MK);
            break;
        case 2:
            inputMahasiswa();
            bacaFile(FILE_MHS);
            break;
        case 3:
            inputKRS();
            bacaFile(FILE_KRS);
            break;
        default:
            printf("Menu tidak valid (Pilih 1, 2, atau 3).\n");
    }

    return 0;
}