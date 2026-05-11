#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Simulasyon.h"
#include "DosyaOkuma.h"
#include "GezegenList.h"
#include "UzayAraciList.h"
#include "KisiList.h"

static void printPlanets(GezegenList *gl, UzayAraciList *ships) {
    printf("Gezegenler:   ");
    for (GezegenNode *n = gl->head; n; n = n->next) {
        printf("%-13s", n->gezegen->ad);
    }
    printf("\nTarih:        ");
    for (GezegenNode *n = gl->head; n; n = n->next) {
        Gezegen *g = n->gezegen;
        printf("%02d.%02d.%04d   ", g->zaman.day, g->zaman.month, g->zaman.year);
    }
    printf("\nSaat:         ");
    for (GezegenNode *n = gl->head; n; n = n->next) {
        Gezegen *g = n->gezegen;
        printf("%-13s", ""); // Boşluk ver, saat değerleri tam hizalı başlasın
    }
    // Şimdi saatleri hizalı şekilde yaz
    printf("\rSaat:         "); // İmleci başa döndür ve aynı satıra yaz
    for (GezegenNode *n = gl->head; n; n = n->next) {
        Gezegen *g = n->gezegen;
        printf("--%02d:00--    ",g->zaman.hour);
    }
    printf("\nNüfus:        ");
    for (GezegenNode *n = gl->head; n; n = n->next) {
        int cnt = 0;
        for (Kisi *p = n->gezegen->nufus->head; p; p = p->next) cnt++;
        for (UzayAraciNode *s = ships->head; s; s = s->next) {
            UzayAraci *u = s->gemi;
            if (!u->departed && !u->destroyed &&
                strcmp(u->fromPlanet, n->gezegen->ad) == 0) {
                for (Kisi *p = u->passengerList->head; p; p = p->next) cnt++;
            }
        }
        printf("%-13d", cnt);
    }
    printf("\n\n");
}




static void printShips(UzayAraciList *sl) {
    printf("Uzay Araçları:\n");
    printf("%-14s %-10s %-12s %-12s %-28s %-22s\n",
           "ADI", "DURUM", "ÇIKIŞ", "VARIŞ", "HEDEFE KALAN SAAT", "HEDEFE VARACAĞI TARİH");
           printf("-------------------------------------------------------------------------------------------------------\n");
    for (UzayAraciNode *n = sl->head; n; n = n->next) {
        UzayAraci *u = n->gemi;
        const char *durum = u->destroyed ? "IMHA"
                           : u->arrived   ? "VARDI"
                           : u->departed  ? "YOLDA"
                                          : "BEKLIYOR";
        char kalan[32];
        if (u->destroyed) strcpy(kalan, "--");
        else              snprintf(kalan, sizeof kalan, "%d", u->remainingHours);

        char varis[32];
        if (u->destroyed) strcpy(varis, "--");
        else snprintf(varis, sizeof varis,
                      "%02d.%02d.%04d %02d:00",
                      u->arrivalDate.day, u->arrivalDate.month,
                      u->arrivalDate.year, u->arrivalDate.hour);

        printf("%-14s %-10s %-12s %-12s %-28s %-22s\n",
               u->ad,
               durum,
               u->fromPlanet,
               u->toPlanet,
               kalan,
               varis);
    }
    printf("\n");
}



void Simulasyon_run(
    const char *kisiDosya,
    const char *aracDosya,
    const char *gezegenDosya
) {
    KisiList      *kisiler  = DosyaOkuma_readKisiler(kisiDosya);
    GezegenList   *gezegenl = DosyaOkuma_readGezegenler(gezegenDosya);
    UzayAraciList *gemiler  = DosyaOkuma_readAraclar(aracDosya, kisiler, gezegenl);

    // 0) Kalkış tarihi gezegenin başlangıcından önce olan araçları hemen IMHA et
    for (UzayAraciNode *n = gemiler->head; n; n = n->next) {
        UzayAraci *u = n->gemi;
        Gezegen *from = GezegenList_find(gezegenl, u->fromPlanet);
        if (from) {
            if (Zaman_compare(&u->departureDate, &from->zaman) < 0) {
                u->destroyed = 1;
                // (Debug için ekleyebilirsin:)
                // printf("IMHA: %s, kalkış tarihi (%02d.%02d.%04d %02d:00) gezegen %s'in başlangıcından önce!\n",
                //        u->ad, u->departureDate.day, u->departureDate.month, u->departureDate.year, u->departureDate.hour, from->ad);
            }
        }
    }

    // Kalkmamış araçların yolcularını gezegen nüfusuna ekle (kopya ile)
    for (UzayAraciNode *n = gemiler->head; n; n = n->next) {
        UzayAraci *u = n->gemi;
        if (!u->departed) {
            Gezegen *g = GezegenList_find(gezegenl, u->fromPlanet);
            for (Kisi *p = u->passengerList->head; p; p = p->next) {
                KisiList_add(g->nufus, Kisi_new(p->isim, p->remainingLife, p->shipName));
            }
        }
    }

    // Tahmini varış tarihlerini hesapla (IMHA araçları atla!)
    for (UzayAraciNode *n = gemiler->head; n; n = n->next) {
        UzayAraci *u = n->gemi;
        if (u->destroyed) continue; // YENİ: IMHA edilen araçlar atlanır
        Gezegen *from = GezegenList_find(gezegenl, u->fromPlanet);
        Zaman tmp = from->zaman;
        int wait = 0;
        while (tmp.day   != u->departureDate.day   ||
               tmp.month != u->departureDate.month ||
               tmp.year  != u->departureDate.year  ||
               tmp.hour  != u->departureDate.hour) {
            Zaman_advanceOneHour(&tmp);
            wait++;
        }
        int total = wait + u->remainingHours;
        Gezegen *to = GezegenList_find(gezegenl, u->toPlanet);
        Zaman arr = to->zaman;
        for (int i = 0; i < total; i++) {
            Zaman_advanceOneHour(&arr);
        }
        u->arrivalDate     = arr;
        u->arrivalProcessed= false;
    }

    int elapsed = 0;
    while (UzayAraciList_anyActive(gemiler)) {
        system("cls");
        printPlanets(gezegenl, gemiler);
        printShips(gemiler);

        // 1) KALKMADAN ÖNCE: passengerList tamamen boşsa araç IMHA!
        for (UzayAraciNode *n = gemiler->head; n; n = n->next) {
            UzayAraci *u = n->gemi;
            if (!u->departed && !u->destroyed &&
                (u->passengerList == NULL || u->passengerList->head == NULL)) {
                u->destroyed = 1;
            }
        }

        // 2) Kalkış (zamanı geldiğinde)
        for (UzayAraciNode *n = gemiler->head; n; n = n->next) {
            UzayAraci *u = n->gemi;
            if (!u->departed && !u->destroyed) {
                Gezegen *from = GezegenList_find(gezegenl, u->fromPlanet);
                if (from->zaman.day   == u->departureDate.day   &&
                    from->zaman.month == u->departureDate.month &&
                    from->zaman.year  == u->departureDate.year  &&
                    from->zaman.hour  == u->departureDate.hour) {
                    Gezegen_removePassengers(from, u->passengerList);
                    u->departed = 1;
                }
            }
        }

        // 3) Transit: yolda geçen saat ve yolcu yaşlandırma
        for (UzayAraciNode *n = gemiler->head; n; n = n->next) {
            UzayAraci *u = n->gemi;
            if (u->departed && !u->destroyed && !u->arrived) {
                UzayAraci_travelOneHour(u);
            }
        }

        // 4) Yolda IMHA: Yolcu kalmadıysa araç hemen imha!
        for (UzayAraciNode *n = gemiler->head; n; n = n->next) {
            UzayAraci *u = n->gemi;
            if (u->departed && !u->arrived && !u->destroyed &&
                (u->passengerList == NULL || u->passengerList->head == NULL)) {
                u->destroyed = 1;
            }
        }

        // 5) Varış: yolcuları gezegene ekle (sadece yaşayanlar)
        for (UzayAraciNode *n = gemiler->head; n; n = n->next) {
            UzayAraci *u = n->gemi;
           if (u->arrived && !u->destroyed && !u->arrivalProcessed) {
                KisiList_removeDead(u->passengerList);
                Gezegen *to = GezegenList_find(gezegenl, u->toPlanet);
                u->arrivedPassengers = KisiList_new();
                for (Kisi *p = u->passengerList->head; p; p = p->next) {
                    if (Kisi_isAlive(p)) {
                        Kisi *yeni = Kisi_new(p->isim, p->remainingLife, p->shipName);
                        KisiList_add(to->nufus, yeni);
                        KisiList_add(u->arrivedPassengers, Kisi_new(p->isim, p->remainingLife, p->shipName));
                    }
                }
                u->arrivalProcessed = true;
            }
        }
        for (UzayAraciNode *n = gemiler->head; n; n = n->next) {
            UzayAraci *u = n->gemi;
            if (u->arrived && !u->destroyed && u->arrivedPassengers && u->arrivedPassengers->head) {
                int hepsiOlmus = 1;
                Gezegen *to = GezegenList_find(gezegenl, u->toPlanet);
                for (Kisi *p = u->arrivedPassengers->head; p; p = p->next) {
                    Kisi *gNufus = to->nufus->head;
                    int hayatta = 0;
                    while (gNufus) {
                        if (strcmp(p->isim, gNufus->isim) == 0 && Kisi_isAlive(gNufus)) {
                            hayatta = 1;
                            break;
                        }
                        gNufus = gNufus->next;
                    }
                    if (hayatta) {
                        hepsiOlmus = 0;
                        break;
                    }
                }
                if (hepsiOlmus) {
                    u->destroyed = 1;
                }
            }
        }

        // 6) Varıştan sonra IMHA: Yolcu kalmadıysa araç hemen imha!
        for (UzayAraciNode *n = gemiler->head; n; n = n->next) {
            UzayAraci *u = n->gemi;
            if (u->arrived && !u->destroyed &&
                (u->passengerList == NULL || u->passengerList->head == NULL)) {
                u->destroyed = 1;
            }
        }

        // 7) Kalkmamış araç yolcularının gezegen katsayısı ile yaşlanması
        for (UzayAraciNode *n = gemiler->head; n; n = n->next) {
            UzayAraci *u = n->gemi;
            if (!u->departed && !u->destroyed) {
                Gezegen *g = GezegenList_find(gezegenl, u->fromPlanet);
                for (Kisi *p = u->passengerList->head; p; p = p->next) {
                    Kisi_decreaseLifeFractional(p, g->yaslanmaKatsayi);
                }
                KisiList_removeDead(u->passengerList);
            }
        }

        // 8) Gezegenlerde yaşlanma ve ölüleri sil
        for (GezegenNode *n = gezegenl->head; n; n = n->next) {
            Gezegen *g = n->gezegen;
            Gezegen_advanceHour(g);
            Gezegen_ageInhabitants(g);
            Gezegen_removeDead(g);
        }

        // 9) Yoldaki araç yolcularında her saat -1 yaşlanma ve ölüleri sil
        for (UzayAraciNode *n = gemiler->head; n; n = n->next) {
            UzayAraci *u = n->gemi;
            if (u->departed && !u->arrived && !u->destroyed) {
                for (Kisi *p = u->passengerList->head; p; p = p->next) {
                    Kisi_decreaseLife(p);
                }
                KisiList_removeDead(u->passengerList);
            }
        }

        elapsed++;
    }
    
      system("cls");
    printPlanets(gezegenl, gemiler);
    printShips(gemiler);
    printf("Toplam gecen saat: %d\nSimulasyon tamamlandi.\n", elapsed);

    // Ana simülasyon kodunun sonunda (ör: Simulasyon_run fonksiyonu sonrası):
KisiList_free(kisiler);
GezegenList_free(gezegenl);
UzayAraciList_free(gemiler);

}
