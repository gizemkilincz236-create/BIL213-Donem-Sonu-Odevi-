#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DURAK 20
#define AD_UZUNLUK 40

/* GRAF - Kampus duraklari ve yollar (Komsuluk Matrisi) */
char duraklar[MAX_DURAK][AD_UZUNLUK];
int komsuluk[MAX_DURAK][MAX_DURAK];
int durakSayisi = 0;
int mevcutDurak = 0;

int gecerliDurak(int no) {
    return (no >= 0 && no < durakSayisi);
}

void kampusuBaslat() {
    int i, j;
    for (i = 0; i < MAX_DURAK; i++) {
        duraklar[i][0] = '\0';
        for (j = 0; j < MAX_DURAK; j++) {
            komsuluk[i][j] = 0;
        }
    }

    strcpy(duraklar[0], "Ana Kapi");
    strcpy(duraklar[1], "Rektorluk");
    strcpy(duraklar[2], "Muhendislik Fak.");
    strcpy(duraklar[3], "Merkezi Kutuphane");
    strcpy(duraklar[4], "Yemekhane");
    strcpy(duraklar[5], "Spor Salonu");
    strcpy(duraklar[6], "Yurtlar");
    durakSayisi = 7;

    komsuluk[0][1] = komsuluk[1][0] = 200;
    komsuluk[0][2] = komsuluk[2][0] = 350;
    komsuluk[1][3] = komsuluk[3][1] = 150;
    komsuluk[2][3] = komsuluk[3][2] = 180;
    komsuluk[2][4] = komsuluk[4][2] = 250;
    komsuluk[3][4] = komsuluk[4][3] = 120;
    komsuluk[4][5] = komsuluk[5][4] = 300;
    komsuluk[5][6] = komsuluk[6][5] = 220;
    mevcutDurak = 0;
}

void duraklariListele() {
    int i;
    printf("\n--- Kampus Duraklari ---\n");
    for (i = 0; i < durakSayisi; i++) {
        printf("[%d] %s", i, duraklar[i]);
        if (i == mevcutDurak) {
            printf("  <-- (Mevcut Konum)");
        }
        printf("\n");
    }
}

void matrisYazdir() {
    int i, j;
    printf("\n--- Yol Haritasi (Komsuluk Matrisi - Metre) ---\n     ");
    for (j = 0; j < durakSayisi; j++) printf("%4d", j);
    printf("\n     ");
    for (j = 0; j < durakSayisi; j++) printf("----");
    printf("\n");
    for (i = 0; i < durakSayisi; i++) {
        printf("%2d | ", i);
        for (j = 0; j < durakSayisi; j++) printf("%4d", komsuluk[i][j]);
        printf("   %s\n", duraklar[i]);
    }
}

void yolEkle() {
    int bas, bit, mesafe, ch;
    duraklariListele();
    printf("Baslangic durak no: ");
    if (scanf("%d", &bas) != 1) {
        while ((ch = getchar()) != '\n' && ch != EOF);
        printf("Gecersiz durak numarasi!\n");
        return;
    }
    printf("Bitis durak no: ");
    if (scanf("%d", &bit) != 1) {
        while ((ch = getchar()) != '\n' && ch != EOF);
        printf("Gecersiz durak numarasi!\n");
        return;
    }
    if (!gecerliDurak(bas) || !gecerliDurak(bit)) {
        printf("Gecersiz durak numarasi!\n");
        return;
    }
    if (bas == bit) {
        printf("Ayni duraga yol eklenemez!\n");
        return;
    }
    printf("Mesafe (metre, > 0): ");
    if (scanf("%d", &mesafe) != 1 || mesafe <= 0) {
        while ((ch = getchar()) != '\n' && ch != EOF);
        printf("Mesafe pozitif bir tam sayi olmalidir!\n");
        return;
    }
    if (komsuluk[bas][bit] > 0) {
        printf("Yol guncellendi: %s <-> %s (%d m -> %d m)\n",
               duraklar[bas], duraklar[bit], komsuluk[bas][bit], mesafe);
    } else {
        printf("Yeni yol eklendi: %s <-> %s (%d m)\n",
               duraklar[bas], duraklar[bit], mesafe);
    }
    komsuluk[bas][bit] = mesafe;
    komsuluk[bit][bas] = mesafe;
}

void durakEkle() {
    char ad[AD_UZUNLUK];
    int i;
    if (durakSayisi >= MAX_DURAK) {
        printf("Durak kapasitesi dolu! (Maksimum %d)\n", MAX_DURAK);
        return;
    }
    printf("Yeni durak adi: ");
    if (scanf(" %39[^\n]", ad) != 1) {
        printf("Durak adi bos birakilamaz!\n");
        return;
    }
    strcpy(duraklar[durakSayisi], ad);
    for (i = 0; i <= durakSayisi; i++) {
        komsuluk[durakSayisi][i] = 0;
        komsuluk[i][durakSayisi] = 0;
    }
    printf("Durak eklendi: [%d] %s\n", durakSayisi, duraklar[durakSayisi]);
    durakSayisi++;
}

/* KUYRUK - BFS aramasi ve rota bulma (Bagli Liste) */
struct KuyrukDugum {
    int durakNo;
    struct KuyrukDugum* sonraki;
};

struct KuyrukDugum* kuyrukOn = NULL;
struct KuyrukDugum* kuyrukArka = NULL;

int kuyrukBosMu() {
    return (kuyrukOn == NULL);
}

void kuyrugaEkle(int no) {
    struct KuyrukDugum* yeni = (struct KuyrukDugum*)malloc(sizeof(struct KuyrukDugum));
    if (yeni == NULL) {
        printf("Bellek hatasi!\n");
        return;
    }
    yeni->durakNo = no;
    yeni->sonraki = NULL;
    if (kuyrukArka == NULL) {
        kuyrukOn = yeni;
        kuyrukArka = yeni;
    } else {
        kuyrukArka->sonraki = yeni;
        kuyrukArka = yeni;
    }
}

int kuyruktanCikar() {
    if (kuyrukOn == NULL) {
        printf("Kuyruk bos!\n");
        return -1;
    }
    struct KuyrukDugum* silinecek = kuyrukOn;
    int no = silinecek->durakNo;
    kuyrukOn = kuyrukOn->sonraki;
    if (kuyrukOn == NULL) {
        kuyrukArka = NULL;
    }
    free(silinecek);
    return no;
}

void kuyrukTemizle() {
    while (!kuyrukBosMu()) {
        kuyruktanCikar();
    }
}

void bfsUlasilabilir(int bas) {
    int ziyaret[MAX_DURAK] = {0};
    int adim[MAX_DURAK];
    int i, suAn, komsu, sayac = 0;

    if (!gecerliDurak(bas)) {
        printf("Gecersiz durak numarasi!\n");
        return;
    }
    for (i = 0; i < durakSayisi; i++) adim[i] = -1;

    kuyrukTemizle();
    kuyrugaEkle(bas);
    ziyaret[bas] = 1;
    adim[bas] = 0;

    printf("\n--- BFS ile Ulasilabilir Duraklar ([%d] %s) ---\n", bas, duraklar[bas]);
    while (!kuyrukBosMu()) {
        suAn = kuyruktanCikar();
        printf("  %d. adim: [%d] %s\n", adim[suAn], suAn, duraklar[suAn]);
        sayac++;
        for (komsu = 0; komsu < durakSayisi; komsu++) {
            if (komsuluk[suAn][komsu] > 0 && !ziyaret[komsu]) {
                ziyaret[komsu] = 1;
                adim[komsu] = adim[suAn] + 1;
                kuyrugaEkle(komsu);
            }
        }
    }
    printf("Toplam %d / %d duraga ulasilabiliyor.\n", sayac, durakSayisi);
    if (sayac < durakSayisi) {
        printf("Ulasilamayan duraklar: ");
        for (i = 0; i < durakSayisi; i++) {
            if (!ziyaret[i]) printf("[%d] %s  ", i, duraklar[i]);
        }
        printf("\n");
    }
}

void bfsRotaBul(int bas, int hedef) {
    int ziyaret[MAX_DURAK] = {0};
    int onceki[MAX_DURAK];
    int rota[MAX_DURAK];
    int i, suAn, komsu, uzunluk = 0, toplamMesafe = 0;

    if (!gecerliDurak(bas) || !gecerliDurak(hedef)) {
        printf("Gecersiz durak numarasi!\n");
        return;
    }
    if (bas == hedef) {
        printf("Baslangic ve hedef ayni: [%d] %s\n", bas, duraklar[bas]);
        return;
    }
    for (i = 0; i < durakSayisi; i++) onceki[i] = -1;

    kuyrukTemizle();
    kuyrugaEkle(bas);
    ziyaret[bas] = 1;

    while (!kuyrukBosMu()) {
        suAn = kuyruktanCikar();
        if (suAn == hedef) break;
        for (komsu = 0; komsu < durakSayisi; komsu++) {
            if (komsuluk[suAn][komsu] > 0 && !ziyaret[komsu]) {
                ziyaret[komsu] = 1;
                onceki[komsu] = suAn;
                kuyrugaEkle(komsu);
            }
        }
    }
    kuyrukTemizle();

    if (!ziyaret[hedef]) {
        printf("[%d] %s ile [%d] %s arasinda yol yok!\n", bas, duraklar[bas], hedef, duraklar[hedef]);
        return;
    }

    for (suAn = hedef; suAn != -1; suAn = onceki[suAn]) {
        rota[uzunluk++] = suAn;
    }

    printf("\n--- En Az Durakli Rota (BFS) ---\n");
    for (i = uzunluk - 1; i >= 0; i--) {
        printf("[%d] %s", rota[i], duraklar[rota[i]]);
        if (i > 0) {
            int m = komsuluk[rota[i]][rota[i - 1]];
            toplamMesafe += m;
            printf(" --(%d m)--> ", m);
        }
    }
    printf("\nToplam gecis: %d | Toplam mesafe: %d m\n", uzunluk - 1, toplamMesafe);
}

/* YIGIN - Gezilen durak gecmisi (Bagli Liste) */
struct YiginDugum {
    int durakNo;
    struct YiginDugum* sonraki;
};

struct YiginDugum* gecmisTepe = NULL;

void yiginaEkle(int no) {
    struct YiginDugum* yeni = (struct YiginDugum*)malloc(sizeof(struct YiginDugum));
    if (yeni == NULL) {
        printf("Bellek hatasi!\n");
        return;
    }
    yeni->durakNo = no;
    yeni->sonraki = gecmisTepe;
    gecmisTepe = yeni;
}

int yigindanCikar() {
    if (gecmisTepe == NULL) {
        printf("Gecmis bos! Geri donulecek onceki durak yok.\n");
        return -1;
    }
    struct YiginDugum* silinecek = gecmisTepe;
    int no = silinecek->durakNo;
    gecmisTepe = gecmisTepe->sonraki;
    free(silinecek);
    return no;
}

void gecmisTemizle() {
    struct YiginDugum* gecici;
    while (gecmisTepe != NULL) {
        gecici = gecmisTepe;
        gecmisTepe = gecmisTepe->sonraki;
        free(gecici);
    }
}

void duragaGit() {
    int hedef, i, ch, bulundu = 0;
    printf("\nMevcut Konum: [%d] %s\nKomsu duraklar:\n", mevcutDurak, duraklar[mevcutDurak]);
    for (i = 0; i < durakSayisi; i++) {
        if (komsuluk[mevcutDurak][i] > 0) {
            printf("  -> [%d] %s (%d m)\n", i, duraklar[i], komsuluk[mevcutDurak][i]);
            bulundu = 1;
        }
    }
    if (!bulundu) printf("  (Bagli yol yok.)\n");

    printf("Gitmek istediginiz durak no: ");
    if (scanf("%d", &hedef) != 1) {
        while ((ch = getchar()) != '\n' && ch != EOF);
        printf("Gecersiz durak numarasi!\n");
        return;
    }
    if (!gecerliDurak(hedef)) {
        printf("Gecersiz durak numarasi!\n");
        return;
    }
    if (hedef == mevcutDurak) {
        printf("Zaten bu duraktasiniz.\n");
        return;
    }
    if (komsuluk[mevcutDurak][hedef] <= 0) {
        printf("Bu iki durak arasinda dogrudan yol yok!\n");
        return;
    }
    yiginaEkle(mevcutDurak);
    printf("Gidildi: [%d] %s --(%d m)--> [%d] %s\n",
           mevcutDurak, duraklar[mevcutDurak], komsuluk[mevcutDurak][hedef], hedef, duraklar[hedef]);
    mevcutDurak = hedef;
}

void oncekiDuragaDon() {
    int onceki = yigindanCikar();
    if (onceki == -1) return;
    printf("Geri donuldu: [%d] %s -> [%d] %s\n",
           mevcutDurak, duraklar[mevcutDurak], onceki, duraklar[onceki]);
    mevcutDurak = onceki;
}

void gecmisYazdir() {
    struct YiginDugum* gecici = gecmisTepe;
    int sira = 1;
    printf("\n--- Durak Gecmisi ---\nMevcut Konum: [%d] %s\n", mevcutDurak, duraklar[mevcutDurak]);
    if (gecici == NULL) {
        printf("Gecmis bos!\n");
        return;
    }
    while (gecici != NULL) {
        printf("  %d. [%d] %s\n", sira++, gecici->durakNo, duraklar[gecici->durakNo]);
        gecici = gecici->sonraki;
    }
}

void menuYazdir() {
    printf("\n=== KAMPUS ULASIM SISTEMI ===\n");
    printf("Konum: [%d] %s\n", mevcutDurak, duraklar[mevcutDurak]);
    printf("1 - Duraklari Listele\n");
    printf("2 - Yol Haritasini Goster (Matris)\n");
    printf("3 - Yeni Yol Ekle / Guncelle\n");
    printf("4 - Yeni Durak Ekle\n");
    printf("5 - BFS ile Ulasilabilir Duraklar\n");
    printf("6 - En Az Durakli Rota Bul (BFS)\n");
    printf("7 - Duraga Git\n");
    printf("8 - Onceki Duraga Don\n");
    printf("9 - Durak Gecmisini Goster\n");
    printf("0 - Cikis\n");
}

int main() {
    int secim, durum, bas, hedef, ch;
    kampusuBaslat();

    do {
        menuYazdir();
        printf("Seciminiz: ");
        durum = scanf("%d", &secim);
        if (durum == EOF) break;
        if (durum != 1) {
            while ((ch = getchar()) != '\n' && ch != EOF);
            printf("Gecersiz giris! Lutfen bir sayi giriniz.\n");
            secim = -1;
            continue;
        }

        switch (secim) {
            case 1: duraklariListele(); break;
            case 2: matrisYazdir(); break;
            case 3: yolEkle(); break;
            case 4: durakEkle(); break;
            case 5:
                duraklariListele();
                printf("Baslangic durak no: ");
                if (scanf("%d", &bas) == 1) bfsUlasilabilir(bas);
                else {
                    while ((ch = getchar()) != '\n' && ch != EOF);
                    printf("Gecersiz durak numarasi!\n");
                }
                break;
            case 6:
                duraklariListele();
                printf("Baslangic durak no: ");
                if (scanf("%d", &bas) != 1) {
                    while ((ch = getchar()) != '\n' && ch != EOF);
                    printf("Gecersiz durak numarasi!\n");
                    break;
                }
                printf("Hedef durak no: ");
                if (scanf("%d", &hedef) != 1) {
                    while ((ch = getchar()) != '\n' && ch != EOF);
                    printf("Gecersiz durak numarasi!\n");
                    break;
                }
                bfsRotaBul(bas, hedef);
                break;
            case 7: duragaGit(); break;
            case 8: oncekiDuragaDon(); break;
            case 9: gecmisYazdir(); break;
            case 0: printf("Cikis yapiliyor...\n"); break;
            default: printf("0 ile 9 arasinda bir secim giriniz!\n");
        }
    } while (secim != 0);

    kuyrukTemizle();
    gecmisTemizle();
    return 0;
}
