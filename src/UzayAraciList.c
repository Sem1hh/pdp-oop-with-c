#include "UzayAraciList.h"
#include <stdlib.h>




UzayAraciList *UzayAraciList_new(void) {
    UzayAraciList *l = malloc(sizeof *l);
    l->head = NULL;
    return l;
}

void UzayAraciList_add(UzayAraciList *l, UzayAraci *u) {
    UzayAraciNode *n = malloc(sizeof *n);
    n->gemi = u;
    n->next = NULL;
    if (!l->head) {
        l->head = n;
    } else {
        UzayAraciNode *t = l->head;
        while (t->next) t = t->next;
        t->next = n;
    }
}

int UzayAraciList_anyActive(UzayAraciList *l) {
    for (UzayAraciNode *n = l->head; n; n = n->next) {
        UzayAraci *u = n->gemi;
        if (!u->destroyed && !u->arrived) {
            return 1;
        }
    }
    return 0;
}

void UzayAraciList_free(UzayAraciList* ul) {
    if (!ul) return;
    UzayAraciNode* n = ul->head;
    while (n) {
        UzayAraciNode* next = n->next;
        UzayAraci_free(n->gemi);
        free(n);
        n = next;
    }
    free(ul);
}