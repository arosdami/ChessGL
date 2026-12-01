#ifndef MENU_H
#define MENU_H

#include <stdbool.h>
#include "ai.h"

// C11 6.7.2.2 (allapotgep enum) - https://www.open-std.org/jtc1/sc22/wg14/www/docs/n1570.pdf
typedef enum {
    KEP_MENU = 0,
    KEP_JATEK,
    KEP_NEVJEGY,
    KEP_KILEP,
    KEP_AI
} Kepernyo;

typedef enum {
    MOD_2P = 0,
    MOD_AI
} JatekMod;

typedef enum {
    GOMB_NINCS = -1,
    GOMB_FOLYTAT = 0,
    GOMB_UJ,
    GOMB_AI,
    GOMB_NEVJEGY,
    GOMB_KILEP
} MenuGomb;

void     menu_init(void);
Kepernyo menu_akt(void);
void     menu_valt(Kepernyo k);

void     menu_mod_beallit(JatekMod m);
JatekMod menu_mod(void);

void menu_kep_beallit(unsigned int tex);

void     menu_fo_rajzol(bool folytathato);
MenuGomb menu_fo_katt(bool katt, bool folytathato);

void menu_ai_rajzol(void);
bool menu_ai_katt(bool katt, AiSzint *szint);

void menu_nevjegy_rajzol(void);
void menu_kilep_rajzol(void);

#endif
