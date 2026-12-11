# Sistem Kasir & Reservasi Restoran (CLI - Bahasa C)

## Anggota Kelompok
* **Ketua Kelompok:** Stefani Junirachel Siburian — 261402149 (Struktur Data, Helper Input, Integrasi `main`, Deskripsi & Alur Program, Pointer)
* **Anggota 1 (Modul Menu):** Annisa Hawa Laia Putri — 261402011 (`kelolaMenu`, `muatMenu`, `simpanMenu`)
* **Anggota 2 (Modul Reservasi Meja):** Sondang Loudevika Purba — 261402097 (`aturMeja`, `initMeja`, `muatRes`, `simpanRes`)
* **Anggota 3 (Modul Catat Pesanan):** Delon Kristian Sitanggang — 261402100 (`catatOrder`)
* **Anggota 4 (Modul Bayar Kasir & Nota):** Darwin Parulian Togatorop — 261402026 (`bayarKasir`)
* **Anggota 5 (Modul Rekap Meja & Laporan):** Elita Anastasya Turnip — 261402085 (`rekapDanLaporan`)
  
## Deskripsi & Skenario Program
Program berbasis terminal (CLI) dalam bahasa C ini dibuat untuk membantu operasional dasar restoran/warung makan skala kecil yang masih mencatat pesanan dan transaksi secara manual. Masalah nyata yang diselesaikan meliputi:
* **Meja bentrok atau melebihi kapasitas:** Setiap meja (1–10) memiliki batas kapasitas kursi (2, 4, atau 6 orang) dan status terisi/kosong yang tercatat.
* **Pesanan masuk ke meja kosong atau tertukar dengan *takeaway*:** Pesanan untuk meja `1–10` ditolak jika meja belum direservasi, sedangkan pesanan *takeaway* (`0`) diberi nomor antrean terpisah (`#1`, `#2`, dst.).
* **Salah hitung tagihan, menu ganda, dan catatan hilang:** Harga menu divalidasi (`> 0` dan anti duplikat *case-insensitive*), nota & kembalian dihitung otomatis, serta data menu, reservasi, dan transaksi disimpan ke file `.txt` di folder `data/`.

## Alur Program
1. Program dimulai di `main()` dengan memuat data menu dari `data/menu.txt`, menginisialisasi 10 meja, lalu memuat reservasi aktif dari `data/reservasi.txt`.
2. Perulangan `do-while` menampilkan menu utama (`1–5` dan `0` untuk keluar) serta memvalidasi input pilihan angka.
3. **Pilihan 1 (`kelolaMenu`):** Melihat daftar menu, menambah menu baru (cek nama kosong, nama kembar, dan harga `> 0`), atau menghapus menu & merapikan ID, lalu menyimpan ke `data/menu.txt`.
4. **Pilihan 2 (`aturMeja`):** Memesan meja kosong sesuai kapasitas dan nama tamu atau mengosongkan meja terisi, lalu menyimpan ke `data/reservasi.txt`.
5. **Pilihan 3 (`catatOrder`):** Memeriksa status meja (`1–10` wajib terisi reservasi) atau membuat nomor antrean *takeaway* (`0`), memilih menu & jumlah porsi, lalu menyimpan ke daftar pesanan aktif.
6. **Pilihan 4 (`bayarKasir`):** Menghitung total tagihan meja atau *takeaway*, mencetak nota, memvalidasi uang bayar & menghitung kembalian, menyimpan transaksi ke `data/transaksi.txt`, lalu menghapus item yang sudah lunas.
7. **Pilihan 5 (`rekapDanLaporan`):** Menampilkan denah meja 2x5, jumlah meja kosong/terisi, total kapasitas, riwayat transaksi, dan total pemasukan.
8. Memilih `0` mengakhiri perulangan dan menutup program.

## Struktur Data & Variabel Utama

### Konstanta & Lokasi File
* `MAX_MENU` (`50`), `JML_MEJA` (`10`), `MAX_ORDER` (`50`): Batas kapasitas array menu, meja, dan pesanan aktif.
* `FILE_MENU` (`"data/menu.txt"`), `FILE_RES` (`"data/reservasi.txt"`), `FILE_TRX` (`"data/transaksi.txt"`): Lokasi file penyimpanan persisten.

### Struct
* `Menu`: `id` (`int`), `nama` (`char[50]`), `harga` (`int`).
* `Meja`: `no` (`int`), `kap` (`int`), `terisi` (`int`), `tamu` (`char[50]`).
* `OrderItem`: `meja` (`int`), `takeaway` (`int`), `idMenu` (`int`), `harga` (`int`), `qty` (`int`), `nama` (`char[50]`).

## Daftar Fungsi & Prosedur
*(Seluruh kode berada pada satu file `main.c` tanpa file header `.h` terpisah)*
* `void bersihkanSisa(void)`: Membuang sisa karakter di *buffer* input hingga `\n` atau `EOF`.
* `void bacaTeks(char *buf, int uk)`: Membaca baris teks menggunakan `fgets` dan menghapus karakter `\r` dan `\n`.
* `void samakanHuruf(const char *src, char *dst, int uk)`: Menyalin teks sambil mengubah huruf kapital `A–Z` menjadi huruf kecil `a–z`.
* `void muatMenu(Menu m[], int *n)`: Membaca daftar menu dari `FILE_MENU` dan mengisi jumlah menu lewat pointer `*n`.
* `void simpanMenu(Menu m[], int n)`: Menulis seluruh array menu ke `FILE_MENU`.
* `void kelolaMenu(Menu m[], int *n)`: Menampilkan menu, menambah menu baru dengan validasi, atau menghapus & merapikan ID menu.
* `void initMeja(Meja mj[])`: Mengatur nomor, kapasitas (`2`, `4`, `6`), dan status awal 10 meja.
* `void simpanRes(Meja mj[])`: Menyimpan data meja yang sedang terisi ke `FILE_RES`.
* `void muatRes(Meja mj[])`: Memuat status reservasi tersimpan dari `FILE_RES` ke array meja.
* `void aturMeja(Meja mj[])`: Memproses pemesanan meja kosong atau pengosongan meja terisi.
* `void catatOrder(Menu m[], int nMenu, Meja mj[], OrderItem ord[], int *nOrd, int *nextTa)`: Menolak meja belum terisi reservasi, membuat nomor antrean *takeaway*, dan mencatat item pesanan.
* `void bayarKasir(OrderItem ord[], int *nOrd)`: Mencetak nota, memvalidasi pembayaran & kembalian, mencatat ke `FILE_TRX`, dan menghapus item lunas.
* `void rekapDanLaporan(Meja mj[])`: Menampilkan denah meja, statistik kapasitas/status, riwayat transaksi, dan total pemasukan.
* `int main(void)`: Menginisialisasi data utama, memuat data awal, dan menjalankan menu utama.

## Implementasi Teknis Tambahan
* **File Handling:** Menggunakan `fopen`, `fscanf`, `fprintf`, `fgets`, dan `fclose` pada `muatMenu`, `simpanMenu`, `muatRes`, `simpanRes`, `bayarKasir` (mode `"a"`), serta `rekapDanLaporan` (mode `"r"`).
* **Pointer:** Digunakan untuk memperbarui jumlah data dan nomor antrean dari dalam fungsi (`int *n`, `int *nOrd`, `int *nextTa`) serta manipulasi string/buffer (`char *buf`, `const char *src`, `char *dst`, `char *p`).
* **Nested Loop:** Digunakan pada `rekapDanLaporan` (`for (int r = 0; r < 2; r++)` di luar dan `for (int c = 0; c < 5; c++)` di dalam) untuk mencetak denah 10 meja dalam grid 2 baris × 5 kolom.

## Cara Menjalankan Program
1. Pastikan folder `data/` sudah ada di folder yang sama dengan `main.c`.
2. Kompilasi menggunakan `gcc`:
   ```bash
   gcc main.c -o resto
