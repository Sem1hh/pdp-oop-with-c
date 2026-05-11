// include/Gezegen.h
#ifndef GEZEGEN_H
#define GEZEGEN_H

#include "Zaman.h"
#include "KisiList.h"

/**
 * Soyut "üst sınıf" Gezegen yapısı.
 * İçindeki fonksiyon pointer’ları, türe özgü metotlara yönlendirir.
 */
typedef struct Gezegen {
    char       *ad;                 // Gezegen adı
    Zaman       zaman;              // Mevcut lokal zaman
    int         saatSayisi;         // Bir gün kaç saat
    double      yaslanmaKatsayi;    // Yaşlanma faktörü
    KisiList   *nufus;              // O andaki nüfus (yolcular + yerdekiler)

    // Metot pointer’ları
    void (*advanceHour)(struct Gezegen*);
    void (*ageInhabitants)(struct Gezegen*);
    void (*removeDead)(struct Gezegen*);
    void (*disembark)(struct Gezegen*, KisiList*);
    void (*removePassengers)(struct Gezegen*, KisiList*);
} Gezegen;

/**
 * Soyut üst sınıf ctor:
 *  ad                → gezegen adı
 *  saatSayisi        → bir gün kaç saat
 *  baslangicZaman    → ilk zaman
 *  yaslanmaKatsayi   → yolcu yaşlanma faktörü (türe göre değişir)
 */
Gezegen* Gezegen_new(
    const char *ad,
    int         saatSayisi,
    Zaman       baslangicZaman,
    double      yaslanmaKatsayi
);


static inline void Gezegen_advanceHour(Gezegen *g) {
    g->advanceHour(g);
}
static inline void Gezegen_ageInhabitants(Gezegen *g) {
    g->ageInhabitants(g);
}
static inline void Gezegen_removeDead(Gezegen *g) {
    g->removeDead(g);
}
static inline void Gezegen_disembark(Gezegen *g, KisiList *list) {
    g->disembark(g, list);
}
static inline void Gezegen_removePassengers(Gezegen *g, KisiList *list) {
    g->removePassengers(g, list);
}

void Gezegen_free( Gezegen* g);




#endif // GEZEGEN_H
