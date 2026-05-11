#ifndef KISI_H
#define KISI_H

typedef struct Kisi {
    char *isim;
    double   remainingLife;
    char *shipName;
    struct Kisi *next;
    double yaslanmaBirikeni;
} Kisi;

Kisi*   Kisi_new(const char *isim, double life, const char *shipName);
void    Kisi_decreaseLife(Kisi *k);
void    Kisi_decreaseLifeFractional(Kisi *k, double katsayi);
int     Kisi_isAlive(const Kisi *k);
void Kisi_free( Kisi* k);

#endif // KISI_H
