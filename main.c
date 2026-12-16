#include <stdio.h>
#include <stdlib.h>

#define N 8
#define C_SU 4186.0

void tamponTemizle(void);
void satirSonuSil(char *metin);
double mutlakDeger(double x);
void enBuyukEnKucuk(const double *sonuclar, int n, int *maxIndis, int *minIndis);

void deney1(const char *muhendis, const char *sicil, const char **malzemeler, const double *c, const double *m, const double *dT);
void deney2(const char *muhendis, const char *sicil, const char **malzemeler, const double *c, const double *Q, const double *m);
void deney3(const char *muhendis, const char *sicil, const char **malzemeler, const double *ro, const double *V);
void deney4(const char *muhendis, const char *sicil, const char **malzemeler, const double *ro, const double *c, const double *V);
void deney5(const char *muhendis, const char *sicil, const char **malzemeler, const double *alfa, const double *L0, const double *dT);
void deney6(const char *muhendis, const char *sicil, const char **malzemeler, const double *alfa, const double *V0, const double *dT);
void deney7(const char *muhendis, const char *sicil, const char **malzemeler, const double *k, const double *A, const double *d, const double *T1, const double *T2);
void deney8(const char *muhendis, const char *sicil, const char **malzemeler, const double *c, const double *m, const double *dT, const double *P);
void deney9(const char *muhendis, const char *sicil, const char **malzemeler, const double *c, const double *m1, const double *T1, const double *m2, const double *T2);

int main(void) {
    // Paralel malzeme dizileri (0: Aluminyum ... 7: Cam)
    const char *malzemeler[N] = {
        "Aluminyum", "Bakir", "Demir", "Gumus",
        "Altin", "Kursun", "Titanyum", "Cam"
    };
    double c[N]    = {900.0, 385.0, 450.0, 235.0, 129.0, 128.0, 523.0, 840.0};
    double ro[N]   = {2700.0, 8960.0, 7870.0, 10490.0, 19300.0, 11340.0, 4510.0, 2500.0};
    double alfa[N] = {23e-6, 17e-6, 12e-6, 19e-6, 14e-6, 29e-6, 8.6e-6, 9e-6};
    double k[N]    = {237.0, 401.0, 80.0, 429.0, 318.0, 35.0, 22.0, 1.0};

    char muhendis[100];
    char sicil[50];
    int secim = -1;
    int deneySayisi = 0;

    printf("MALZEME LABORATUVARI ISIL DENEY SIMULASYONU\n");
    printf("-------------------------------------------\n");
    printf("Muhendis Adi Soyadi : ");
    fgets(muhendis, 100, stdin);
    satirSonuSil(muhendis);

    printf("Sicil Numarasi      : ");
    fgets(sicil, 50, stdin);
    satirSonuSil(sicil);

    do {
        printf("\n----------- DENEY MENUSU -----------\n");
        printf("1. Isi Miktari Deneyi\n");
        printf("2. Sicaklik Degisimi Deneyi\n");
        printf("3. Kutle Olcum Deneyi\n");
        printf("4. Isi Sigasi Deneyi\n");
        printf("5. Boyca Uzama Deneyi\n");
        printf("6. Hacimce Genlesme Deneyi\n");
        printf("7. Isi Iletimi Deneyi\n");
        printf("8. Isitici Suresi Deneyi\n");
        printf("9. Isil Denge (Kalorimetre) Deneyi\n");
        printf("0. Cikis\n");
        printf("------------------------------------\n");
        printf("Seciminiz (0-9): ");

        if (scanf("%d", &secim) != 1) {
            tamponTemizle();
            printf("Uyari: Lutfen sayi giriniz.\n");
            secim = -1;
            continue;
        }
        tamponTemizle();

        if (secim < 0 || secim > 9) {
            printf("Uyari: Gecersiz secim yaptiniz. 0-9 arasinda bir deger girin.\n");
            continue;
        }

        if (secim == 0) {
            break;
        }

        switch (secim) {
            case 1: {
                double m, dT;
                printf("Kutle m (kg): ");
                scanf("%lf", &m);
                m = mutlakDeger(m);

                printf("Sicaklik degisimi dT (C): ");
                scanf("%lf", &dT);
                tamponTemizle();

                deney1(muhendis, sicil, malzemeler, c, &m, &dT);
                deneySayisi++;
                break;
            }
            case 2: {
                double Q, m;
                printf("Verilen/alinan isi Q (J): ");
                scanf("%lf", &Q);

                do {
                    printf("Kutle m (kg): ");
                    scanf("%lf", &m);
                    m = mutlakDeger(m);
                    if (m == 0) {
                        printf("Uyari: Kutle sifir olamaz, tekrar giriniz.\n");
                    }
                } while (m == 0);
                tamponTemizle();

                deney2(muhendis, sicil, malzemeler, c, &Q, &m);
                deneySayisi++;
                break;
            }
            case 3: {
                double V;
                printf("Hacim V (m^3): ");
                scanf("%lf", &V);
                V = mutlakDeger(V);
                tamponTemizle();

                deney3(muhendis, sicil, malzemeler, ro, &V);
                deneySayisi++;
                break;
            }
            case 4: {
                double V;
                printf("Hacim V (m^3): ");
                scanf("%lf", &V);
                V = mutlakDeger(V);
                tamponTemizle();

                deney4(muhendis, sicil, malzemeler, ro, c, &V);
                deneySayisi++;
                break;
            }
            case 5: {
                double L0, dT;
                printf("Ilk boy L0 (m): ");
                scanf("%lf", &L0);
                L0 = mutlakDeger(L0);

                printf("Sicaklik degisimi dT (C): ");
                scanf("%lf", &dT);
                tamponTemizle();

                deney5(muhendis, sicil, malzemeler, alfa, &L0, &dT);
                deneySayisi++;
                break;
            }
            case 6: {
                double V0, dT;
                printf("Ilk hacim V0 (m^3): ");
                scanf("%lf", &V0);
                V0 = mutlakDeger(V0);

                printf("Sicaklik degisimi dT (C): ");
                scanf("%lf", &dT);
                tamponTemizle();

                deney6(muhendis, sicil, malzemeler, alfa, &V0, &dT);
                deneySayisi++;
                break;
            }
            case 7: {
                double A, d, T1, T2;
                printf("Levha alani A (m^2): ");
                scanf("%lf", &A);
                A = mutlakDeger(A);

                do {
                    printf("Levha kalinligi d (m): ");
                    scanf("%lf", &d);
                    d = mutlakDeger(d);
                    if (d == 0) {
                        printf("Uyari: Kalinlik sifir olamaz, tekrar giriniz.\n");
                    }
                } while (d == 0);

                printf("Sicak taraf T1 (C): ");
                scanf("%lf", &T1);
                printf("Soguk taraf T2 (C): ");
                scanf("%lf", &T2);
                tamponTemizle();

                deney7(muhendis, sicil, malzemeler, k, &A, &d, &T1, &T2);
                deneySayisi++;
                break;
            }
            case 8: {
                double m, dT, P;
                printf("Kutle m (kg): ");
                scanf("%lf", &m);
                m = mutlakDeger(m);

                do {
                    printf("Istenen sicaklik artisi dT (C): ");
                    scanf("%lf", &dT);
                    if (dT < 0) {
                        printf("Uyari: Isitici sogutma yapamaz, dT negatif olamaz.\n");
                    }
                } while (dT < 0);

                do {
                    printf("Isitici gucu P (W): ");
                    scanf("%lf", &P);
                    P = mutlakDeger(P);
                    if (P == 0) {
                        printf("Uyari: Guc sifir olamaz, tekrar giriniz.\n");
                    }
                } while (P == 0);
                tamponTemizle();

                deney8(muhendis, sicil, malzemeler, c, &m, &dT, &P);
                deneySayisi++;
                break;
            }
            case 9: {
                double m1, T1, m2, T2;
                do {
                    printf("Malzeme kutlesi m1 (kg): ");
                    scanf("%lf", &m1);
                    m1 = mutlakDeger(m1);

                    printf("Suyun kutlesi m2 (kg): ");
                    scanf("%lf", &m2);
                    m2 = mutlakDeger(m2);

                    if (m1 == 0 && m2 == 0) {
                        printf("Uyari: m1 ve m2 ayni anda sifir olamaz, tekrar giriniz.\n");
                    }
                } while (m1 == 0 && m2 == 0);

                printf("Malzeme ilk sicakligi T1 (C): ");
                scanf("%lf", &T1);
                printf("Suyun ilk sicakligi T2 (C): ");
                scanf("%lf", &T2);
                tamponTemizle();

                deney9(muhendis, sicil, malzemeler, c, &m1, &T1, &m2, &T2);
                deneySayisi++;
                break;
            }
        }
    } while (secim != 0);

    printf("\n--- OTURUM OZETI ---\n");
    printf("Muhendis: %s | Sicil No: %s\n", muhendis, sicil);
    printf("Yapilan toplam deney sayisi: %d\n", deneySayisi);
    printf("Program kapatildi.\n");

    return 0;
}

void tamponTemizle(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);
}

void satirSonuSil(char *metin) {
    while (*metin != '\0') {
        if (*metin == '\n' || *metin == '\r') {
            *metin = '\0';
            return;
        }
        metin++;
    }
}

// Negatif olamayacak degerleri sadece ternary operatoru ile pozitife cevirir
double mutlakDeger(double x) {
    return (x < 0) ? -x : x;
}

void enBuyukEnKucuk(const double *sonuclar, int n, int *maxIndis, int *minIndis) {
    *maxIndis = 0;
    *minIndis = 0;

    for (int i = 1; i < n; i++) {
        if (*(sonuclar + i) > *(sonuclar + *maxIndis)) {
            *maxIndis = i;
        }
        if (*(sonuclar + i) < *(sonuclar + *minIndis)) {
            *minIndis = i;
        }
    }
}

// Deney 1: Isi Miktari (Q = m * c * dT)
void deney1(const char *muhendis, const char *sicil, const char **malzemeler, const double *c, const double *m, const double *dT) {
    double *sonuclar = (double *)malloc(N * sizeof(double));
    if (sonuclar == NULL) {
        printf("Hata: Bellek ayrilamadi.\n");
        return;
    }

    int maxIndis, minIndis;
    printf("\n-------------------------------------------\n");
    printf("DENEY TUTANAGI\n");
    printf("Muhendis: %s | Sicil No: %s\n", muhendis, sicil);
    printf("Deney 1 : Isi Miktari (m = %.2f kg, dT = %.2f C)\n", *m, *dT);
    printf("-------------------------------------------\n");

    for (int i = 0; i < N; i++) {
        *(sonuclar + i) = (*m) * (*(c + i)) * (*dT);
        printf("%-10s : Q = %10.2f J\n", *(malzemeler + i), *(sonuclar + i));
    }

    if (*dT < 0) {
        printf("Yorum      : dT negatif oldugu icin cisim isi verdi.\n");
    } else if (*dT > 0) {
        printf("Yorum      : dT pozitif oldugu icin cisim isi aldi.\n");
    } else {
        printf("Yorum      : Sicaklik degisimi sifir, isi alisverisi yok.\n");
    }

    enBuyukEnKucuk(sonuclar, N, &maxIndis, &minIndis);
    printf("-------------------------------------------\n");
    printf("En yuksek  : %s (%.2f J)\n", *(malzemeler + maxIndis), *(sonuclar + maxIndis));
    printf("En dusuk   : %s (%.2f J)\n", *(malzemeler + minIndis), *(sonuclar + minIndis));
    printf("-------------------------------------------\n");

    free(sonuclar);
}

// Deney 2: Sicaklik Degisimi (dT = Q / (m * c))
void deney2(const char *muhendis, const char *sicil, const char **malzemeler, const double *c, const double *Q, const double *m) {
    double *sonuclar = (double *)malloc(N * sizeof(double));
    if (sonuclar == NULL) {
        printf("Hata: Bellek ayrilamadi.\n");
        return;
    }

    int maxIndis, minIndis;
    printf("\n-------------------------------------------\n");
    printf("DENEY TUTANAGI\n");
    printf("Muhendis: %s | Sicil No: %s\n", muhendis, sicil);
    printf("Deney 2 : Sicaklik Degisimi (Q = %.2f J, m = %.2f kg)\n", *Q, *m);
    printf("-------------------------------------------\n");

    for (int i = 0; i < N; i++) {
        *(sonuclar + i) = (*Q) / ((*m) * (*(c + i)));
        printf("%-10s : dT = %8.2f C\n", *(malzemeler + i), *(sonuclar + i));
    }

    if (*Q < 0) {
        printf("Yorum      : Cisim isi kaybetti, sicaklik dustu.\n");
    } else {
        printf("Yorum      : Ozgul isisi kucuk olan malzemeler daha fazla isindi.\n");
    }

    enBuyukEnKucuk(sonuclar, N, &maxIndis, &minIndis);
    printf("-------------------------------------------\n");
    printf("En yuksek  : %s (%.2f C)\n", *(malzemeler + maxIndis), *(sonuclar + maxIndis));
    printf("En dusuk   : %s (%.2f C)\n", *(malzemeler + minIndis), *(sonuclar + minIndis));
    printf("-------------------------------------------\n");

    free(sonuclar);
}

// Deney 3: Kutle Olcumu (m = ro * V)
void deney3(const char *muhendis, const char *sicil, const char **malzemeler, const double *ro, const double *V) {
    double *sonuclar = (double *)malloc(N * sizeof(double));
    if (sonuclar == NULL) {
        printf("Hata: Bellek ayrilamadi.\n");
        return;
    }

    int maxIndis, minIndis;
    printf("\n-------------------------------------------\n");
    printf("DENEY TUTANAGI\n");
    printf("Muhendis: %s | Sicil No: %s\n", muhendis, sicil);
    printf("Deney 3 : Kutle Olcumu (V = %.2f m^3)\n", *V);
    printf("-------------------------------------------\n");

    for (int i = 0; i < N; i++) {
        *(sonuclar + i) = (*(ro + i)) * (*V);
        printf("%-10s : m = %10.2f kg\n", *(malzemeler + i), *(sonuclar + i));
    }

    printf("Yorum      : Ayni hacimde ozkutlesi buyuk olan malzeme daha agirdir.\n");

    enBuyukEnKucuk(sonuclar, N, &maxIndis, &minIndis);
    printf("-------------------------------------------\n");
    printf("En yuksek  : %s (%.2f kg)\n", *(malzemeler + maxIndis), *(sonuclar + maxIndis));
    printf("En dusuk   : %s (%.2f kg)\n", *(malzemeler + minIndis), *(sonuclar + minIndis));
    printf("-------------------------------------------\n");

    free(sonuclar);
}

// Deney 4: Isi Sigasi (m = ro * V, C = m * c)
void deney4(const char *muhendis, const char *sicil, const char **malzemeler, const double *ro, const double *c, const double *V) {
    double *sonuclar = (double *)malloc(N * sizeof(double));
    if (sonuclar == NULL) {
        printf("Hata: Bellek ayrilamadi.\n");
        return;
    }

    int maxIndis, minIndis;
    printf("\n-------------------------------------------\n");
    printf("DENEY TUTANAGI\n");
    printf("Muhendis: %s | Sicil No: %s\n", muhendis, sicil);
    printf("Deney 4 : Isi Sigasi (V = %.2f m^3)\n", *V);
    printf("-------------------------------------------\n");

    for (int i = 0; i < N; i++) {
        double m = (*(ro + i)) * (*V);
        *(sonuclar + i) = m * (*(c + i));
        printf("%-10s : C = %10.2f J/K (m = %.2f kg)\n", *(malzemeler + i), *(sonuclar + i), m);
    }

    printf("Yorum      : Isi sigasi yuksek malzemelerin sicakligini 1 K artirmak daha fazla isi gerektirir.\n");

    enBuyukEnKucuk(sonuclar, N, &maxIndis, &minIndis);
    printf("-------------------------------------------\n");
    printf("En yuksek  : %s (%.2f J/K)\n", *(malzemeler + maxIndis), *(sonuclar + maxIndis));
    printf("En dusuk   : %s (%.2f J/K)\n", *(malzemeler + minIndis), *(sonuclar + minIndis));
    printf("-------------------------------------------\n");

    free(sonuclar);
}

// Deney 5: Boyca Uzama (dL = L0 * alfa * dT, L = L0 + dL)
void deney5(const char *muhendis, const char *sicil, const char **malzemeler, const double *alfa, const double *L0, const double *dT) {
    double *sonuclar = (double *)malloc(N * sizeof(double));
    if (sonuclar == NULL) {
        printf("Hata: Bellek ayrilamadi.\n");
        return;
    }

    int maxIndis, minIndis;
    printf("\n-------------------------------------------\n");
    printf("DENEY TUTANAGI\n");
    printf("Muhendis: %s | Sicil No: %s\n", muhendis, sicil);
    printf("Deney 5 : Boyca Uzama (L0 = %.2f m, dT = %.2f C)\n", *L0, *dT);
    printf("-------------------------------------------\n");

    for (int i = 0; i < N; i++) {
        double dL_m = (*L0) * (*(alfa + i)) * (*dT);
        double L = (*L0) + dL_m;
        double dL_mm = dL_m * 1000.0;

        *(sonuclar + i) = dL_mm;
        printf("%-10s : dL = %8.2f mm | L = %.6f m\n", *(malzemeler + i), dL_mm, L);
    }

    if (*dT < 0) {
        printf("Yorum      : Sicaklik dustugu icin cubuklarda kisalma oldu.\n");
    } else {
        printf("Yorum      : Uzama katsayisi buyuk olan malzemeler daha cok uzadi.\n");
    }

    enBuyukEnKucuk(sonuclar, N, &maxIndis, &minIndis);
    printf("-------------------------------------------\n");
    printf("En yuksek  : %s (%.2f mm)\n", *(malzemeler + maxIndis), *(sonuclar + maxIndis));
    printf("En dusuk   : %s (%.2f mm)\n", *(malzemeler + minIndis), *(sonuclar + minIndis));
    printf("-------------------------------------------\n");

    free(sonuclar);
}

// Deney 6: Hacimce Genlesme (dV = V0 * 3 * alfa * dT)
void deney6(const char *muhendis, const char *sicil, const char **malzemeler, const double *alfa, const double *V0, const double *dT) {
    double *sonuclar = (double *)malloc(N * sizeof(double));
    if (sonuclar == NULL) {
        printf("Hata: Bellek ayrilamadi.\n");
        return;
    }

    int maxIndis, minIndis;
    printf("\n-------------------------------------------\n");
    printf("DENEY TUTANAGI\n");
    printf("Muhendis: %s | Sicil No: %s\n", muhendis, sicil);
    printf("Deney 6 : Hacimce Genlesme (V0 = %.2f m^3, dT = %.2f C)\n", *V0, *dT);
    printf("-------------------------------------------\n");

    for (int i = 0; i < N; i++) {
        double dV_m3 = (*V0) * (3.0 * (*(alfa + i))) * (*dT);
        *(sonuclar + i) = dV_m3 * 1000000.0; // m^3 -> cm^3
        printf("%-10s : dV = %10.2f cm^3\n", *(malzemeler + i), *(sonuclar + i));
    }

    printf("Yorum      : Hacimce genlesme katsayisi 3*alfa alinarak hesaplandi.\n");

    enBuyukEnKucuk(sonuclar, N, &maxIndis, &minIndis);
    printf("-------------------------------------------\n");
    printf("En yuksek  : %s (%.2f cm^3)\n", *(malzemeler + maxIndis), *(sonuclar + maxIndis));
    printf("En dusuk   : %s (%.2f cm^3)\n", *(malzemeler + minIndis), *(sonuclar + minIndis));
    printf("-------------------------------------------\n");

    free(sonuclar);
}

// Deney 7: Isi Iletimi (P = k * A * (T1 - T2) / d)
void deney7(const char *muhendis, const char *sicil, const char **malzemeler, const double *k, const double *A, const double *d, const double *T1, const double *T2) {
    double *sonuclar = (double *)malloc(N * sizeof(double));
    if (sonuclar == NULL) {
        printf("Hata: Bellek ayrilamadi.\n");
        return;
    }

    int maxIndis, minIndis;
    printf("\n-------------------------------------------\n");
    printf("DENEY TUTANAGI\n");
    printf("Muhendis: %s | Sicil No: %s\n", muhendis, sicil);
    printf("Deney 7 : Isi Iletimi (A = %.2f m^2, d = %.2f m, T1 = %.2f C, T2 = %.2f C)\n", *A, *d, *T1, *T2);
    printf("-------------------------------------------\n");

    for (int i = 0; i < N; i++) {
        *(sonuclar + i) = ((*(k + i)) * (*A) * ((*T1) - (*T2))) / (*d);
        printf("%-10s : P = %10.2f W\n", *(malzemeler + i), *(sonuclar + i));
    }

    printf("Yorum      : Isi iletkenligi yuksek olan malzemeler daha hizli isi iletir.\n");

    enBuyukEnKucuk(sonuclar, N, &maxIndis, &minIndis);
    printf("-------------------------------------------\n");
    printf("En yuksek  : %s (%.2f W)\n", *(malzemeler + maxIndis), *(sonuclar + maxIndis));
    printf("En dusuk   : %s (%.2f W)\n", *(malzemeler + minIndis), *(sonuclar + minIndis));
    printf("-------------------------------------------\n");

    free(sonuclar);
}

// Deney 8: Isitici Suresi (t = m * c * dT / P)
void deney8(const char *muhendis, const char *sicil, const char **malzemeler, const double *c, const double *m, const double *dT, const double *P) {
    double *sonuclar = (double *)malloc(N * sizeof(double));
    if (sonuclar == NULL) {
        printf("Hata: Bellek ayrilamadi.\n");
        return;
    }

    int maxIndis, minIndis;
    printf("\n-------------------------------------------\n");
    printf("DENEY TUTANAGI\n");
    printf("Muhendis: %s | Sicil No: %s\n", muhendis, sicil);
    printf("Deney 8 : Isitici Suresi (m = %.2f kg, dT = %.2f C, P = %.2f W)\n", *m, *dT, *P);
    printf("-------------------------------------------\n");

    for (int i = 0; i < N; i++) {
        double sure = ((*m) * (*(c + i)) * (*dT)) / (*P);
        int toplamSn = (int)sure;
        int dakika = toplamSn / 60;
        int saniye = toplamSn % 60;

        *(sonuclar + i) = sure;
        printf("%-10s : t = %8.2f s (%d:%02d dk:sn)\n", *(malzemeler + i), sure, dakika, saniye);
    }

    printf("Yorum      : Ozgul isisi buyuk malzemeleri isitmak daha uzun surer.\n");

    enBuyukEnKucuk(sonuclar, N, &maxIndis, &minIndis);
    printf("-------------------------------------------\n");
    printf("En yuksek  : %s (%.2f s)\n", *(malzemeler + maxIndis), *(sonuclar + maxIndis));
    printf("En dusuk   : %s (%.2f s)\n", *(malzemeler + minIndis), *(sonuclar + minIndis));
    printf("-------------------------------------------\n");

    free(sonuclar);
}

// Deney 9: Isil Denge (Kalorimetre)
void deney9(const char *muhendis, const char *sicil, const char **malzemeler, const double *c, const double *m1, const double *T1, const double *m2, const double *T2) {
    double *sonuclar = (double *)malloc(N * sizeof(double));
    if (sonuclar == NULL) {
        printf("Hata: Bellek ayrilamadi.\n");
        return;
    }

    int maxIndis, minIndis;
    printf("\n-------------------------------------------\n");
    printf("DENEY TUTANAGI\n");
    printf("Muhendis: %s | Sicil No: %s\n", muhendis, sicil);
    printf("Deney 9 : Isil Denge (m1 = %.2f kg, T1 = %.2f C, m2 = %.2f kg, T2 = %.2f C)\n", *m1, *T1, *m2, *T2);
    printf("-------------------------------------------\n");

    for (int i = 0; i < N; i++) {
        double pay = (*m1) * (*(c + i)) * (*T1) + (*m2) * C_SU * (*T2);
        double payda = (*m1) * (*(c + i)) + (*m2) * C_SU;
        *(sonuclar + i) = pay / payda;

        printf("%-10s : T_son = %6.2f C\n", *(malzemeler + i), *(sonuclar + i));
    }

    if (*T1 > *T2) {
        printf("Yorum      : Malzeme isi verdi, su isi aldi.\n");
    } else if (*T1 < *T2) {
        printf("Yorum      : Su isi verdi, malzeme isi aldi.\n");
    } else {
        printf("Yorum      : Isi alisverisi olmadi.\n");
    }

    enBuyukEnKucuk(sonuclar, N, &maxIndis, &minIndis);
    printf("-------------------------------------------\n");
    printf("En yuksek  : %s (%.2f C)\n", *(malzemeler + maxIndis), *(sonuclar + maxIndis));
    printf("En dusuk   : %s (%.2f C)\n", *(malzemeler + minIndis), *(sonuclar + minIndis));
    printf("-------------------------------------------\n");

    free(sonuclar);
}

