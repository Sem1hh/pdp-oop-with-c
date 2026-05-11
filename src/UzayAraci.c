#include "UzayAraci.h"
#include <stdlib.h>
#include <string.h>

UzayAraci* UzayAraci_new(
    const char *ad,
    const char *from,
    const char *to,
    Zaman       departureDate,
    int         distanceHours
) {
    UzayAraci *u = malloc(sizeof *u);
    u->ad             = strdup(ad);
    u->fromPlanet     = strdup(from);
    u->toPlanet       = strdup(to);
    u->departureDate  = departureDate;
    u->arrivalDate    = departureDate; // placeholder
    u->remainingHours = distanceHours;
    u->departed       = 0;
    u->arrived        = 0;
    u->destroyed      = 0;
    u->arrivalProcessed = 0;
    u->arrivedPassengers = NULL;
    u->passengerList  = NULL;
    u->next           = NULL;
    return u;
}

void UzayAraci_travelOneHour(UzayAraci *u) {
    if (!u->departed || u->destroyed || u->arrived) return;
    u->remainingHours--;
    KisiList_removeDead(u->passengerList);
    if (!u->passengerList || !u->passengerList->head) {
        u->destroyed = 1;
        u->arrived = 1; // Kritik: Yolda yolcusu tükenen araç hem arrived hem destroyed olmalı
        return;
    }
    if (u->remainingHours <= 0) {
        u->arrived = 1;
    }
}

void UzayAraci_free(UzayAraci* u) {
    if (!u) return;
    if (u->passengerList) KisiList_free(u->passengerList);
    if (u->arrivedPassengers) KisiList_free(u->arrivedPassengers);
    free(u);
}

