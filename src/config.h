#ifndef CONFIG_H
#define CONFIG_H

#include <stdbool.h>
#include "rajz.h"

// C11 6.7.2.2 (enum), 6.7.2.1 (struct) - https://www.open-std.org/jtc1/sc22/wg14/www/docs/n1570.pdf
enum {
    MAX_STR = 128
};

typedef struct {
    SzinRGB hatter;
    SzinRGB panel;
    SzinRGB cim;
    SzinRGB szoveg;
    SzinRGB halvany;
    SzinRGB gomb;
    SzinRGB gomb_akt;
    SzinRGB keret;
    SzinRGB link;
    SzinRGB vilagos;
    SzinRGB sotet;
    SzinRGB tabla_ker;
    SzinRGB kijelolt;
    SzinRGB valaszt;
    SzinRGB matt;
    SzinRGB patt;
} Szinek;

typedef struct {
    float cim;
    float alcim;
    float kicsi;
    float gomb_w;
    float gomb_h;
    float kis_koz;
    float margo;
    float nagy_koz;
    float keret;
    float koord_koz;
    float kep_r;
    float panel_w;
    float fejlec_h;
} UiMeret;

typedef struct {
    int gyalog;
    int huszar;
    int futo;
    int bastya;
    int kiralyno;
    int kiraly;
    int vegtelen;
    int matt;
} AiPontok;

typedef struct {
    char cim[MAX_STR];
    int  szel;
    int  mag;
    int  teljes_kep;
    int  kor_db;

    char vs[MAX_STR];
    char fs[MAX_STR];
    char tex_babuk[MAX_STR];
    char tex_ikon[MAX_STR];
    char tex_kep[MAX_STR];

    char keszito[MAX_STR];
    char tantargy[MAX_STR];
    char oktato[MAX_STR];
    char github[MAX_STR];

    int   spr_osz;
    int   spr_sor;
    float babu_arany;

    AiPontok ai;
    Szinek   sz;
    UiMeret  ui;
} Config;

// C11 6.2.2 (extern) - https://www.open-std.org/jtc1/sc22/wg14/www/docs/n1570.pdf
extern Config cfg;

bool config_betolt(const char *ut);

#endif
