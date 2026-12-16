#include <stdio.h>
#include <stdlib.h>

#define N 8
#define C_SU 4186.0

const char *malzeme[N] = {
    "Aluminyum", "Bakir", "Demir", "Gumus",
    "Altin", "Kursun", "Titanyum", "Cam"
};

const double c[N] = {900, 385, 450, 235, 129, 128, 523, 840};
const double rho[N] = {2700, 8960, 7870, 10490, 19300, 11340, 4510, 2500};
const double alfa[N] = {23e-6, 17e-6, 12e-6, 19e-6, 14e-6, 29e-6, 8.6e-6, 9e-6};
const double k[N] = {237, 401, 80, 429, 318, 35, 22, 1.0};

/* Hatali sayi girilirse tekrar sorar. */
double sayiOku(const char *mesaj) {
    double x;
    int sonuc;
    do {
        printf("%s", mesaj);
        sonuc = scanf("%lf", &x);
        if (sonuc != 1) {
            printf("Hatali giris! Sayisal deger giriniz.\n");
            while (getchar() != '\n');
        } else {
            while (getchar() != '\n');
            return x;
        }
    } while (1);
}

/* Negatif degerleri ternary ile pozitife cevirir. */
double pozitifYap(double x) {
    return (x < 0) ? -x : x;
}

double sifirOlmaz(const char *mesaj) {
    double x;
    do {
        x = pozitifYap(sayiOku(mesaj));
        if (x == 0) printf("Bu deger sifir olamaz. Tekrar giriniz.\n");
    } while (x == 0);
    return x;
}

void enBuyukEnKucuk(double *sonuc, int *buyuk, int *kucuk) {
    int i;
    *buyuk = 0;
    *kucuk = 0;
    for (i = 1; i < N; i++) {
        if (*(sonuc + i) > *(sonuc + *buyuk))
            *buyuk = i;
        if (*(sonuc + i) < *(sonuc + *kucuk))
            *kucuk = i;
    }
}

void sonuclariYaz(const char *baslik, const char *birim,
                  const char **adlar, double *sonuc) {
    int i, buyuk, kucuk;
    printf("\n--- %s ---\n", baslik);
    for (i = 0; i < N; i++)
        printf("%-12s : %.2f %s\n", *(adlar + i), *(sonuc + i), birim);

    enBuyukEnKucuk(sonuc, &buyuk, &kucuk);
    printf("En buyuk: %s (%.2f %s)\n", *(adlar + buyuk), *(sonuc + buyuk), birim);
    printf("En kucuk: %s (%.2f %s)\n", *(adlar + kucuk), *(sonuc + kucuk), birim);
}

/* 1. Q = m*c*deltaT */
void deney1(const char **adlar, const double *ozIsi) {
    double m = pozitifYap(sayiOku("Kutle (kg): "));
    double dt = sayiOku("Sicaklik degisimi (C): ");
    double *sonuc = malloc(N * sizeof(double));
    int i;

    if (sonuc == NULL) {
        printf("Bellek hatasi!\n");
        return;
    }

    for (i = 0; i < N; i++)
        *(sonuc + i) = m * (*(ozIsi + i)) * dt;

    sonuclariYaz("ISI MIKTARI", "J", adlar, sonuc);
    if (dt < 0) printf("Cisim isi verdi.\n");
    free(sonuc);
}

/* 2. deltaT = Q/(m*c) */
void deney2(const char **adlar, const double *ozIsi) {
    double q = sayiOku("Isi miktari (J): ");
    double m = sifirOlmaz("Kutle (kg): ");
    double *sonuc = malloc(N * sizeof(double));
    int i;

    if (sonuc == NULL) {
        printf("Bellek hatasi!\n");
        return;
    }

    for (i = 0; i < N; i++)
        *(sonuc + i) = q / (m * (*(ozIsi + i)));

    sonuclariYaz("SICAKLIK DEGISIMI", "C", adlar, sonuc);
    free(sonuc);
}

/* 3. m = rho*V */
void deney3(const char **adlar, const double *yogunluk) {
    double v = pozitifYap(sayiOku("Hacim (m^3): "));
    double *sonuc = malloc(N * sizeof(double));
    int i;

    if (sonuc == NULL) {
        printf("Bellek hatasi!\n");
        return;
    }

    for (i = 0; i < N; i++)
        *(sonuc + i) = (*(yogunluk + i)) * v;

    sonuclariYaz("KUTLE HESABI", "kg", adlar, sonuc);
    free(sonuc);
}

/* 4. C = rho*V*c */
void deney4(const char **adlar, const double *yogunluk, const double *ozIsi) {
    double v = pozitifYap(sayiOku("Hacim (m^3): "));
    double *sonuc = malloc(N * sizeof(double));
    int i;

    if (sonuc == NULL) {
        printf("Bellek hatasi!\n");
        return;
    }

    for (i = 0; i < N; i++)
        *(sonuc + i) = (*(yogunluk + i)) * v * (*(ozIsi + i));

    sonuclariYaz("ISI SIGASI", "J/K", adlar, sonuc);
    free(sonuc);
}

/* 5. deltaL = L0*alfa*deltaT */
void deney5(const char **adlar, const double *genlesme) {
    double l0 = pozitifYap(sayiOku("Ilk boy (m): "));
    double dt = sayiOku("Sicaklik degisimi (C): ");
    double *sonuc = malloc(N * sizeof(double));
    int i, buyuk, kucuk;

    if (sonuc == NULL) {
        printf("Bellek hatasi!\n");
        return;
    }

    printf("\n--- BOYCA UZAMA ---\n");
    for (i = 0; i < N; i++) {
        double uzama = l0 * (*(genlesme + i)) * dt;
        *(sonuc + i) = uzama * 1000;
        printf("%-12s : %.2f mm, son boy %.6f m\n",
               *(adlar + i), *(sonuc + i), l0 + uzama);
    }

    enBuyukEnKucuk(sonuc, &buyuk, &kucuk);
    printf("En buyuk uzama: %s (%.2f mm)\n", *(adlar + buyuk), *(sonuc + buyuk));
    printf("En kucuk uzama: %s (%.2f mm)\n", *(adlar + kucuk), *(sonuc + kucuk));
    free(sonuc);
}

/* 6. deltaV = V0*3*alfa*deltaT */
void deney6(const char **adlar, const double *genlesme) {
    double v0 = pozitifYap(sayiOku("Ilk hacim (m^3): "));
    double dt = sayiOku("Sicaklik degisimi (C): ");
    double *sonuc = malloc(N * sizeof(double));
    int i;

    if (sonuc == NULL) {
        printf("Bellek hatasi!\n");
        return;
    }

    for (i = 0; i < N; i++)
        *(sonuc + i) = v0 * 3 * (*(genlesme + i)) * dt * 1000000;

    sonuclariYaz("HACIM GENLESMESI", "cm^3", adlar, sonuc);
    free(sonuc);
}

/* 7. P = k*A*(T1-T2)/d */
void deney7(const char **adlar, const double *iletkenlik) {
    double alan = pozitifYap(sayiOku("Alan (m^2): "));
    double d = sifirOlmaz("Kalınlik (m): ");
    double t1 = sayiOku("Sicak taraf sicakligi (C): ");
    double t2 = sayiOku("Soguk taraf sicakligi (C): ");
    double *sonuc = malloc(N * sizeof(double));
    int i;

    if (sonuc == NULL) {
        printf("Bellek hatasi!\n");
        return;
    }

    for (i = 0; i < N; i++)
        *(sonuc + i) = (*(iletkenlik + i)) * alan * (t1 - t2) / d;

    sonuclariYaz("ISI ILETIMI", "W", adlar, sonuc);
    free(sonuc);
}

/* 8. t = m*c*deltaT/P */
void deney8(const char **adlar, const double *ozIsi) {
    double m = pozitifYap(sayiOku("Kutle (kg): "));
    double dt, p = sifirOlmaz("Isitici gucu (W): ");
    double *sonuc = malloc(N * sizeof(double));
    int i, buyuk, kucuk;

    if (sonuc == NULL) {
        printf("Bellek hatasi!\n");
        return;
    }

    do {
        dt = sayiOku("Sicaklik artisi (C, negatif olamaz): ");
        if (dt < 0) printf("Negatif deger giremezsiniz.\n");
    } while (dt < 0);

    printf("\n--- ISITICI SURESI ---\n");
    for (i = 0; i < N; i++) {
        *(sonuc + i) = m * (*(ozIsi + i)) * dt / p;
        printf("%-12s : %.2f saniye (%d dakika %.2f saniye)\n",
               *(adlar + i), *(sonuc + i), (int)(*(sonuc + i) / 60),
               *(sonuc + i) - (int)(*(sonuc + i) / 60) * 60);
    }

    enBuyukEnKucuk(sonuc, &buyuk, &kucuk);
    printf("En uzun sure: %s (%.2f s)\n", *(adlar + buyuk), *(sonuc + buyuk));
    printf("En kisa sure: %s (%.2f s)\n", *(adlar + kucuk), *(sonuc + kucuk));
    free(sonuc);
}

/* 9. Malzeme ve su arasindaki isi dengesi */
void deney9(const char **adlar, const double *ozIsi) {
    double m1 = pozitifYap(sayiOku("Malzeme kutlesi (kg): "));
    double t1 = sayiOku("Malzeme sicakligi (C): ");
    double m2 = pozitifYap(sayiOku("Su kutlesi (kg): "));
    double t2 = sayiOku("Su sicakligi (C): ");
    double *sonuc;
    int i;

    while (m1 == 0 && m2 == 0) {
        printf("Iki kutle ayni anda sifir olamaz. Tekrar giriniz.\n");
        m1 = pozitifYap(sayiOku("Malzeme kutlesi (kg): "));
        m2 = pozitifYap(sayiOku("Su kutlesi (kg): "));
    }

    sonuc = malloc(N * sizeof(double));
    if (sonuc == NULL) {
        printf("Bellek hatasi!\n");
        return;
    }

    for (i = 0; i < N; i++) {
        double pay = m1 * (*(ozIsi + i)) * t1 + m2 * C_SU * t2;
        double payda = m1 * (*(ozIsi + i)) + m2 * C_SU;
        *(sonuc + i) = pay / payda;
    }

    sonuclariYaz("ISIL DENGE", "C", adlar, sonuc);
    if (t1 > t2) printf("Malzeme isi verir, su isi alir.\n");
    else if (t1 < t2) printf("Malzeme isi alir, su isi verir.\n");
    else printf("Isi alisverisi olmaz.\n");
    free(sonuc);
}

void menu(void) {
    printf("\n======= ISIL DENEY MENUSU =======\n");
    printf("1- Isi miktari        2- Sicaklik degisimi\n");
    printf("3- Kutle hesabi       4- Isi sigasi\n");
    printf("5- Boyca uzama        6- Hacim genlesmesi\n");
    printf("7- Isi iletimi        8- Isitici suresi\n");
    printf("9- Isil denge         0- Cikis\n");
}

int main(void) {
    char ad[100], sicil[50];
    int secim, deneySayisi = 0, sonuc;

    printf("Muhendis adi soyadi: ");
    scanf(" %99[^\n]", ad);
    printf("Laboratuvar sicil numarasi: ");
    scanf(" %49s", sicil);

    printf("\n========== DENEY TUTANAGI ==========\n");
    printf("Muhendis: %s\nSicil numarasi: %s\n", ad, sicil);

    while (1) {
        menu();
        printf("Seciminiz: ");
        sonuc = scanf("%d", &secim);

        if (sonuc != 1) {
            printf("Hatali secim! 0-9 arasinda sayi giriniz.\n");
            while (getchar() != '\n');
            continue;
        }
        while (getchar() != '\n');

        switch (secim) {
            case 1: deney1(malzeme, c); break;
            case 2: deney2(malzeme, c); break;
            case 3: deney3(malzeme, rho); break;
            case 4: deney4(malzeme, rho, c); break;
            case 5: deney5(malzeme, alfa); break;
            case 6: deney6(malzeme, alfa); break;
            case 7: deney7(malzeme, k); break;
            case 8: deney8(malzeme, c); break;
            case 9: deney9(malzeme, c); break;
            case 0: break;
            default:
                printf("Gecersiz secim. 0-9 arasinda seciniz.\n");
                continue;
        }

        if (secim == 0)
            break;
        if (secim >= 1 && secim <= 9)
            deneySayisi++;
    }

    printf("\nProgram bitti. Yapilan deney sayisi: %d\n", deneySayisi);
    return 0;
}
