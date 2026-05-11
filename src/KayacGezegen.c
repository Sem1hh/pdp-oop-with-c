#include "KayacGezegen.h"
Gezegen* KayacGezegen_new(
    const char *ad, int saatSayisi, Zaman z
) {
    return Gezegen_new(ad, saatSayisi, z, 1.0);
}
