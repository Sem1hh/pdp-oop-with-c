#ifndef BUZDEVIGEZEGEN_H
#define BUZDEVIGEZEGEN_H

#include "Gezegen.h"

/** Buz devi gezegen katsayısı = 0.5 */
Gezegen* BuzDeviGezegen_new(
    const char *ad,
    int         saatSayisi,
    Zaman       baslangicZaman
);

#endif // BUZDEVIGEZEGEN_H
