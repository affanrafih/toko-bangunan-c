# Inventory Toko Bangunan

## Deskripsi Program

Program berbasis terminal dengan bahasa C untuk mengelola daftar barang toko bangunan. Barang dibagi menjadi 5 kelompok: Semen, Cat, Keramik, Sanitasi, dan Elektronik. Setiap barang memiliki kelompok, nama, deskripsi, dan harga.

Fitur:

- **Tambah Data**: menambah barang ke kelompok tertentu.
- **Ubah Data**: mengubah nama, deskripsi, atau harga barang.
- **Hapus Data**: menghapus satu barang dengan konfirmasi.
- **Tampilkan Data**: menampilkan semua barang per kelompok.
- **Keluar**: menutup program.

Data disimpan di file teks `data.txt`, satu barang per baris:

```
kelompok|nama|deskripsi|harga
```

Kelompok disimpan sebagai angka: 0 = Semen, 1 = Cat, 2 = Keramik, 3 = Sanitasi, 4 = Elektronik.

## Cara Menjalankan

Program ini khusus Windows karena memakai `conio.h`.

**Dengan Dev-C++ atau Code::Blocks:** buka `toko_bangunan.c`, lalu compile dan run.

**Dengan terminal (GCC/MinGW):**

```
gcc toko_bangunan.c -o toko_bangunan
.\toko_bangunan.exe
```

Jalankan dari folder yang berisi `data.txt`.

**Navigasi menu:** gunakan panah atas/bawah lalu Enter, atau tekan T (tambah), U (ubah), H (hapus), L (tampilkan), K (keluar).

## Contoh Input

### Tambah Data (tekan T)

```
Pilih kelompok (1-5): 1
Nama      : Semen Tiga Roda
Deskripsi : Semen portland 40 kg
Harga     : 55000
```

### Ubah Data (tekan U)

```
Nomor barang (0 = batal): 1
Yang diubah (1-3): 3
Harga     : 58000
```

### Hapus Data (tekan H)

```
Nomor barang (0 = batal): 1
Hapus "Semen Tiga Roda"? (y/n): y
```

### Contoh Isi data.txt

```
0|Semen Tiga Roda|Semen portland 40 kg|55000
1|Cat Avian|Cat kayu dan besi 1 kg|70000
2|Keramik Roman|Ukuran 40x40 cm per dus|65000
3|Kran Onda|Kran air 1/2 inci|35000
4|Lampu Philips|Lampu LED 9 watt|30000
```

## Batasan

- Maksimal 100 barang.
- Jangan memakai tanda `|` pada nama atau deskripsi.
- Harga berupa angka bulat tanpa titik, misalnya `55000`.
