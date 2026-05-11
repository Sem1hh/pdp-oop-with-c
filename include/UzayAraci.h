#ifndef UZAYARACI_H
#define UZAYARACI_H

#include "Zaman.h"
#include "KisiList.h"

/**
 * UzayAraci: kalkış/varış zamanları, mesafe, yolcular, durum flag’leri
 */
typedef struct UzayAraci {
    char      *ad;
    char      *fromPlanet;
    char      *toPlanet;
    Zaman      departureDate;
    Zaman      arrivalDate;
    int        remainingHours;
    KisiList  *arrivedPassengers;
    int        departed;
    int        arrived;
    int        destroyed;
    int        arrivalProcessed;
    KisiList  *passengerList;
    struct UzayAraci *next;
} UzayAraci;

/** Oluşturucu */
UzayAraci* UzayAraci_new(
    const char *ad,
    const char *from,
    const char *to,
    Zaman       departureDate,
    int         distanceHours
);

/** Transit aşamasında ilerleme + ömür kontrolü */
void       UzayAraci_travelOneHour(UzayAraci *u);
void UzayAraci_free( UzayAraci* u);



#endif // UZAYARACI_H
