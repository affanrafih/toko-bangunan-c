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

void muatData() {
    FILE *f = fopen(NAMA_FILE, "r");
    struct Barang b;

    if (f == NULL) return;

    while (jumlah < MAKS && fscanf(f, " %d|%49[^|]|%99[^|]|%ld", 
        &b.kelompok, b.nama, b.deskripsi, &b.harga) == 4) {
        if (b.kelompok >= 0 && b.kelompok < 5)
            data[jumlah++] = b;
    }
    fclose(f);
}

void simpanData() {
    FILE *f = fopen(NAMA_FILE, "w");
    int i;

    if (f == NULL) {
        printf("Gagal menyimpan data!\n");
        return;
    }
    for (i = 0; i < jumlah; i++) {
        fprintf(f, "%d|%s|%s|%ld\n", data[i].kelompok, data[i].nama,
                data[i].deskripsi, data[i].harga);
        }
    fclose(f);
}

void bersihkan() {
    while (getchar() != '\n');
}

long bacaAngka(long min, long maks) {
    long angka;

    do {
        angka = -1;
        scanf("%ld", &angka);
        bersihkan();
        if (angka < min || angka > maks)
            printf("Masukkan angka %ld sampai %ld: ", min, maks);
    } while (angka < min || angka > maks);

    return angka;
}

void bacaNama(char nama[]) {
    printf("Nama      : ");
    scanf(" %49[^\n]", nama);
    bersihkan();
}

void bacaDeskripsi(char deskripsi[]) {
    printf("Deskripsi : ");
    scanf(" %99[^\n]", deskripsi);
    bersihkan();
}

int pilihKelompok() {
    int i;
    for (i = 0; i < 5; i++)
        printf("  %d. %s\n", i + 1, kelompok[i]);
    printf("Pilih kelompok (1-5): ");
    return bacaAngka(1, 5) - 1;
}

void tambahData() {
    struct Barang b;

    if (jumlah == MAKS) {
        printf("Data sudah penuh.\n");
        return;
    }
    b.kelompok = pilihKelompok();
    bacaNama(b.nama);
    bacaDeskripsi(b.deskripsi);
    printf("Harga     : ");
    b.harga = bacaAngka(1, 2000000000L);

    data[jumlah] = b;
    jumlah++;
    simpanData();
    printf("Data berhasil ditambahkan.\n");
}

void tampilData() {
    int k, i, ada;

    for (k = 0; k < 5; k++) {
        printf("\n=== %s ===\n", kelompok[k]);
        ada = 0;
        for (i = 0; i < jumlah; i++) {
            if (data[i].kelompok == k) {
                printf("%3d. %s - Rp%ld\n     %s\n", i + 1, data[i].nama, data[i].harga, data[i].deskripsi);
                ada = 1;
            }
        }
        if (!ada) printf("  (belum ada data)\n");
    }
}

int pilihBarang() {
    if (jumlah == 0) {
        printf("Data masih kosong.\n");
        return -1;
    }
    tampilData();
    printf("\nNomor barang (0 = batal): ");
    return bacaAngka(0, jumlah) - 1;
}

void ubahData() {
    int i = pilihBarang();
    int pilihan;

    if (i < 0) return;

    printf("\n1. Nama\n2. Deskripsi\n3. Harga\n");
    printf("Yang diubah (1-3): ");
    pilihan = bacaAngka(1, 3);

    if (pilihan == 1) bacaNama(data[i].nama); 
    else if (pilihan == 2) bacaDeskripsi(data[i].deskripsi); 
    else 
        printf("Harga     : ");
        data[i].harga = bacaAngka(1, 2000000000L);    

    simpanData();
    printf("Data berhasil diubah.\n");
}

void hapusData() {
    int i = pilihBarang();
    char yakin;

    if (i < 0) return;

    printf("Hapus \"%s\"? (y/n): ", data[i].nama);
    scanf(" %c", &yakin);
    bersihkan();
    if (yakin != 'y' && yakin != 'Y') return;

    for (; i < jumlah - 1; i++)
        data[i] = data[i + 1];
    jumlah--;
    simpanData();
    printf("Data berhasil dihapus.\n");
}

int menuUtama() {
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

void tungguTombol(void) {
    int c = getch();
    if (c == 0 || c == 224) getch();
}

int main() {
    int pilihan;

    muatData();
    while ((pilihan = menuUtama()) != 4) {
        system("cls");
        if(pilihan == 0) tambahData();
        else if(pilihan == 1) ubahData();
        else if(pilihan == 2) hapusData();
        else tampilData();

        printf("\nTekan sembarang tombol untuk kembali ke menu utama");
        tungguTombol();
    }
    return 0;
}