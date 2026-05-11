#include "Simulasyon.h"
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    system("chcp 65001");

    // Dosya yolları önce bulunduğu dizinde, yoksa bir üst dizinde aranacak
    const char *kisiDosya = "Kisiler.txt";
    const char *aracDosya = "Araclar.txt";
    const char *gezegenDosya = "Gezegenler.txt";

    FILE *f = fopen(kisiDosya, "r");
    if (!f) kisiDosya = "../Kisiler.txt";
    else fclose(f);

    f = fopen(aracDosya, "r");
    if (!f) aracDosya = "../Araclar.txt";
    else fclose(f);

    f = fopen(gezegenDosya, "r");
    if (!f) gezegenDosya = "../Gezegenler.txt";
    else fclose(f);

    Simulasyon_run(
        kisiDosya,
        aracDosya,
        gezegenDosya
    );

    return 0;
}
