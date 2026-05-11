#ifndef GAZDEVIGEZEGEN_H
#define GAZDEVIGEZEGEN_H

#include "Gezegen.h"

/** Gaz devi gezegen katsayısı = 0.1 */
Gezegen* GazDeviGezegen_new(
    const char *ad,
    int         saatSayisi,
    Zaman       baslangicZaman
);

#endif // GAZDEVIGEZEGEN_H
