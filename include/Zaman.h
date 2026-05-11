#ifndef ZAMAN_H
#define ZAMAN_H

/**
 * Zaman: gün, ay, yıl, saat ve o gezegende bir günün kaç saat olduğuna dair yapı.
 */
typedef struct {
    int day, month, year;
    int hour, hoursPerDay;
} Zaman;

/** "DD.MM.YYYY" dizgesini parse edip saat=0 ile Zaman oluşturur */
Zaman   Zaman_parse(const char *s, int hoursPerDay);

/** Bir saat ileri taşır; ay-gün-yıl geçişlerini dikkate alır */
void    Zaman_advanceOneHour(Zaman *z);

int Zaman_compare(const Zaman* z1, const Zaman* z2);

#endif // ZAMAN_H
