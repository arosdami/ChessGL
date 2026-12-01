#include "menu.h"

#include <stddef.h>
#include "config.h"
#include "rajz.h"

typedef struct {
    const char *szoveg;
    Teglalap    doboz;
} Gomb;

// C11 6.7.3 (const tomb), 6.5.3.4 (sizeof), 6.7.9 (designated init) - https://www.open-std.org/jtc1/sc22/wg14/www/docs/n1570.pdf
static const char *const AI_SZOVEGEK[] = {
    "Konnyu",
    "Normal",
    "Eros"
};

enum {
    AI_DB = (int)(sizeof(AI_SZOVEGEK) / sizeof(AI_SZOVEGEK[0]))
};

static Gomb fo_gombok[] = {
    {.szoveg = "Folytatas"},
    {.szoveg = "Uj jatek"},
    {.szoveg = "AiChess"},
    {.szoveg = "Nevjegy"},
    {.szoveg = "Kilepes"}
};

enum {
    FO_DB = (int)(sizeof(fo_gombok) / sizeof(fo_gombok[0]))
};

static Kepernyo     akt_kep = KEP_MENU;
static JatekMod     akt_mod = MOD_2P;
static unsigned int kep_tex = 0;

void menu_init(void) {
    akt_kep = KEP_MENU;
    akt_mod = MOD_2P;
}

Kepernyo menu_akt(void) {
    return akt_kep;
}

void menu_valt(Kepernyo k) {
    akt_kep = k;
}

void menu_mod_beallit(JatekMod m) {
    akt_mod = m;
}

JatekMod menu_mod(void) {
    return akt_mod;
}

void menu_kep_beallit(unsigned int tex) {
    kep_tex = tex;
}

static bool benne_e(double px, double py, Teglalap t) {
    return px >= t.x && px <= t.x + t.w && py >= t.y && py <= t.y + t.h;
}

static void gomb_rajzol(Teglalap t, const char *szoveg, bool aktiv) {
    const Szinek *sz = &cfg.sz;
    const UiMeret *u = &cfg.ui;

    bool folotte = benne_e(rajz_eger_x(), rajz_eger_y(), t);
    bool kiemelt = aktiv && folotte;

    rajz_negyzet(t.x, t.y, t.w, t.h, kiemelt ? sz->gomb_akt : sz->gomb);
    rajz_negyzet(t.x, t.y, t.w, u->keret, kiemelt ? sz->keret : sz->halvany);

    float w  = rajz_szoveg_w(szoveg, u->alcim);
    float tx = t.x + rajz_kozep(t.w, w);
    float ty = t.y + rajz_kozep(t.h, u->alcim);

    SzinRGB szin = aktiv ? (folotte ? sz->cim : sz->szoveg) : sz->halvany;
    rajz_szoveg(szoveg, tx, ty, u->alcim, szin);
}

static float fo_magassag(void) {
    const UiMeret *u = &cfg.ui;
    float fej    = u->cim + u->margo + u->alcim + u->nagy_koz;
    float gombok = (float)FO_DB * u->gomb_h + (float)(FO_DB - 1) * u->margo;
    return fej + gombok;
}

void menu_fo_rajzol(bool folytathato) {
    const Szinek *sz = &cfg.sz;
    const UiMeret *u = &cfg.ui;

    float szel = (float)rajz_szel();
    float mag  = (float)rajz_mag();
    rajz_torol(sz->hatter);

    float y = rajz_kozep(mag, fo_magassag());
    if (y < u->margo) y = u->margo;

    rajz_szoveg_kozep("ChessGL", y, u->cim, sz->cim);
    y += u->cim + u->margo;

    rajz_szoveg_kozep("by arosdami", y, u->alcim, sz->halvany);
    y += u->alcim + u->nagy_koz;

    float x = rajz_kozep(szel, u->gomb_w);
    for (int i = 0; i < FO_DB; i++) {
        Teglalap t = {x, y, u->gomb_w, u->gomb_h};
        fo_gombok[i].doboz = t;

        bool aktiv = (i != GOMB_FOLYTAT) || folytathato;
        gomb_rajzol(t, fo_gombok[i].szoveg, aktiv);
        y += u->gomb_h + u->margo;
    }

    rajz_szoveg_kozep("F11 = teljes kepernyo     ESC = vissza",
                      mag - u->margo - u->kicsi, u->kicsi, sz->halvany);
}

MenuGomb menu_fo_katt(bool katt, bool folytathato) {
    if (!katt) return GOMB_NINCS;

    double mx = rajz_eger_x();
    double my = rajz_eger_y();
    for (int i = 0; i < FO_DB; i++) {
        if (!benne_e(mx, my, fo_gombok[i].doboz)) continue;
        if (i == GOMB_FOLYTAT && !folytathato) return GOMB_NINCS;
        return (MenuGomb)i;
    }
    return GOMB_NINCS;
}

static float ai_kezdo_y(void) {
    const UiMeret *u = &cfg.ui;
    float mag = u->cim + u->nagy_koz +
                (float)AI_DB * u->gomb_h + (float)(AI_DB - 1) * u->margo;
    return rajz_kozep((float)rajz_mag(), mag);
}

void menu_ai_rajzol(void) {
    const Szinek *sz = &cfg.sz;
    const UiMeret *u = &cfg.ui;
    rajz_torol(sz->hatter);

    float y = ai_kezdo_y();
    rajz_szoveg_kozep("AI EROSSEG", y, u->cim, sz->cim);
    y += u->cim + u->nagy_koz;

    float x = rajz_kozep((float)rajz_szel(), u->gomb_w);
    for (int i = 0; i < AI_DB; i++) {
        Teglalap t = {x, y, u->gomb_w, u->gomb_h};
        gomb_rajzol(t, AI_SZOVEGEK[i], true);
        y += u->gomb_h + u->margo;
    }

    rajz_szoveg_kozep("ESC = vissza a fomenube",
                      (float)rajz_mag() - u->margo - u->kicsi,
                      u->kicsi, sz->halvany);
}

bool menu_ai_katt(bool katt, AiSzint *szint) {
    if (!katt) return false;

    const UiMeret *u = &cfg.ui;
    double mx = rajz_eger_x();
    double my = rajz_eger_y();
    float x = rajz_kozep((float)rajz_szel(), u->gomb_w);
    float y = ai_kezdo_y() + u->cim + u->nagy_koz;

    for (int i = 0; i < AI_DB; i++) {
        Teglalap t = {x, y, u->gomb_w, u->gomb_h};
        if (benne_e(mx, my, t)) {
            *szint = (AiSzint)(AI_KONNYU + i);
            return true;
        }
        y += u->gomb_h + u->margo;
    }
    return false;
}

static float nevjegy_mag(int db) {
    const UiMeret *u = &cfg.ui;
    float atmero  = u->kep_r + u->kep_r;
    float egy_sor = u->kicsi + u->kis_koz + u->alcim + u->margo;
    return atmero + u->nagy_koz + u->cim + u->nagy_koz + (float)db * egy_sor;
}

// C11 6.7.2.1 (lokalis struct), 6.5.3.4 (sizeof) - https://www.open-std.org/jtc1/sc22/wg14/www/docs/n1570.pdf
void menu_nevjegy_rajzol(void) {
    typedef struct {
        const char *cimke;
        const char *ertek;
        bool        link;
    } Sor;

    const Sor sorok[] = {
        {"Keszitette:", cfg.keszito,  false},
        {"Tantargy:",   cfg.tantargy, false},
        {"Oktato:",     cfg.oktato,   false},
        {"GitHub:",     cfg.github,   true}
    };
    const int db = (int)(sizeof(sorok) / sizeof(sorok[0]));

    const Szinek *sz = &cfg.sz;
    const UiMeret *u = &cfg.ui;

    float kozep_x = rajz_fele((float)rajz_szel());
    float mag     = (float)rajz_mag();
    float atmero  = u->kep_r + u->kep_r;
    rajz_torol(sz->hatter);

    float y = rajz_kozep(mag, nevjegy_mag(db));
    if (y < u->margo) y = u->margo;

    if (kep_tex != 0) {
        rajz_tex_kor(kep_tex, kozep_x, y + u->kep_r, u->kep_r);
    } else {
        rajz_kor(kozep_x, y + u->kep_r, u->kep_r, sz->link);
    }
    y += atmero + u->nagy_koz;

    rajz_szoveg_kozep("NEVJEGY", y, u->cim, sz->cim);
    y += u->cim + u->nagy_koz;

    for (int i = 0; i < db; i++) {
        SzinRGB szin = sorok[i].link ? sz->link : sz->szoveg;
        rajz_szoveg_kozep(sorok[i].cimke, y, u->kicsi, sz->halvany);
        y += u->kicsi + u->kis_koz;
        rajz_szoveg_kozep(sorok[i].ertek, y, u->alcim, szin);
        y += u->alcim + u->margo;
    }

    rajz_szoveg_kozep("Nyomj ESC-et a visszalepeshez!",
                      mag - u->margo - u->kicsi, u->kicsi, sz->halvany);
}

void menu_kilep_rajzol(void) {
    const Szinek *sz = &cfg.sz;
    const UiMeret *u = &cfg.ui;
    float ky = rajz_fele((float)rajz_mag());

    rajz_torol(sz->hatter);
    rajz_szoveg_kozep("Biztosan kilepsz?", ky - u->cim, u->cim, sz->cim);
    rajz_szoveg_kozep("I = igen        N = nem", ky + u->margo, u->alcim, sz->halvany);
}
