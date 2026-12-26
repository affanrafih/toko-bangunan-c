#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <conio.h>

#define MAKS 100
#define NAMA_FILE "data.txt"

struct Barang {
    int kelompok;
    char nama[50];
    char deskripsi[100];
    long harga;
};

struct Barang data[MAKS];
int jumlah = 0;

const char *kelompok[5] = {"Semen", "Cat", "Keramik", "Sanitasi", "Elektronik"};

int menuUtama(void) {
    const char *menu[5] = {"(T)ambah Data", "(U)bah Data", "(H)apus Data", "Tampi(l)kan Data", "(K)eluar"};
    const char tombol[5] = {'t', 'u', 'h', 'l', 'k'};
    int posisi = 0, i, c;

    while (1) {
        system("cls");
        printf("=== INVENTORY TOKO BANGUNAN ===\n\n");
        for (i = 0; i < 5; i++) {
            if (i == posisi)
                printf(">> %s\n", menu[i]);
            else
                printf("   %s\n", menu[i]);
        }

        c = getch();
        if (c == 0 || c == 224) {
            c = getch();
            if (c == 72) posisi--;
            if (c == 80) posisi++;
            if (posisi < 0) posisi = 4;
            if (posisi > 4) posisi = 0;
        } else if (c == 13) {
            return posisi;
        } else {
            for (i = 0; i < 5; i++)
                if (tolower(c) == tombol[i]) return i;
        }
    }
}

int main() {
    int pilihan;

    while ((pilihan = menuUtama()) != 4) {
        system("cls");
        printf(" %d \n", pilihan);
        printf("\nTekan sembarang tombol untuk kembali ke menu utama");
        getch();
    }
    return 0;
}