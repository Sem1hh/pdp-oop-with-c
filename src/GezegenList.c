#include "GezegenList.h"
#include <stdlib.h>
#include <string.h>

GezegenList *GezegenList_new(void) {
    GezegenList *l = malloc(sizeof *l);
    l->head = NULL;
    return l;
}

void GezegenList_add(GezegenList *l, Gezegen *g) {
    GezegenNode *n = malloc(sizeof *n);
    n->gezegen = g;
    n->next    = NULL;
    if (!l->head) {
        l->head = n;
    } else {
        GezegenNode *t = l->head;
        while (t->next) t = t->next;
        t->next = n;
    }
}

Gezegen *GezegenList_find(GezegenList *l, const char *name) {
    for (GezegenNode *n = l->head; n; n = n->next) {
        if (strcmp(n->gezegen->ad, name) == 0) {
            return n->gezegen;
        }
    }
    return NULL;
}

int GezegenList_anyActive(GezegenList *l) {
    for (GezegenNode *n = l->head; n; n = n->next) {
        // örneğin aktif kontrolü destroyed flag’ine göre:
        // if (!n->gezegen->destroyed) return 1;
        // Ama Gezegen struct’ınızda bir destroyed yoksa hep 1 dön:
        return 1;
    }
    return 0;
}


void GezegenList_free(GezegenList* gl) {
    if (!gl) return;
    GezegenNode* n = gl->head;
    while (n) {
        GezegenNode* next = n->next;
        Gezegen_free(n->gezegen);
        free(n);
        n = next;
    }
    free(gl);
}