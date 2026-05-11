#ifndef GEZEGENLIST_H
#define GEZEGENLIST_H

#include "Gezegen.h"

/**
 * Tek yönlü bağlı liste düğümü
 */
typedef struct GezegenNode {
    Gezegen          *gezegen;
    struct GezegenNode *next;
} GezegenNode;

/**
 * Başlığı tutan liste yapısı
 */
typedef struct {
    GezegenNode *head;
} GezegenList;

/** Yeni boş liste oluşturur */
GezegenList *GezegenList_new(void);
/** Sonuna ekler */
void         GezegenList_add(GezegenList *l, Gezegen *g);
/** Adına göre arama yapar, bulursa pointer döner, yoksa NULL */
Gezegen    *GezegenList_find(GezegenList *l, const char *name);
/** Tüm listede, henüz varışa gelmemiş veya `destroyed==0` gezegen kalmış mı? */
int          GezegenList_anyActive(GezegenList *l);

void GezegenList_free( GezegenList* gl);


#endif // GEZEGENLIST_H
