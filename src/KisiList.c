#include "KisiList.h"
#include <stdlib.h>
#include <string.h>

KisiList* KisiList_new(void) {
    KisiList *l = malloc(sizeof *l);
    l->head = NULL;
    return l;
}

void KisiList_add(KisiList *l, Kisi *k) {
    k->next = NULL;
    if (!l->head) l->head = k;
    else {
        Kisi *t = l->head;
        while (t->next) t = t->next;
        t->next = k;
    }
}

KisiList* KisiList_filterByShip(KisiList *all, const char *shipName) {
    KisiList *out = KisiList_new();
    for (Kisi *p = all->head; p; p = p->next) {
        if (strcmp(p->shipName, shipName)==0) {
            KisiList_add(out, Kisi_new(p->isim, p->remainingLife, p->shipName));
        }
    }
    return out;
}

void KisiList_removeDead(KisiList *l) {
    Kisi **pp = &l->head;
    while (*pp) {
        if (!Kisi_isAlive(*pp)) {
            Kisi *rem = *pp;
            *pp = rem->next;
            free(rem->isim);
            free(rem->shipName);
            free(rem);
        } else pp = &(*pp)->next;
    }
}

void KisiList_concat(KisiList *l1, KisiList *l2) {
    if (!l1->head) { l1->head = l2->head; return; }
    Kisi *t = l1->head;
    while (t->next) t = t->next;
    t->next = l2->head;
}

void KisiList_removeList(KisiList *l1, KisiList *l2) {
    for (Kisi *p2 = l2->head; p2; p2 = p2->next) {
        Kisi **pp = &l1->head;
        while (*pp) {
            Kisi *p1 = *pp;
            // SADECE isim karşılaştırması!
            if (strcmp(p1->isim, p2->isim) == 0) {
                Kisi *rem = *pp;
                *pp = rem->next;
                free(rem->isim);
                free(rem->shipName);
                free(rem);
                break;
            }
            pp = &(*pp)->next;
        }
    }
}

void KisiList_free(KisiList* kl) {
    if (!kl) return;
    Kisi* p = kl->head;
    while (p) {
        Kisi* next = p->next;
        Kisi_free(p);
        p = next;
    }
    free(kl);
}





