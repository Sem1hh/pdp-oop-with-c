#ifndef CUCEGEZEGEN_H
#define CUCEGEZEGEN_H

#include "Gezegen.h"

/** Cüce gezegen katsayısı = 0.01 */
Gezegen* CuceGezegen_new(
    const char *ad,
    int         saatSayisi,
    Zaman       baslangicZaman
);

#endif // CUCEGEZEGEN_H
