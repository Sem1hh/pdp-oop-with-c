#include "DosyaOkuma.h"
#include "KisiList.h"
#include "UzayAraci.h"
#include "Gezegen.h"
#include "KayacGezegen.h"
#include "UzayAraciList.h"
#include "GezegenList.h"
#include "GazDeviGezegen.h"
#include "BuzDeviGezegen.h"
#include "CuceGezegen.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

KisiList* DosyaOkuma_readKisiler(const char *path) {
    FILE *f = fopen(path, "r");
    if (!f) { perror(path); exit(1); }
    KisiList *list = KisiList_new();
    char satir[512];
    char isim[128], gemi[128];
    int yas;
    double omur;
    while (fgets(satir, sizeof satir, f)) {
        if (sscanf(satir, "%127[^#]#%d#%lf#%127[^\n]", isim, &yas, &omur, gemi) == 4) {
            KisiList_add(list, Kisi_new(isim, omur, gemi));
        }
    }
    fclose(f);
    return list;
}

GezegenList* DosyaOkuma_readGezegenler(const char *path) {
    FILE *f = fopen(path, "r");
    if (!f) { perror(path); exit(1); }
    GezegenList *list = GezegenList_new();
    char satir[512], ad[128], date[32];
    int tip, saat;
    while (fgets(satir, sizeof satir, f)) {
        if (sscanf(satir, "%127[^#]#%d#%d#%31[^\n]", ad, &tip, &saat, date) == 4) {
            Zaman z = Zaman_parse(date, saat);
            Gezegen *g = NULL;
            switch (tip) {
                case 0: g = KayacGezegen_new(ad, saat, z); break;
                case 1: g = GazDeviGezegen_new(ad, saat, z); break;
                case 2: g = BuzDeviGezegen_new(ad, saat, z); break;
                case 3: g = CuceGezegen_new(ad, saat, z); break;
                default: continue;
            }
            if (g) GezegenList_add(list, g);
        }
    }
    fclose(f);
    return list;
}

UzayAraciList* DosyaOkuma_readAraclar(
    const char *path,
    KisiList   *allKisiler,
    GezegenList *gezegenler
) {
    FILE *f = fopen(path, "r");
    if (!f) { perror(path); exit(1); }
    UzayAraciList *lst = UzayAraciList_new();
    char satir[512], ad[128], from[128], to[128], date[32];
    int dist;
    while (fgets(satir, sizeof satir, f)) {
        if (sscanf(satir, "%127[^#]#%127[^#]#%127[^#]#%31[^#]#%d", ad, from, to, date, &dist) == 5) {
            Gezegen *g_from = GezegenList_find(gezegenler, from);
            if (!g_from) continue;
            Zaman d = Zaman_parse(date, g_from->saatSayisi);
            UzayAraci *u = UzayAraci_new(ad, from, to, d, dist);
            KisiList *pl = KisiList_filterByShip(allKisiler, ad);
            u->passengerList = pl;
            UzayAraciList_add(lst, u);
        }
    }
    fclose(f);
    return lst;
}
