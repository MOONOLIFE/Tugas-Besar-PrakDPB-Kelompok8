#include <stdio.h>
#include <string.h>

/* [Konstanta & Path File]
   Membatasi ukuran array agar tidak melebihi kapasitas memori yang disiapkan,
   serta menetapkan nama file penyimpanan data sejajar dengan main.c. */
#define MAX_MENU 50
#define JML_MEJA 10
#define MAX_ORDER 50
#define FILE_MENU "menu.txt"
#define FILE_RES "reservasi.txt"
#define FILE_TRX "transaksi.txt"

/* [Struktur Data / Struct]
   - Menu     : menyimpan ID urut, nama menu, dan harga per porsi.
   - Meja     : menyimpan nomor meja, kapasitas kursi, status terisi (0/1), dan nama tamu.
   - OrderItem: menyimpan item pesanan aktif (meja = 1..10, atau meja = 0 dengan nomor antrean takeaway). */
typedef struct { int id; char nama[50]; int harga; } Menu;
typedef struct { int no, kap, terisi; char tamu[50]; } Meja;
typedef struct { int meja, takeaway, idMenu, harga, qty; char nama[50]; } OrderItem;

/* [Helper 1: bersihkanSisa]
   Membaca dan membuang sisa karakter di buffer input (termasuk '\n') setelah scanf()
   agar input teks berikutnya tidak terlewat atau langsung terisi enter. */
void bersihkanSisa(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}

/* [Helper 2: bacaTeks]
   Membaca satu baris input yang boleh mengandung spasi lewat fgets(), lalu menghapus
   karakter '\r' dan '\n' di akhir string menggunakan strcspn(). */
void bacaTeks(char *buf, int uk) {
    if (fgets(buf, uk, stdin) != NULL) buf[strcspn(buf, "\r\n")] = '\0';
}

/* [Helper 3: samakanHuruf]
   Menyalin teks sambil mengubah huruf kapital (A-Z) menjadi huruf kecil (a-z)
   agar pengecekan nama menu duplikat tidak sensitif huruf besar/kecil. */
void samakanHuruf(const char *src, char *dst, int uk) {
    int i = 0;
    while (src[i] && i < uk - 1) {
        dst[i] = (src[i] >= 'A' && src[i] <= 'Z') ? (char)(src[i] + 32) : src[i];
        i++;
    }
    dst[i] = '\0';
}

/* [File I/O Menu: muatMenu & simpanMenu]
   - muatMenu  : membaca data menu dari menu.txt saat program mulai dan mengisi *n.
   - simpanMenu: menulis ulang seluruh daftar menu ke menu.txt agar perubahan permanen. */
void muatMenu(Menu m[], int *n) {
    FILE *fp = fopen(FILE_MENU, "r");
    *n = 0;
    if (!fp) return;
    while (*n < MAX_MENU && fscanf(fp, "%d|%49[^|]|%d\n", &m[*n].id, m[*n].nama, &m[*n].harga) == 3) (*n)++;
    fclose(fp);
}

void simpanMenu(Menu m[], int n) {
    FILE *fp = fopen(FILE_MENU, "w");
    if (!fp) { printf("Gagal buka %s.\n", FILE_MENU); return; }
    for (int i = 0; i < n; i++) fprintf(fp, "%d|%s|%d\n", m[i].id, m[i].nama, m[i].harga);
    fclose(fp);
}

/* [Fitur 1 - Anggota 1: kelolaMenu]
   Menampilkan daftar menu aktif, lalu menyediakan pilihan tambah menu baru
   (cek nama kosong, tolak nama kembar, dan validasi harga > 0) atau hapus menu
   (geser array ke kiri dan rapikan ulang ID 1..*n), lalu simpan ke file. */
void kelolaMenu(Menu m[], int *n) {
    int pil;
    printf("\n--- 1. KELOLA MENU ---\n");
    for (int i = 0; i < *n; i++) printf("%d. %s - Rp %d\n", m[i].id, m[i].nama, m[i].harga);
    if (*n == 0) printf("(Menu masih kosong)\n");
    printf("1=Tambah | 2=Hapus | 0=Kembali: ");
    if (scanf("%d", &pil) != 1) { bersihkanSisa(); return; }
    bersihkanSisa();

    if (pil == 1 && *n < MAX_MENU) {
        Menu baru; char kBaru[50], kAda[50]; int kembar = 0;
        printf("Nama menu: "); bacaTeks(baru.nama, sizeof(baru.nama));
        if (strlen(baru.nama) == 0) { printf("Nama tidak boleh kosong!\n"); return; }
        samakanHuruf(baru.nama, kBaru, sizeof(kBaru));
        for (int i = 0; i < *n; i++) {
            samakanHuruf(m[i].nama, kAda, sizeof(kAda));
            if (strcmp(kBaru, kAda) == 0) { kembar = 1; break; }
        }
        if (kembar) { printf("Menu '%s' sudah ada!\n", baru.nama); return; }
        printf("Harga (Rp): ");
        if (scanf("%d", &baru.harga) != 1 || baru.harga <= 0) { printf("Harga harus > 0!\n"); bersihkanSisa(); return; }
        bersihkanSisa();
        baru.id = *n + 1;
        m[(*n)++] = baru;
        simpanMenu(m, *n);
        printf("Menu tersimpan.\n");
    } else if (pil == 2 && *n > 0) {
        int idx;
        printf("Nomor menu dihapus (1-%d): ", *n);
        if (scanf("%d", &idx) != 1 || idx < 1 || idx > *n) { printf("Pilihan tidak valid!\n"); bersihkanSisa(); return; }
        bersihkanSisa();
        for (int i = idx - 1; i < *n - 1; i++) m[i] = m[i + 1];
        (*n)--;
        for (int i = 0; i < *n; i++) m[i].id = i + 1;
        simpanMenu(m, *n);
        printf("Menu dihapus & ID dirapikan.\n");
    }
}

/* [File I/O & Setup Meja: initMeja, simpanRes, muatRes]
   - initMeja : mengatur 10 meja (4 meja kapasitas 2, 4 meja kapasitas 4, 2 meja kapasitas 6)
                dengan status awal kosong ("-").
   - simpanRes: menyimpan meja yang sedang terisi beserta nama tamu ke reservasi.txt.
   - muatRes  : memulihkan status reservasi tersimpan saat program dijalankan. */
void initMeja(Meja mj[]) {
    for (int i = 0; i < JML_MEJA; i++) {
        mj[i].no = i + 1;
        mj[i].kap = (i < 4) ? 2 : (i < 8) ? 4 : 6;
        mj[i].terisi = 0;
        strcpy(mj[i].tamu, "-");
    }
}

void simpanRes(Meja mj[]) {
    FILE *fp = fopen(FILE_RES, "w");
    if (!fp) return;
    for (int i = 0; i < JML_MEJA; i++) if (mj[i].terisi) fprintf(fp, "%d|%s\n", mj[i].no, mj[i].tamu);
    fclose(fp);
}

void muatRes(Meja mj[]) {
    FILE *fp = fopen(FILE_RES, "r");
    int no; char tamu[50];
    if (!fp) return;
    while (fscanf(fp, "%d|%49[^\n]\n", &no, tamu) == 2) {
        if (no >= 1 && no <= JML_MEJA) { mj[no - 1].terisi = 1; strcpy(mj[no - 1].tamu, tamu); }
    }
    fclose(fp);
}

/* [Fitur 2 - Anggota 2: aturMeja]
   Menampilkan status seluruh meja lalu memproses pemesanan meja kosong (cek status
   terisi, jumlah tamu 1..kapasitas, dan nama tamu) atau mengosongkan meja terisi. */
void aturMeja(Meja mj[]) {
    int pil, no, org;
    printf("\n--- 2. RESERVASI & KOSONGKAN MEJA ---\n");
    for (int i = 0; i < JML_MEJA; i++)
        printf("Meja %2d (Maks %d): %s (%s)\n", mj[i].no, mj[i].kap, mj[i].terisi ? "Terisi" : "Kosong", mj[i].tamu);
    printf("1=Pesan Meja | 2=Kosongkan Meja | 0=Kembali: ");
    if (scanf("%d", &pil) != 1) { bersihkanSisa(); return; }
    bersihkanSisa();

    if (pil == 1) {
        printf("Pilih meja (1-%d): ", JML_MEJA);
        if (scanf("%d", &no) != 1 || no < 1 || no > JML_MEJA) { printf("Meja tidak valid!\n"); bersihkanSisa(); return; }
        if (mj[no - 1].terisi) { printf("Meja %d sedang terisi!\n", no); return; }
        printf("Jumlah tamu (maks %d): ", mj[no - 1].kap);
        if (scanf("%d", &org) != 1 || org <= 0 || org > mj[no - 1].kap) { printf("Jumlah tamu tidak valid!\n"); bersihkanSisa(); return; }
        bersihkanSisa();
        printf("Nama tamu: "); bacaTeks(mj[no - 1].tamu, sizeof(mj[no - 1].tamu));
        mj[no - 1].terisi = 1;
        simpanRes(mj);
        printf("Meja %d dipesan atas nama %s.\n", no, mj[no - 1].tamu);
    } else if (pil == 2) {
        printf("Pilih meja dikosongkan (1-%d): ", JML_MEJA);
        if (scanf("%d", &no) != 1 || no < 1 || no > JML_MEJA) { printf("Meja tidak valid!\n"); bersihkanSisa(); return; }
        bersihkanSisa();
        if (!mj[no - 1].terisi) { printf("Meja %d sudah kosong!\n", no); return; }
        mj[no - 1].terisi = 0; strcpy(mj[no - 1].tamu, "-");
        simpanRes(mj);
        printf("Meja %d dikosongkan.\n", no);
    }
}

/* [Fitur 3 - Anggota 3: catatOrder]
   Mencatat item pesanan ke array aktif. Menolak langsung jika nomor meja 1..10 belum
   terisi reservasi, dan membuat nomor antrean unik (*nextTa) jika memilih Takeaway (0). */
void catatOrder(Menu m[], int nMenu, Meja mj[], OrderItem ord[], int *nOrd, int *nextTa) {
    int target, idM, qty, kodeTa = 0;
    if (nMenu == 0 || *nOrd >= MAX_ORDER) { printf("Menu kosong / order penuh.\n"); return; }
    printf("\n--- 3. CATAT PESANAN (0=Takeaway Baru, 1-%d=Meja Terisi): ", JML_MEJA);
    if (scanf("%d", &target) != 1 || target < 0 || target > JML_MEJA) { printf("Input tidak valid!\n"); bersihkanSisa(); return; }
    if (target > 0 && !mj[target - 1].terisi) { printf("DITOLAK: Meja %d belum direservasi!\n", target); return; }
    if (target == 0) kodeTa = (*nextTa)++;

    for (int i = 0; i < nMenu; i++) printf("%d. %s - Rp %d\n", m[i].id, m[i].nama, m[i].harga);
    printf("Pilih ID menu & jumlah porsi: ");
    if (scanf("%d %d", &idM, &qty) != 2 || idM < 1 || idM > nMenu || qty <= 0) {
        printf("ID menu atau porsi tidak valid!\n"); bersihkanSisa(); return;
    }
    bersihkanSisa();
    ord[*nOrd] = (OrderItem){ target, (target == 0) ? kodeTa : 0, m[idM - 1].id, m[idM - 1].harga, qty, "" };
    strcpy(ord[*nOrd].nama, m[idM - 1].nama);
    (*nOrd)++;
    printf("Order masuk (%s #%d): %s x%d\n", target == 0 ? "Takeaway" : "Meja", target == 0 ? kodeTa : target, m[idM - 1].nama, qty);
}

/* [Fitur 4 - Anggota 4: bayarKasir]
   Menghitung total tagihan berdasarkan nomor meja atau nomor antrean Takeaway, mencetak
   nota, memastikan uang bayar >= total & menghitung kembalian, menyimpan transaksi ke
   transaksi.txt, lalu menghapus item yang sudah lunas dari antrean aktif. */
void bayarKasir(OrderItem ord[], int *nOrd) {
    int target, kode = 0, bayar, total = 0;
    if (*nOrd == 0) { printf("\nTidak ada pesanan aktif.\n"); return; }
    printf("\n--- 4. BAYAR KASIR (0=Takeaway, 1-%d=Meja): ", JML_MEJA);
    if (scanf("%d", &target) != 1 || target < 0 || target > JML_MEJA) { printf("Input tidak valid!\n"); bersihkanSisa(); return; }
    if (target == 0) { printf("Nomor antrean Takeaway: "); if (scanf("%d", &kode) != 1) { bersihkanSisa(); return; } }

    printf("\n=== NOTA ===\n");
    for (int i = 0; i < *nOrd; i++) {
        if ((target > 0 && ord[i].meja == target) || (target == 0 && ord[i].meja == 0 && ord[i].takeaway == kode)) {
            int sub = ord[i].harga * ord[i].qty;
            total += sub;
            printf("%s x%d = Rp %d\n", ord[i].nama, ord[i].qty, sub);
        }
    }
    if (total == 0) { printf("Tagihan tidak ditemukan.\n"); return; }
    printf("Total: Rp %d | Bayar: Rp ", total);
    if (scanf("%d", &bayar) != 1 || bayar < total) { printf("Uang kurang/tidak valid!\n"); bersihkanSisa(); return; }
    bersihkanSisa();
    printf("Kembalian: Rp %d (LUNAS)\n", bayar - total);

    FILE *fp = fopen(FILE_TRX, "a");
    if (fp) { fprintf(fp, "%s:%d | Total:%d | Bayar:%d\n", target == 0 ? "TA" : "Meja", target == 0 ? kode : target, total, bayar); fclose(fp); }

    int sisa = 0;
    for (int i = 0; i < *nOrd; i++) {
        int lunas = (target > 0 && ord[i].meja == target) || (target == 0 && ord[i].meja == 0 && ord[i].takeaway == kode);
        if (!lunas) ord[sisa++] = ord[i];
    }
    *nOrd = sisa;
}

/* [Fitur 5 - Anggota 5: rekapDanLaporan]
   Membentuk denah meja 2 baris x 5 kolom menggunakan nested loop beserta total
   kapasitas dan jumlah meja kosong/terisi, lalu membaca transaksi.txt untuk
   menampilkan riwayat transaksi dan menjumlahkan total pemasukan. */
void rekapDanLaporan(Meja mj[]) {
    int kosong = 0, terisi = 0, kapTotal = 0, pemasukan = 0, nom = 0;
    char baris[200];
    printf("\n--- 5. REKAP MEJA & LAPORAN ---\n");
    for (int r = 0; r < 2; r++) {
        for (int c = 0; c < 5; c++) {
            int idx = r * 5 + c;
            kapTotal += mj[idx].kap;
            if (mj[idx].terisi) { terisi++; printf("[M%02d(%dk):Terisi] ", mj[idx].no, mj[idx].kap); }
            else { kosong++; printf("[M%02d(%dk):Kosong] ", mj[idx].no, mj[idx].kap); }
        }
        printf("\n");
    }
    printf("Kosong: %d | Terisi: %d | Total Kapasitas: %d\n", kosong, terisi, kapTotal);

    FILE *fp = fopen(FILE_TRX, "r");
    if (!fp) { printf("Belum ada transaksi.\n"); return; }
    while (fgets(baris, sizeof(baris), fp)) {
        printf("- %s", baris);
        char *p = strstr(baris, "Total:");
        if (p && sscanf(p, "Total:%d", &nom) == 1) pemasukan += nom;
    }
    fclose(fp);
    printf("Total Pemasukan: Rp %d\n", pemasukan);
}

/* [Program Utama - Ketua: main]
   Menyiapkan state/array utama, memuat menu dan reservasi dari file, menjalankan
   loop menu 5 fitur utama, memvalidasi input pilihan, dan mengarahkan ke tiap fungsi. */
int main(void) {
    Menu menu[MAX_MENU]; int jmlMenu = 0;
    Meja meja[JML_MEJA];
    OrderItem ord[MAX_ORDER]; int jmlOrd = 0, nextTa = 1;
    int pil;

    muatMenu(menu, &jmlMenu);
    initMeja(meja);
    muatRes(meja);

    do {
        printf("\n=== KASIR & RESERVASI RESTO ===\n1. Kelola Menu\n2. Reservasi & Kosongkan Meja\n3. Catat Pesanan\n4. Bayar Kasir & Nota\n5. Rekap Meja & Laporan\n0. Keluar\nPilih: ");
        if (scanf("%d", &pil) != 1) { printf("Masukkan angka!\n"); bersihkanSisa(); pil = -1; continue; }
        switch (pil) {
            case 1: kelolaMenu(menu, &jmlMenu); break;
            case 2: aturMeja(meja); break;
            case 3: catatOrder(menu, jmlMenu, meja, ord, &jmlOrd, &nextTa); break;
            case 4: bayarKasir(ord, &jmlOrd); break;
            case 5: rekapDanLaporan(meja); break;
            case 0: printf("Selesai.\n"); break;
            default: printf("Pilihan tidak ada.\n");
        }
    } while (pil != 0);
    return 0;
}
