#include "BuzDeviGezegen.h"
Gezegen* BuzDeviGezegen_new(
    const char *ad, int saatSayisi, Zaman z
) {
    return Gezegen_new(ad, saatSayisi, z, 0.5);
}
