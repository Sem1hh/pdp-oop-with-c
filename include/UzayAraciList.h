#ifndef UZAYARACILIST_H
#define UZAYARACILIST_H

#include "UzayAraci.h"

/** Bağlı liste düğümü */
typedef struct UzayAraciNode {
    UzayAraci            *gemi;
    struct UzayAraciNode *next;
} UzayAraciNode;

/** Başlığı tutan liste */
typedef struct {
    UzayAraciNode *head;
} UzayAraciList;

/** Yeni liste */
UzayAraciList *UzayAraciList_new(void);
/** Ekleme */
void           UzayAraciList_add(UzayAraciList *l, UzayAraci *u);
/** Henüz tamamlanmamış, imha veya varış olmayan var mı? */
int            UzayAraciList_anyActive(UzayAraciList *l);

void UzayAraciList_free( UzayAraciList* ul);


#endif // UZAYARACILIST_H
