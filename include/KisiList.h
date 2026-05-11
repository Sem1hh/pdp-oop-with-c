#ifndef KISILIST_H
#define KISILIST_H

#include "Kisi.h"

/**
 * Bağlı liste olarak KisiList:
 * head → Kisi → Kisi → NULL
 */
typedef struct {
    Kisi *head;
} KisiList;

/** Boş liste oluşturur */
KisiList*  KisiList_new(void);

/** Sonuna ekler */
void       KisiList_add(KisiList *l, Kisi *k);

/** allKisiler’den shipName’e göre filtreler, yeni liste döner */
KisiList*  KisiList_filterByShip(KisiList *all, const char *shipName);

/** Ömrü bitenleri çıkarır */
void       KisiList_removeDead(KisiList *l);

/** l2’yi l1’e ekler */
void       KisiList_concat(KisiList *l1, KisiList *l2);

/** l2’deki elemanları l1’den çıkarır */
void       KisiList_removeList(KisiList *l1, KisiList *l2);

void KisiList_free( KisiList* kl);


#endif // KISILIST_H

