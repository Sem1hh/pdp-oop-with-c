#include "Zaman.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

static int daysInMonth(int m,int y) {
    switch(m) {
      case  1: case  3: case  5: case  7:
      case  8: case 10: case 12: return 31;
      case  4: case  6: case  9: case 11: return 30;
      case  2:
        if ((y%400)==0 || ((y%4)==0 && (y%100)!=0)) return 29;
        return 28;
      default: return 30;
    }
}

Zaman Zaman_parse(const char *s,int hpd) {
    int d,mo,y;
    sscanf(s, "%d.%d.%d", &d, &mo, &y);
    Zaman z = { d, mo, y, 0, hpd };
    return z;
}

void Zaman_advanceOneHour(Zaman *z) {
    z->hour++;
    if (z->hour >= z->hoursPerDay) {
        z->hour = 0;
        z->day++;
        if (z->day > daysInMonth(z->month, z->year)) {
            z->day = 1;
            z->month++;
            if (z->month > 12) {
                z->month = 1;
                z->year++;
            }
        }
    }
}

// -1: z1 < z2, 0: eşit, 1: z1 > z2
int Zaman_compare(const Zaman* z1, const Zaman* z2) {
    if (z1->year < z2->year) return -1;
    if (z1->year > z2->year) return 1;
    if (z1->month < z2->month) return -1;
    if (z1->month > z2->month) return 1;
    if (z1->day < z2->day) return -1;
    if (z1->day > z2->day) return 1;
    if (z1->hour < z2->hour) return -1;
    if (z1->hour > z2->hour) return 1;
    return 0;
}


