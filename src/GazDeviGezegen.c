#include "GazDeviGezegen.h"
Gezegen* GazDeviGezegen_new(
    const char *ad, int saatSayisi, Zaman z
) {
    return Gezegen_new(ad, saatSayisi, z, 0.1);
}
