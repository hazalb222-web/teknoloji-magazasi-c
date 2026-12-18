#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_URUN 30
#define AD_BOYUT 50
#define MARKA_BOYUT 30

enum Kategori {
    BILGISAYAR = 1,
    TELEFON,
    AKSESUAR,
    MONITOR,
    DIGER
};

enum Durum {
    SATISTA = 1,
    STOK_TUKENDI
};

struct Urun {
    int id;
    char ad[AD_BOYUT];
    char marka[MARKA_BOYUT];
    float fiyat;
    int stok;
    int satilanAdet;
    enum Kategori kategori;
    enum Durum durum;
};

void tamponTemizle() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int guvenliSayiOku(const char mesaj[]) {
    int sayi;
    while (1) {
        printf("%s", mesaj);
        if (scanf("%d", &sayi) == 1) {
            tamponTemizle();
            return sayi;
        }
        printf("Hata: Lutfen gecerli bir tam sayi girin!\n");
        tamponTemizle();
    }
}

float guvenliFiyatOku(const char mesaj[]) {
    float fiyat;
    while (1) {
        printf("%s", mesaj);
        if (scanf("%f", &fiyat) == 1) {
            tamponTemizle();
            return fiyat;
        }
        printf("Hata: Lutfen gecerli bir fiyat girin! (Ornek: 1500.50)\n");
        tamponTemizle();
    }
}

void guvenliMetinOku(const char mesaj[], char hedef[], int boyut) {
    char gecici[256];
    while (1) {
        printf("%s", mesaj);
        if (fgets(gecici, sizeof(gecici), stdin) == NULL) {
            hedef[0] = '\0';
            return;
        }

        int len = (int)strlen(gecici);
        if (len > 0 && gecici[len - 1] == '\n') {
            gecici[len - 1] = '\0';
            len--;
        }
        else {
            tamponTemizle();
        }

        int sadeceBosluk = 1;
        for (int i = 0; i < len; i++) {
            if (!isspace((unsigned char)gecici[i])) {
                sadeceBosluk = 0;
                break;
            }
        }

        if (len == 0 || sadeceBosluk) {
            printf("Hata: Bu alan bos birakilamaz!\n");
            continue;
        }
        if (len >= boyut) {
            printf("Hata: En fazla %d karakter girebilirsiniz!\n", boyut - 1);
            continue;
        }

        strcpy(hedef, gecici);
        return;
    }
}

void kategoriYazdir(enum Kategori k) {
    switch (k) {
    case BILGISAYAR: printf("Bilgisayar"); break;
    case TELEFON:    printf("Telefon");    break;
    case AKSESUAR:   printf("Aksesuar");   break;
    case MONITOR:    printf("Monitor");    break;
    case DIGER:      printf("Diger");      break;
    default:         printf("Bilinmiyor"); break;
    }
}

void durumYazdir(enum Durum d) {
    if (d == SATISTA) printf("Satista");
    else printf("Stok Tukendi");
}

enum Kategori kategoriSec() {
    int secim;
    while (1) {
        printf("\n1.Bilgisayar 2.Telefon 3.Aksesuar 4.Monitor 5.Diger\n");
        secim = guvenliSayiOku("Kategori seciniz (1-5): ");
        if (secim >= 1 && secim <= 5) {
            return (enum Kategori)secim;
        }
        printf("Hata: 1 ile 5 arasinda secim yapin!\n");
    }
}

int idKontrolEt(struct Urun urunler[], int urunSayisi, int id) {
    for (int i = 0; i < urunSayisi; i++) {
        if (urunler[i].id == id) {
            return i;
        }
    }
    return -1;
}

int ayniMiBuyukKucuk(char s1[], char s2[]) {
    int i = 0;
    while (s1[i] != '\0' && s2[i] != '\0') {
        if (tolower((unsigned char)s1[i]) != tolower((unsigned char)s2[i])) {
            return 0;
        }
        i++;
    }
    return (s1[i] == '\0' && s2[i] == '\0');
}

float indirimHesapla(float tutar) {
    if (tutar >= 5000.0f) return 0.15f;
    if (tutar >= 3000.0f) return 0.10f;
    if (tutar >= 1000.0f) return 0.05f;
    return 0.0f;
}

void urunYazdir(struct Urun u) {
    printf("ID: %d\n", u.id);
    printf("Urun Adi: %s\n", u.ad);
    printf("Marka: %s\n", u.marka);
    printf("Kategori: "); kategoriYazdir(u.kategori); printf("\n");
    printf("Fiyat: %.2f TL\n", u.fiyat);
    printf("Stok: %d\n", u.stok);
    printf("Satilan Adet: %d\n", u.satilanAdet);
    printf("Durum: "); durumYazdir(u.durum); printf("\n");
}

void menuGoster() {
    printf("   TEKNOLOJI MAGAZASI YONETIMI\n");
    printf("1. Urun Ekle\n");
    printf("2. Urunleri Listele\n");
    printf("3. Urun Ara\n");
    printf("4. Urun Bilgilerini Guncelle\n");
    printf("5. Satis Yap\n");
    printf("6. Stok Ekle\n");
    printf("7. Urun Sil\n");
    printf("8. Magaza Istatistikleri\n");
    printf("9. Urun Adi Analizi\n");
    printf("0. Cikis\n");
}

void urunEkle(struct Urun urunler[], int* urunSayisi) {
    if (*urunSayisi >= MAX_URUN) {
        printf("\nUyari: Kapasite dolu! (Maks %d urun)\n", MAX_URUN);
        return;
    }

    struct Urun yeni;
    while (1) {
        yeni.id = guvenliSayiOku("Urun ID: ");
        if (yeni.id <= 0) {
            printf("Hata: ID pozitif olmalidir!\n");
        }
        else if (idKontrolEt(urunler, *urunSayisi, yeni.id) != -1) {
            printf("Hata: Bu ID zaten kayitli!\n");
        }
        else {
            break;
        }
    }

    guvenliMetinOku("Urun Adi: ", yeni.ad, AD_BOYUT);
    guvenliMetinOku("Marka: ", yeni.marka, MARKA_BOYUT);
    yeni.kategori = kategoriSec();

    while (1) {
        yeni.fiyat = guvenliFiyatOku("Birim Fiyat (TL): ");
        if (yeni.fiyat > 0.0f) break;
        printf("Hata: Fiyat sifirdan buyuk olmalidir!\n");
    }

    while (1) {
        yeni.stok = guvenliSayiOku("Stok Miktari: ");
        if (yeni.stok >= 0) break;
        printf("Hata: Stok negatif olamaz!\n");
    }

    yeni.satilanAdet = 0;
    yeni.durum = (yeni.stok == 0) ? STOK_TUKENDI : SATISTA;

    urunler[*urunSayisi] = yeni;
    (*urunSayisi)++;
    printf("Basarili: Urun eklendi.\n");
}

void urunListele(struct Urun urunler[], int urunSayisi) {
    if (urunSayisi == 0) {
        printf("\nKayitli urun bulunmamaktadir.\n");
        return;
    }
    printf("\nURUN LISTESI (%d/%d)\n", urunSayisi, MAX_URUN);
    for (int i = 0; i < urunSayisi; i++) {
        urunYazdir(urunler[i]);
    }
}

void urunAra(struct Urun urunler[], int urunSayisi) {
    if (urunSayisi == 0) {
        printf("\nKayitli urun bulunmamaktadir.\n");
        return;
    }

    printf("\n1. ID ile ara\n2. Urun adi ile ara\n3. Marka ile ara\n");
    int secim = guvenliSayiOku("Seciminiz: ");
    int bulundu = 0;

    if (secim == 1) {
        int id = guvenliSayiOku("Aranan ID: ");
        int sira = idKontrolEt(urunler, urunSayisi, id);
        if (sira != -1) {
            urunYazdir(urunler[sira]);
            bulundu = 1;
        }
    }
    else if (secim == 2) {
        char aranan[AD_BOYUT];
        guvenliMetinOku("Aranan Urun Adi: ", aranan, AD_BOYUT);
        for (int i = 0; i < urunSayisi; i++) {
            if (ayniMiBuyukKucuk(urunler[i].ad, aranan)) {
                urunYazdir(urunler[i]);
                bulundu = 1;
            }
        }
    }
    else if (secim == 3) {
        char aranan[MARKA_BOYUT];
        guvenliMetinOku("Aranan Marka: ", aranan, MARKA_BOYUT);
        for (int i = 0; i < urunSayisi; i++) {
            if (ayniMiBuyukKucuk(urunler[i].marka, aranan)) {
                urunYazdir(urunler[i]);
                bulundu = 1;
            }
        }
    }
    else {
        printf("Hata: Gecersiz arama secenegi!\n");
        return;
    }

    if (!bulundu) printf("Urun bulunamadi.\n");
}

void urunGuncelle(struct Urun urunler[], int urunSayisi) {
    if (urunSayisi == 0) {
        printf("\nGuncellenecek urun yok.\n");
        return;
    }

    int id = guvenliSayiOku("Guncellenecek Urun ID: ");
    int sira = idKontrolEt(urunler, urunSayisi, id);
    if (sira == -1) {
        printf("Hata: Urun bulunamadi!\n");
        return;
    }

    guvenliMetinOku("Yeni Urun Adi: ", urunler[sira].ad, AD_BOYUT);
    guvenliMetinOku("Yeni Marka: ", urunler[sira].marka, MARKA_BOYUT);

    while (1) {
        urunler[sira].fiyat = guvenliFiyatOku("Yeni Fiyat (TL): ");
        if (urunler[sira].fiyat > 0.0f) break;
        printf("Hata: Fiyat sifirdan buyuk olmalidir!\n");
    }

    urunler[sira].kategori = kategoriSec();
    printf("Basarili: Urun guncellendi.\n");
}

void satisYap(struct Urun urunler[], int urunSayisi, float* toplamCiro) {
    if (urunSayisi == 0) {
        printf("\nSatilacak urun yok.\n");
        return;
    }

    int id = guvenliSayiOku("Satilacak Urun ID: ");
    int sira = idKontrolEt(urunler, urunSayisi, id);
    if (sira == -1) {
        printf("Hata: Urun bulunamadi!\n");
        return;
    }

    int miktar = guvenliSayiOku("Satis Miktari: ");
    if (miktar <= 0) {
        printf("Hata: Miktar sifir veya negatif olamaz!\n");
        return;
    }
    if (miktar > urunler[sira].stok) {
        printf("Hata: Yetersiz stok! Mevcut stok: %d\n", urunler[sira].stok);
        return;
    }

    float indirimsiz = urunler[sira].fiyat * miktar;
    float oran = indirimHesapla(indirimsiz);
    float indirimTutari = indirimsiz * oran;
    float odenecek = indirimsiz - indirimTutari;

    urunler[sira].stok -= miktar;
    urunler[sira].satilanAdet += miktar;
    *toplamCiro += odenecek;

    if (urunler[sira].stok == 0) {
        urunler[sira].durum = STOK_TUKENDI;
    }

    printf("\nSATIS FISI\n");
    printf("Urun: %s\n", urunler[sira].ad);
    printf("Birim Fiyat: %.2f TL\n", urunler[sira].fiyat);
    printf("Miktar: %d\n", miktar);
    printf("Indirimsiz Tutar: %.2f TL\n", indirimsiz);
    printf("Indirim Orani: %%%.0f\n", oran * 100);
    printf("Indirim Tutari: %.2f TL\n", indirimTutari);
    printf("Odenecek Tutar: %.2f TL\n", odenecek);
    printf("Kalan Stok: %d\n", urunler[sira].stok);
}

void stokEkle(struct Urun urunler[], int urunSayisi) {
    if (urunSayisi == 0) {
        printf("\nStok eklenecek urun yok.\n");
        return;
    }

    int id = guvenliSayiOku("Stok eklenecek Urun ID: ");
    int sira = idKontrolEt(urunler, urunSayisi, id);
    if (sira == -1) {
        printf("Hata: Urun bulunamadi!\n");
        return;
    }

    int miktar = guvenliSayiOku("Eklenecek Miktar: ");
    if (miktar <= 0) {
        printf("Hata: Miktar pozitif olmalidir!\n");
        return;
    }

    urunler[sira].stok += miktar;
    if (urunler[sira].durum == STOK_TUKENDI) {
        urunler[sira].durum = SATISTA;
        printf("Bilgi: Urun tekrar satisa acildi.\n");
    }
    printf("Basarili: Guncel stok: %d\n", urunler[sira].stok);
}

void urunSil(struct Urun urunler[], int* urunSayisi) {
    if (*urunSayisi == 0) {
        printf("\nSilinecek urun yok.\n");
        return;
    }

    int id = guvenliSayiOku("Silinecek Urun ID: ");
    int sira = idKontrolEt(urunler, *urunSayisi, id);
    if (sira == -1) {
        printf("Hata: Urun bulunamadi!\n");
        return;
    }
    if (urunler[sira].stok > 0) {
        printf("Hata: Stogunda urun bulunan kayit silinemez!\n");
        return;
    }

    for (int i = sira; i < *urunSayisi - 1; i++) {
        urunler[i] = urunler[i + 1];
    }
    (*urunSayisi)--;
    printf("Basarili: Urun silindi.\n");
}

void istatistikGoster(struct Urun urunler[], int urunSayisi, float toplamCiro) {
    printf("\nMAGAZA ISTATISTIKLERI\n");
    if (urunSayisi == 0) {
        printf("Kayitli urun bulunmamaktadir.\n");
        printf("Toplam Ciro: %.2f TL\n", toplamCiro);
        return;
    }

    int toplamStok = 0, toplamSatilan = 0, stoguTukenen = 0;
    float fiyatToplami = 0.0f, stokDegeri = 0.0f;
    int enPahali = 0, enUcuz = 0, enCokSatan = 0;

    for (int i = 0; i < urunSayisi; i++) {
        toplamStok += urunler[i].stok;
        toplamSatilan += urunler[i].satilanAdet;
        fiyatToplami += urunler[i].fiyat;
        stokDegeri += urunler[i].fiyat * urunler[i].stok;

        if (urunler[i].stok == 0) stoguTukenen++;
        if (urunler[i].fiyat > urunler[enPahali].fiyat) enPahali = i;
        if (urunler[i].fiyat < urunler[enUcuz].fiyat) enUcuz = i;
        if (urunler[i].satilanAdet > urunler[enCokSatan].satilanAdet) enCokSatan = i;
    }

    printf("Kayitli Urun Cesidi : %d\n", urunSayisi);
    printf("Toplam Stok         : %d\n", toplamStok);
    printf("Toplam Satilan Urun : %d\n", toplamSatilan);
    printf("Ortalama Urun Fiyati: %.2f TL\n", fiyatToplami / urunSayisi);
    printf("En Pahali Urun      : %s (%.2f TL)\n", urunler[enPahali].ad, urunler[enPahali].fiyat);
    printf("En Ucuz Urun        : %s (%.2f TL)\n", urunler[enUcuz].ad, urunler[enUcuz].fiyat);

    if (urunler[enCokSatan].satilanAdet > 0) {
        printf("En Cok Satan Urun   : %s (%d adet)\n", urunler[enCokSatan].ad, urunler[enCokSatan].satilanAdet);
    }
    else {
        printf("En Cok Satan Urun   : Henuz satis yapilmadi.\n");
    }

    printf("Toplam Stok Degeri  : %.2f TL\n", stokDegeri);
    printf("Stogu Tukenen Urun  : %d\n", stoguTukenen);
    printf("Toplam Ciro         : %.2f TL\n", toplamCiro);
}

void metinAnalizEt(struct Urun urunler[], int urunSayisi) {
    if (urunSayisi == 0) {
        printf("\nAnaliz edilecek urun yok.\n");
        return;
    }

    int id = guvenliSayiOku("Analiz edilecek Urun ID: ");
    int sira = idKontrolEt(urunler, urunSayisi, id);
    if (sira == -1) {
        printf("Hata: Urun bulunamadi!\n");
        return;
    }

    char metin[AD_BOYUT], buyuk[AD_BOYUT], kucuk[AD_BOYUT], ters[AD_BOYUT];
    strcpy(metin, urunler[sira].ad);
    int len = (int)strlen(metin);

    int sesli = 0, sessiz = 0, rakam = 0, bosluk = 0, ozel = 0, kelime = 0;
    int kelimeIcinde = 0;

    for (int i = 0; i < len; i++) {
        unsigned char c = (unsigned char)metin[i];
        buyuk[i] = (char)toupper(c);
        kucuk[i] = (char)tolower(c);
        ters[i] = metin[len - 1 - i];

        if (isspace(c)) {
            bosluk++;
            kelimeIcinde = 0;
        }
        else {
            if (!kelimeIcinde) {
                kelime++;
                kelimeIcinde = 1;
            }
            if (isalpha(c)) {
                char alt = (char)tolower(c);
                if (alt == 'a' || alt == 'e' || alt == 'i' || alt == 'o' || alt == 'u') sesli++;
                else sessiz++;
            }
            else if (isdigit(c)) {
                rakam++;
            }
            else {
                ozel++;
            }
        }
    }

    buyuk[len] = '\0';
    kucuk[len] = '\0';
    ters[len] = '\0';

    printf("\nUrun Adi: %s\n\n", metin);
    printf("Karakter Sayisi: %d\n", len);
    printf("Sesli Harf     : %d\n", sesli);
    printf("Sessiz Harf    : %d\n", sessiz);
    printf("Rakam          : %d\n", rakam);
    printf("Bosluk         : %d\n", bosluk);
    printf("Kelime Sayisi  : %d\n", kelime);
    printf("Ozel Karakter  : %d\n\n", ozel);
    printf("Buyuk Harf     : %s\n", buyuk);
    printf("Kucuk Harf     : %s\n", kucuk);
    printf("Ters Yazim     : %s\n", ters);
}

int main() {
    struct Urun urunler[MAX_URUN];
    int urunSayisi = 0;
    float toplamCiro = 0.0f;
    int secim;

    do {
        menuGoster();
        secim = guvenliSayiOku("Seciminiz: ");

        switch (secim) {
        case 1: urunEkle(urunler, &urunSayisi); break;
        case 2: urunListele(urunler, urunSayisi); break;
        case 3: urunAra(urunler, urunSayisi); break;
        case 4: urunGuncelle(urunler, urunSayisi); break;
        case 5: satisYap(urunler, urunSayisi, &toplamCiro); break;
        case 6: stokEkle(urunler, urunSayisi); break;
        case 7: urunSil(urunler, &urunSayisi); break;
        case 8: istatistikGoster(urunler, urunSayisi, toplamCiro); break;
        case 9: metinAnalizEt(urunler, urunSayisi); break;
        case 0: printf("Cikis yapiliyor...\n"); break;
        default: printf("Hata: Gecersiz secim! (0-9 arasi girin)\n");
        }
    } while (secim != 0);

    return 0;
}