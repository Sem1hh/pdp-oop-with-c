#ifndef KAYACGEZEGEN_H
#define KAYACGEZEGEN_H

#include "Gezegen.h"

/** Kayaç gezegen katsayısı = 1.0 */
Gezegen* KayacGezegen_new(
    const char *ad,
    int         saatSayisi,
    Zaman       baslangicZaman
);

#endif // KAYACGEZEGEN_H
