#ifndef DOSYAOKUMA_H
#define DOSYAOKUMA_H

#include "GezegenList.h"
#include "UzayAraciList.h"
#include "KisiList.h"

KisiList*       DosyaOkuma_readKisiler(const char *path);
GezegenList*    DosyaOkuma_readGezegenler(const char *path);
UzayAraciList*  DosyaOkuma_readAraclar(
                    const char *path,
                    KisiList   *allKisiler,
                    GezegenList *gezegenler
                );

#endif // DOSYAOKUMA_H
