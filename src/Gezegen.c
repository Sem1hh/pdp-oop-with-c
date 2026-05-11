#include "Gezegen.h"
#include <stdlib.h>
#include <string.h>



// Statik yöntemler
static void _advanceHour(Gezegen *g) {
    Zaman_advanceOneHour(&g->zaman);
}
static void _ageInhabitants(Gezegen *g) {
    for (Kisi *p = g->nufus->head; p; p = p->next)
        Kisi_decreaseLifeFractional(p, g->yaslanmaKatsayi);
}

static void _removeDead(Gezegen *g) {
    KisiList_removeDead(g->nufus);
}
static void _disembark(Gezegen *g, KisiList *lst) {
    KisiList_concat(g->nufus, lst);
}
static void _removePassengers(Gezegen *g, KisiList *lst) {
    KisiList_removeList(g->nufus, lst);
}

Gezegen* Gezegen_new(
    const char *ad, int saatSayisi,
    Zaman baslangicZaman, double katsayi
) {
    Gezegen *g = malloc(sizeof *g);
    g->ad                = strdup(ad);
    g->zaman             = baslangicZaman;
    g->saatSayisi        = saatSayisi;
    g->yaslanmaKatsayi   = katsayi;
    g->nufus             = KisiList_new();
    g->advanceHour       = _advanceHour;
    g->ageInhabitants    = _ageInhabitants;
    g->removeDead        = _removeDead;
    g->disembark         = _disembark;
    g->removePassengers  = _removePassengers;
    return g;
}


void Gezegen_free(Gezegen* g) {
    if (!g) return;
    if (g->nufus) KisiList_free(g->nufus);
    free(g);
}

