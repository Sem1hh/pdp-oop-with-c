#include "Kisi.h"
#include <stdlib.h>
#include <string.h>

Kisi* Kisi_new(const char *isim,double life,const char *shipName) {
    Kisi *k = malloc(sizeof *k);
    k->isim          = strdup(isim);
    k->remainingLife = life;
    k->shipName      = strdup(shipName);
    k->next          = NULL;
    return k;
}



int Kisi_isAlive(const Kisi *k) {
    return k->remainingLife > 0;
}

void Kisi_decreaseLife(Kisi *k) {
    k->remainingLife--;
    if (k->remainingLife < 0)
        k->remainingLife = 0;
}

void Kisi_decreaseLifeFractional(Kisi *k, double katsayi) {
    k->remainingLife -= katsayi;
    if (k->remainingLife <= 0)
        k->remainingLife = 0;
}
void Kisi_free(Kisi* k) {
    if (k) free(k);
}

