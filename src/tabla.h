#ifndef TABLA_H
#define TABLA_H

#include <stdbool.h>

enum {
    MERET     = 8,
    NINCS     = -1,
    LEPES_MAX = 32
};

// C11 6.7.2.2 (enum), 6.7.8 (typedef), 7.18 (stdbool) - https://www.open-std.org/jtc1/sc22/wg14/www/docs/n1570.pdf
typedef enum {
    URES = 0,
    GYALOG,
    BASTYA,
    HUSZAR,
    FUTO,
    KIRALYNO,
    KIRALY
} BabuTipus;

typedef enum {
    NINCS_SZIN = 0,
    FEHER,
    FEKETE
} Szin;

typedef enum {
    ALL_FUT = 0,
    ALL_MATT,
    ALL_PATT
} Eredmeny;

typedef struct {
    BabuTipus tipus;
    Szin      szin;
} Babu;

// C11 6.7.2.1 (struct), 6.7.6.2 (2D tomb) - https://www.open-std.org/jtc1/sc22/wg14/www/docs/n1570.pdf
typedef struct {
    Babu     mezo[MERET][MERET];
    Szin     kovetkezo;
    int      kiv_sor;
    int      kiv_osz;
    bool     van_kiv;
    Eredmeny allapot;
    char     utolso[LEPES_MAX];

    bool f_kiraly_mozg;
    bool s_kiraly_mozg;
    bool f_bastya_a;
    bool f_bastya_h;
    bool s_bastya_a;
    bool s_bastya_h;

    int ep_sor;
    int ep_osz;
} Jatek;

void tabla_init(Jatek *j);
bool lepes_jo(const Jatek *j, int sr, int so, int cr, int co);
bool lepes_lep(Jatek *j, int sr, int so, int cr, int co);
void lepes_gyors(Jatek *j, int sr, int so, int cr, int co);
void lepesek_keres(const Jatek *j, int sor, int osz, bool cel[MERET][MERET]);
bool van_lepes(const Jatek *j, Szin szin);
bool sakkban_e(const Jatek *j, Szin szin);

#endif
