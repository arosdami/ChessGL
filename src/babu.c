#include "babu.h"
#include "config.h"
#include "rajz.h"

// C11 6.7.2.2 (sprite index enum), 6.5.4 (float cast) - https://www.open-std.org/jtc1/sc22/wg14/www/docs/n1570.pdf
enum {
    UV_EGY       = 1,
    SPR_FEHER    = 0,
    SPR_FEKETE   = 1,
    SPR_KIRALYNO = 0,
    SPR_KIRALY   = 1,
    SPR_FUTO     = 2,
    SPR_HUSZAR   = 3,
    SPR_BASTYA   = 4,
    SPR_GYALOG   = 5
};

static unsigned int babu_tex = 0;

void babu_tex_beallit(unsigned int tex) {
    babu_tex = tex;
}

static bool babu_cella(Babu b, int *sor, int *osz) {
    *sor = (b.szin == FEHER) ? SPR_FEHER : SPR_FEKETE;

    switch (b.tipus) {
        case KIRALYNO: *osz = SPR_KIRALYNO; return true;
        case KIRALY:   *osz = SPR_KIRALY;   return true;
        case FUTO:     *osz = SPR_FUTO;     return true;
        case HUSZAR:   *osz = SPR_HUSZAR;   return true;
        case BASTYA:   *osz = SPR_BASTYA;   return true;
        case GYALOG:   *osz = SPR_GYALOG;   return true;
        default:       return false;
    }
}

void babu_rajzol(Babu b, float x, float y, float mezo) {
    int sor = 0, osz = 0;
    if (!babu_cella(b, &sor, &osz)) return;

    float belso = mezo * cfg.babu_arany;

    if (babu_tex == 0) {
        SzinRGB sz = (b.szin == FEHER) ? cfg.sz.szoveg : cfg.sz.hatter;
        rajz_kor(x + rajz_fele(mezo), y + rajz_fele(mezo), rajz_fele(belso), sz);
        return;
    }

    float cw = (float)UV_EGY / (float)cfg.spr_osz;
    float ch = (float)UV_EGY / (float)cfg.spr_sor;
    float u0 = (float)osz * cw;
    float v0 = (float)sor * ch;
    float eltol = rajz_kozep(mezo, belso);

    rajz_tex(babu_tex, x + eltol, y + eltol, belso, belso, u0, v0, u0 + cw, v0 + ch);
}
