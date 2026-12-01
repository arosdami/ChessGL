#include "jatek_rajz.h"

#include "ai.h"
#include "babu.h"
#include "config.h"
#include "menu.h"

// C11 6.5.2.5 (compound literal), 6.7.9 (designated init) - https://www.open-std.org/jtc1/sc22/wg14/www/docs/n1570.pdf
void jatek_panelek(Teglalap *bal, Teglalap *jf, Teglalap *ja) {
    const UiMeret *u = &cfg.ui;
    float szel = (float)rajz_szel();
    float mag  = (float)rajz_mag();

    float also   = u->kicsi + u->nagy_koz;
    float jobb_w = u->panel_w;
    float bal_w  = szel - u->nagy_koz - u->margo - jobb_w;

    *bal = (Teglalap){
        .x = u->margo,
        .y = u->margo,
        .w = bal_w,
        .h = mag - u->nagy_koz - also
    };

    float jx = u->margo + bal_w + u->margo;
    *jf = (Teglalap){
        .x = jx,
        .y = u->margo,
        .w = jobb_w,
        .h = u->fejlec_h
    };

    *ja = (Teglalap){
        .x = jx,
        .y = u->margo + u->fejlec_h + u->margo,
        .w = jobb_w,
        .h = mag - u->nagy_koz - u->margo - u->fejlec_h - also
    };
}

void jatek_tabla_hely(const Teglalap *panel, float *tx, float *ty, float *mezo) {
    const UiMeret *u = &cfg.ui;
    float belso = u->margo + u->kicsi;
    float oldal = (panel->w < panel->h) ? panel->w : panel->h;
    oldal -= belso + belso;

    *mezo = oldal / (float)MERET;
    *tx   = panel->x + rajz_kozep(panel->w, oldal);
    *ty   = panel->y + rajz_kozep(panel->h, oldal);
}

static void tabla_rajzol(const Jatek *j, bool kijelolt[MERET][MERET], const Teglalap *bal) {
    const Szinek *sz = &cfg.sz;
    const UiMeret *u = &cfg.ui;

    rajz_negyzet(bal->x, bal->y, bal->w, bal->h, sz->panel);

    float tx = 0, ty = 0, mezo = 0;
    jatek_tabla_hely(bal, &tx, &ty, &mezo);
    float tm  = mezo * (float)MERET;
    float ker = tm + u->keret + u->keret;

    rajz_negyzet(tx - u->keret, ty - u->keret, ker, ker, sz->tabla_ker);

    for (int s = 0; s < MERET; s++) {
        for (int o = 0; o < MERET; o++) {
            float x = tx + (float)o * mezo;
            float y = ty + (float)s * mezo;

            bool vilagos = ((s + o) % 2) == 0;
            SzinRGB szin = vilagos ? sz->vilagos : sz->sotet;
            if (kijelolt[s][o]) szin = sz->kijelolt;
            if (j->van_kiv && j->kiv_sor == s && j->kiv_osz == o) szin = sz->valaszt;

            rajz_negyzet(x, y, mezo, mezo, szin);

            Babu b = j->mezo[s][o];
            if (b.tipus != URES) babu_rajzol(b, x, y, mezo);
        }
    }

    // C11 6.7.3 (const string tomb) - https://www.open-std.org/jtc1/sc22/wg14/www/docs/n1570.pdf
    static const char *const OSZ[MERET] = {"a","b","c","d","e","f","g","h"};
    static const char *const SOR[MERET] = {"8","7","6","5","4","3","2","1"};

    float betu = u->kicsi;
    for (int o = 0; o < MERET; o++) {
        float w = rajz_szoveg_w(OSZ[o], betu);
        rajz_szoveg(OSZ[o], tx + (float)o * mezo + rajz_kozep(mezo, w),
                    ty + tm + u->koord_koz, betu, sz->halvany);
    }
    for (int s = 0; s < MERET; s++) {
        rajz_szoveg(SOR[s], tx - betu - u->koord_koz,
                    ty + (float)s * mezo + rajz_kozep(mezo, betu), betu, sz->halvany);
    }
}

static void fejlec_rajzol(const Teglalap *jf) {
    const Szinek *sz = &cfg.sz;
    const UiMeret *u = &cfg.ui;

    rajz_negyzet(jf->x, jf->y, jf->w, jf->h, sz->gomb);
    rajz_negyzet(jf->x, jf->y, jf->w, u->keret, sz->halvany);

    float mag = u->alcim + u->margo + u->kicsi + u->margo + u->kicsi;
    float y   = jf->y + rajz_kozep(jf->h, mag);

    float cw = rajz_szoveg_w("ChessGL", u->alcim);
    rajz_szoveg("ChessGL", jf->x + rajz_kozep(jf->w, cw), y, u->alcim, sz->cim);
    y += u->alcim + u->margo;

    float aw = rajz_szoveg_w("by arosdami", u->kicsi);
    rajz_szoveg("by arosdami", jf->x + rajz_kozep(jf->w, aw), y, u->kicsi, sz->link);
    y += u->kicsi + u->margo;

    float kw = rajz_szoveg_w("OpenGL 3.3 Core", u->kicsi);
    rajz_szoveg("OpenGL 3.3 Core", jf->x + rajz_kozep(jf->w, kw), y, u->kicsi, sz->halvany);
}

static const char *ai_felirat(AiSzint sz) {
    switch (sz) {
        case AI_KONNYU: return "AI: konnyu";
        case AI_NORMAL: return "AI: normal";
        case AI_EROS:   return "AI: eros";
        default:        return "AI: -";
    }
}

static void info_rajzol(const Jatek *j, const Teglalap *ja, bool easter_egg) {
    const Szinek *sz = &cfg.sz;
    const UiMeret *u = &cfg.ui;

    rajz_negyzet(ja->x, ja->y, ja->w, ja->h, sz->panel);
    rajz_negyzet(ja->x, ja->y, ja->w, u->keret, sz->keret);

    float px = ja->x + u->margo;
    float py = ja->y + u->margo;

    const char *mod = (menu_mod() == MOD_AI) ? "Mod: Gep ellen (AI)" : "Mod: 2 jatekos";
    rajz_szoveg(mod, px, py, u->kicsi, sz->halvany);
    py += u->kicsi + u->margo;

    if (menu_mod() == MOD_AI) {
        rajz_szoveg(ai_felirat(ai_szint()), px, py, u->kicsi, sz->halvany);
        py += u->kicsi + u->margo;
    }

    rajz_szoveg("Kovetkezo:", px, py, u->kicsi, sz->halvany);
    py += u->kicsi + u->kis_koz;

    const char *ki = (j->kovetkezo == FEHER) ? "Vilagos" : "Sotet";
    SzinRGB ki_sz  = (j->kovetkezo == FEHER) ? sz->szoveg : sz->halvany;
    rajz_szoveg(ki, px, py, u->alcim, ki_sz);
    py += u->alcim + u->margo;

    rajz_szoveg("Utolso lepes:", px, py, u->kicsi, sz->halvany);
    py += u->kicsi + u->kis_koz;
    rajz_szoveg(j->utolso, px, py, u->alcim, sz->szoveg);
    py += u->alcim + u->nagy_koz;

    if (j->allapot == ALL_MATT) {
        rajz_szoveg("MATT!", px, py, u->alcim, sz->matt);
        py += u->alcim + u->margo;
    } else if (j->allapot == ALL_PATT) {
        rajz_szoveg("PATT!", px, py, u->alcim, sz->patt);
        py += u->alcim + u->margo;
    }

    if (easter_egg) {
        rajz_szoveg("Easter Egg :)", px, py, u->kicsi, sz->link);
    }
}

void jatek_rajzol(const Jatek *j, bool kijelolt[MERET][MERET], bool easter_egg) {
    const Szinek *sz = &cfg.sz;
    const UiMeret *u = &cfg.ui;

    rajz_torol(sz->hatter);

    Teglalap bal, jf, ja;
    jatek_panelek(&bal, &jf, &ja);

    tabla_rajzol(j, kijelolt, &bal);
    fejlec_rajzol(&jf);
    info_rajzol(j, &ja, easter_egg);

    rajz_szoveg_kozep("R  UJ JATEK        ESC  FOMENU        F11  TELJES KEPERNYO",
                      (float)rajz_mag() - u->margo - u->kicsi, u->kicsi, sz->halvany);
}
