//stefani
#include <stdio.h>
#include <string.h>

#define MAX_MENU 50
#define JML_MEJA 10
#define MAX_ORDER 50
#define FILE_MENU "data/menu.txt"
#define FILE_RES "data/reservasi.txt"
#define FILE_TRX "data/transaksi.txt"

typedef struct {
    int id;
    char nama[50];
    int harga;
} Menu;

typedef struct {
    int no;
    int kap;
    int terisi;
    char tamu[50];
} Meja;

typedef struct {
    int meja;
    int takeaway;
    int idMenu;
    int harga;
    int qty;
    char nama[50];
} OrderItem;

void bersihkanSisa(void) {
    int c;

    while ((c = getchar()) != '\n' && c != EOF) {}
}

void bacaTeks(char *buf, int uk) {
    if (fgets(buf, uk, stdin) != NULL) {
        buf[strcspn(buf, "\r\n")] = '\0';
    }
}

void samakanHuruf(const char *src, char *dst, int uk) {
    int i = 0;

    while (src[i] && i < uk - 1) {
        dst[i] = (src[i] >= 'A' && src[i] <= 'Z')
                 ? (char)(src[i] + 32) : src[i];
        i++;
    }

    dst[i] = '\0';
}

//annisa
void muatMenu(Menu m[], int *n) {
    FILE *fp = fopen(FILE_MENU, "r");
    *n = 0;

    if (!fp) return;

    while (*n < MAX_MENU &&
           fscanf(fp, "%d|%49[^|]|%d\n",
           &m[*n].id, m[*n].nama, &m[*n].harga) == 3) {
        (*n)++;
    }

    fclose(fp);
}

void simpanMenu(Menu m[], int n) {
    FILE *fp = fopen(FILE_MENU, "w");

    if (!fp) {
        printf("Gagal buka %s. Cek folder 'data'.\n", FILE_MENU);
        return;
    }

    for (int i = 0; i < n; i++) {
        fprintf(fp, "%d|%s|%d\n",
                m[i].id, m[i].nama, m[i].harga);
    }

    fclose(fp);
}

void kelolaMenu(Menu m[], int *n) {
    int pil;

    printf("\n--- 1. KELOLA MENU ---\n");

    for (int i = 0; i < *n; i++) {
        printf("%d. %s - Rp %d\n",
               m[i].id, m[i].nama, m[i].harga);
    }

    if (*n == 0) {
        printf("(Menu masih kosong)\n");
    }

    printf("1=Tambah | 2=Hapus | 0=Kembali: ");

    if (scanf("%d", &pil) != 1) {
        bersihkanSisa();
        return;
    }

    bersihkanSisa();

    if (pil == 1 && *n < MAX_MENU) {
        Menu baru;
        char kBaru[50], kAda[50];
        int kembar = 0;

        printf("Nama menu: ");
        bacaTeks(baru.nama, sizeof(baru.nama));

        if (strlen(baru.nama) == 0) {
            printf("Nama tidak boleh kosong!\n");
            return;
        }

        samakanHuruf(baru.nama, kBaru, sizeof(kBaru));

        for (int i = 0; i < *n; i++) {
            samakanHuruf(m[i].nama, kAda, sizeof(kAda));

            if (strcmp(kBaru, kAda) == 0) {
                kembar = 1;
                break;
            }
        }

        if (kembar) {
            printf("Menu '%s' sudah ada!\n", baru.nama);
            return;
        }

        printf("Harga (Rp): ");

        if (scanf("%d", &baru.harga) != 1 || baru.harga <= 0) {
            printf("Harga harus > 0!\n");
            bersihkanSisa();
            return;
        }

        bersihkanSisa();

        baru.id = *n + 1;
        m[(*n)++] = baru;

        simpanMenu(m, *n);

        printf("Menu tersimpan.\n");

    } else if (pil == 2 && *n > 0) {
        int idx;

        printf("Nomor menu dihapus (1-%d): ", *n);

        if (scanf("%d", &idx) != 1 || idx < 1 || idx > *n) {
            printf("Pilihan tidak valid!\n");
            bersihkanSisa();
            return;
        }

        bersihkanSisa();

        for (int i = idx - 1; i < *n - 1; i++) {
            m[i] = m[i + 1];
        }

        (*n)--;

        for (int i = 0; i < *n; i++) {
            m[i].id = i + 1;
        }

        simpanMenu(m, *n);

        printf("Menu dihapus & ID dirapikan.\n");
    }
}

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

    for (int i = 0; i < JML_MEJA; i++) {
        if (mj[i].terisi) {
            fprintf(fp, "%d|%s\n", mj[i].no, mj[i].tamu);
        }
    }

    fclose(fp);
}

void muatRes(Meja mj[]) {
    FILE *fp = fopen(FILE_RES, "r");
    int no;
    char tamu[50];

    if (!fp) return;

    while (fscanf(fp, "%d|%49[^\n]\n", &no, tamu) == 2) {
        if (no >= 1 && no <= JML_MEJA) {
            mj[no - 1].terisi = 1;
            strcpy(mj[no - 1].tamu, tamu);
        }
    }

    fclose(fp);
}

//vika
void aturMeja(Meja mj[]) {
    int pil, no, org;

    printf("\n--- 2. RESERVASI & KOSONGKAN MEJA ---\n");

    for (int i = 0; i < JML_MEJA; i++) {
        printf("Meja %2d (Maks %d): %s (%s)\n",
               mj[i].no, mj[i].kap,
               mj[i].terisi ? "Terisi" : "Kosong",
               mj[i].tamu);
    }

    printf("1=Pesan Meja | 2=Kosongkan Meja | 0=Kembali: ");

    if (scanf("%d", &pil) != 1) {
        bersihkanSisa();
        return;
    }

    bersihkanSisa();

    if (pil == 1) {
        printf("Pilih meja (1-%d): ", JML_MEJA);

        if (scanf("%d", &no) != 1 ||
            no < 1 || no > JML_MEJA) {
            printf("Meja tidak valid!\n");
            bersihkanSisa();
            return;
        }

        if (mj[no - 1].terisi) {
            printf("Meja %d sedang terisi!\n", no);
            return;
        }

        printf("Jumlah tamu (maks %d): ", mj[no - 1].kap);

        if (scanf("%d", &org) != 1 ||
            org <= 0 || org > mj[no - 1].kap) {
            printf("Jumlah tamu tidak valid!\n");
            bersihkanSisa();
            return;
        }

        bersihkanSisa();

        printf("Nama tamu: ");
        bacaTeks(mj[no - 1].tamu, sizeof(mj[no - 1].tamu));

        mj[no - 1].terisi = 1;

        simpanRes(mj);

        printf("Meja %d dipesan atas nama %s.\n",
               no, mj[no - 1].tamu);

    } else if (pil == 2) {
        printf("Pilih meja dikosongkan (1-%d): ", JML_MEJA);

        if (scanf("%d", &no) != 1 ||
            no < 1 || no > JML_MEJA) {
            printf("Meja tidak valid!\n");
            bersihkanSisa();
            return;
        }

        bersihkanSisa();

        if (!mj[no - 1].terisi) {
            printf("Meja %d sudah kosong!\n", no);
            return;
        }

        mj[no - 1].terisi = 0;
        strcpy(mj[no - 1].tamu, "-");

        simpanRes(mj);

        printf("Meja %d dikosongkan.\n", no);
    }
}

//delon
void catatOrder(Menu m[], int nMenu, Meja mj[],
                OrderItem ord[], int *nOrd, int *nextTa) {
    int target, idM, qty, kodeTa = 0;

    if (nMenu == 0 || *nOrd >= MAX_ORDER) {
        printf("Menu kosong / order penuh.\n");
        return;
    }

    printf("\n--- 3. CATAT PESANAN (0=Takeaway Baru, 1-%d=Meja Terisi): ",
           JML_MEJA);

    if (scanf("%d", &target) != 1 ||
        target < 0 || target > JML_MEJA) {
        printf("Input tidak valid!\n");
        bersihkanSisa();
        return;
    }

    if (target > 0 && !mj[target - 1].terisi) {
        printf("DITOLAK: Meja %d belum direservasi!\n", target);
        return;
    }

    if (target == 0) {
        kodeTa = (*nextTa)++;
    }

    for (int i = 0; i < nMenu; i++) {
        printf("%d. %s - Rp %d\n",
               m[i].id, m[i].nama, m[i].harga);
    }

    printf("Pilih ID menu & jumlah porsi: ");

    if (scanf("%d %d", &idM, &qty) != 2 ||
        idM < 1 || idM > nMenu || qty <= 0) {
        printf("ID menu atau porsi tidak valid!\n");
        bersihkanSisa();
        return;
    }

    bersihkanSisa();

    ord[*nOrd] = (OrderItem){
        target,
        (target == 0) ? kodeTa : 0,
        m[idM - 1].id,
        m[idM - 1].harga,
        qty,
        ""
    };

    strcpy(ord[*nOrd].nama, m[idM - 1].nama);

    (*nOrd)++;

    printf("Order masuk (%s #%d): %s x%d\n",
           target == 0 ? "Takeaway" : "Meja",
           target == 0 ? kodeTa : target,
           m[idM - 1].nama, qty);
}

//darwin
void bayarKasir(OrderItem ord[], int *nOrd) {
    int target, kode = 0, bayar, total = 0;

    if (*nOrd == 0) {
        printf("\nTidak ada pesanan aktif.\n");
        return;
    }

    printf("\n--- 4. BAYAR KASIR (0=Takeaway, 1-%d=Meja): ",
           JML_MEJA);

    if (scanf("%d", &target) != 1 ||
        target < 0 || target > JML_MEJA) {
        printf("Input tidak valid!\n");
        bersihkanSisa();
        return;
    }

    if (target == 0) {
        printf("Nomor antrean Takeaway: ");

        if (scanf("%d", &kode) != 1) {
            bersihkanSisa();
            return;
        }
    }

    printf("\n=== NOTA ===\n");

    for (int i = 0; i < *nOrd; i++) {
        if ((target > 0 && ord[i].meja == target) ||
            (target == 0 && ord[i].meja == 0 &&
             ord[i].takeaway == kode)) {

            int sub = ord[i].harga * ord[i].qty;
            total += sub;

            printf("%s x%d = Rp %d\n",
                   ord[i].nama, ord[i].qty, sub);
        }
    }

    if (total == 0) {
        printf("Tagihan tidak ditemukan.\n");
        return;
    }

    printf("Total: Rp %d | Bayar: Rp ", total);

    if (scanf("%d", &bayar) != 1 || bayar < total) {
        printf("Uang kurang/tidak valid!\n");
        bersihkanSisa();
        return;
    }

    bersihkanSisa();

    printf("Kembalian: Rp %d (LUNAS)\n", bayar - total);

    FILE *fp = fopen(FILE_TRX, "a");

    if (fp) {
        fprintf(fp, "%s:%d | Total:%d | Bayar:%d\n",
                target == 0 ? "TA" : "Meja",
                target == 0 ? kode : target,
                total, bayar);

        fclose(fp);
    }

    int sisa = 0;

    for (int i = 0; i < *nOrd; i++) {
        int lunas =
            (target > 0 && ord[i].meja == target) ||
            (target == 0 && ord[i].meja == 0 &&
             ord[i].takeaway == kode);

        if (!lunas) {
            ord[sisa++] = ord[i];
        }
    }

    *nOrd = sisa;
}

//elita
void rekapDanLaporan(Meja mj[]) {
    int kosong = 0, terisi = 0;
    int kapTotal = 0, pemasukan = 0, nom = 0;
    char baris[200];

    printf("\n--- 5. REKAP MEJA & LAPORAN ---\n");

    for (int r = 0; r < 2; r++) {
        for (int c = 0; c < 5; c++) {
            int idx = r * 5 + c;

            kapTotal += mj[idx].kap;

            if (mj[idx].terisi) {
                terisi++;

                printf("[M%02d(%dk):Terisi] ",
                       mj[idx].no, mj[idx].kap);
            } else {
                kosong++;

                printf("[M%02d(%dk):Kosong] ",
                       mj[idx].no, mj[idx].kap);
            }
        }

        printf("\n");
    }

    printf("Kosong: %d | Terisi: %d | Total Kapasitas: %d\n",
           kosong, terisi, kapTotal);

    FILE *fp = fopen(FILE_TRX, "r");

    if (!fp) {
        printf("Belum ada transaksi.\n");
        return;
    }

    while (fgets(baris, sizeof(baris), fp)) {
        printf("- %s", baris);

        char *p = strstr(baris, "Total:");

        if (p && sscanf(p, "Total:%d", &nom) == 1) {
            pemasukan += nom;
        }
    }

    fclose(fp);

    printf("Total Pemasukan: Rp %d\n", pemasukan);
}

//stefani
int main(void) {
    Menu menu[MAX_MENU];
    int jmlMenu = 0;

    Meja meja[JML_MEJA];

    OrderItem ord[MAX_ORDER];
    int jmlOrd = 0, nextTa = 1;

    int pil;

    muatMenu(menu, &jmlMenu);

    initMeja(meja);
    muatRes(meja);

    do {
        printf("\n=== KASIR & RESERVASI RESTO ===\n");
        printf("1. Kelola Menu\n");
        printf("2. Reservasi & Kosongkan Meja\n");
        printf("3. Catat Pesanan\n");
        printf("4. Bayar Kasir & Nota\n");
        printf("5. Rekap Meja & Laporan\n");
        printf("0. Keluar\n");
        printf("Pilih: ");

        if (scanf("%d", &pil) != 1) {
            printf("Masukkan angka!\n");
            bersihkanSisa();
            pil = -1;
            continue;
        }

        switch (pil) {
            case 1:
                kelolaMenu(menu, &jmlMenu);
                break;

            case 2:
                aturMeja(meja);
                break;

            case 3:
                catatOrder(menu, jmlMenu, meja, ord,
                           &jmlOrd, &nextTa);
                break;

            case 4:
                bayarKasir(ord, &jmlOrd);
                break;

            case 5:
                rekapDanLaporan(meja);
                break;

            case 0:
                printf("Selesai.\n");
                break;

            default:
                printf("Pilihan tidak ada.\n");
        }

    } while (pil != 0);

    return 0;
}
