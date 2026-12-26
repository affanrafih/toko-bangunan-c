#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <conio.h>
#include <windows.h>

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

int main(void) {
    return 0;
}