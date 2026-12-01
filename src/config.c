#include "config.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum {
    MAX_SOR = 256
};

Config cfg;

// C11 7.4p1, 7.4.1.10 (isspace unsigned char), 7.24.6.3 (strlen) - https://www.open-std.org/jtc1/sc22/wg14/www/docs/n1570.pdf
static char *trim(char *s) {
    while (*s && isspace((unsigned char)*s)) s++;
    size_t n = strlen(s);
    while (n > 0 && isspace((unsigned char)s[n - 1])) {
        s[--n] = '\0';
    }
    return s;
}

// C11 7.21.6.7 (sscanf), 7.21.6.5 (snprintf) - https://www.open-std.org/jtc1/sc22/wg14/www/docs/n1570.pdf
static void szin_olvas(const char *val, SzinRGB *cel) {
    sscanf(val, "%f %f %f", &cel->r, &cel->g, &cel->b);
}

static void str_masol(const char *val, char cel[MAX_STR]) {
    snprintf(cel, MAX_STR, "%s", val);
}

// C11 7.24.4.2 (strcmp), 7.22.1.2 (atoi), 7.22.1.3 (strtof) - https://www.open-std.org/jtc1/sc22/wg14/www/docs/n1570.pdf
static void ertek_beallit(const char *k, const char *v) {
    if (strcmp(k, "cim") == 0)             str_masol(v, cfg.cim);
    else if (strcmp(k, "szel") == 0)       cfg.szel = atoi(v);
    else if (strcmp(k, "mag") == 0)        cfg.mag = atoi(v);
    else if (strcmp(k, "teljes_kep") == 0) cfg.teljes_kep = atoi(v);
    else if (strcmp(k, "kor_db") == 0)     cfg.kor_db = atoi(v);

    else if (strcmp(k, "vs") == 0)        str_masol(v, cfg.vs);
    else if (strcmp(k, "fs") == 0)        str_masol(v, cfg.fs);
    else if (strcmp(k, "tex_babuk") == 0) str_masol(v, cfg.tex_babuk);
    else if (strcmp(k, "tex_ikon") == 0)  str_masol(v, cfg.tex_ikon);
    else if (strcmp(k, "tex_kep") == 0)   str_masol(v, cfg.tex_kep);

    else if (strcmp(k, "keszito") == 0)  str_masol(v, cfg.keszito);
    else if (strcmp(k, "tantargy") == 0) str_masol(v, cfg.tantargy);
    else if (strcmp(k, "oktato") == 0)   str_masol(v, cfg.oktato);
    else if (strcmp(k, "github") == 0)   str_masol(v, cfg.github);

    else if (strcmp(k, "spr_osz") == 0)    cfg.spr_osz = atoi(v);
    else if (strcmp(k, "spr_sor") == 0)    cfg.spr_sor = atoi(v);
    else if (strcmp(k, "babu_arany") == 0) cfg.babu_arany = strtof(v, NULL);

    else if (strcmp(k, "ai_gyalog") == 0)   cfg.ai.gyalog = atoi(v);
    else if (strcmp(k, "ai_huszar") == 0)   cfg.ai.huszar = atoi(v);
    else if (strcmp(k, "ai_futo") == 0)     cfg.ai.futo = atoi(v);
    else if (strcmp(k, "ai_bastya") == 0)   cfg.ai.bastya = atoi(v);
    else if (strcmp(k, "ai_kiralyno") == 0) cfg.ai.kiralyno = atoi(v);
    else if (strcmp(k, "ai_kiraly") == 0)   cfg.ai.kiraly = atoi(v);
    else if (strcmp(k, "ai_vegtelen") == 0) cfg.ai.vegtelen = atoi(v);
    else if (strcmp(k, "ai_matt") == 0)     cfg.ai.matt = atoi(v);

    else if (strcmp(k, "sz_hatter") == 0)    szin_olvas(v, &cfg.sz.hatter);
    else if (strcmp(k, "sz_panel") == 0)     szin_olvas(v, &cfg.sz.panel);
    else if (strcmp(k, "sz_cim") == 0)       szin_olvas(v, &cfg.sz.cim);
    else if (strcmp(k, "sz_szoveg") == 0)    szin_olvas(v, &cfg.sz.szoveg);
    else if (strcmp(k, "sz_halvany") == 0)   szin_olvas(v, &cfg.sz.halvany);
    else if (strcmp(k, "sz_gomb") == 0)      szin_olvas(v, &cfg.sz.gomb);
    else if (strcmp(k, "sz_gomb_akt") == 0)  szin_olvas(v, &cfg.sz.gomb_akt);
    else if (strcmp(k, "sz_keret") == 0)     szin_olvas(v, &cfg.sz.keret);
    else if (strcmp(k, "sz_link") == 0)      szin_olvas(v, &cfg.sz.link);
    else if (strcmp(k, "sz_vilagos") == 0)   szin_olvas(v, &cfg.sz.vilagos);
    else if (strcmp(k, "sz_sotet") == 0)     szin_olvas(v, &cfg.sz.sotet);
    else if (strcmp(k, "sz_tabla_ker") == 0) szin_olvas(v, &cfg.sz.tabla_ker);
    else if (strcmp(k, "sz_kijelolt") == 0)  szin_olvas(v, &cfg.sz.kijelolt);
    else if (strcmp(k, "sz_valaszt") == 0)   szin_olvas(v, &cfg.sz.valaszt);
    else if (strcmp(k, "sz_matt") == 0)      szin_olvas(v, &cfg.sz.matt);
    else if (strcmp(k, "sz_patt") == 0)      szin_olvas(v, &cfg.sz.patt);

    else if (strcmp(k, "ui_cim") == 0)       cfg.ui.cim = strtof(v, NULL);
    else if (strcmp(k, "ui_alcim") == 0)     cfg.ui.alcim = strtof(v, NULL);
    else if (strcmp(k, "ui_kicsi") == 0)     cfg.ui.kicsi = strtof(v, NULL);
    else if (strcmp(k, "ui_gomb_w") == 0)    cfg.ui.gomb_w = strtof(v, NULL);
    else if (strcmp(k, "ui_gomb_h") == 0)    cfg.ui.gomb_h = strtof(v, NULL);
    else if (strcmp(k, "ui_kis_koz") == 0)   cfg.ui.kis_koz = strtof(v, NULL);
    else if (strcmp(k, "ui_margo") == 0)     cfg.ui.margo = strtof(v, NULL);
    else if (strcmp(k, "ui_nagy_koz") == 0)  cfg.ui.nagy_koz = strtof(v, NULL);
    else if (strcmp(k, "ui_keret") == 0)     cfg.ui.keret = strtof(v, NULL);
    else if (strcmp(k, "ui_koord_koz") == 0) cfg.ui.koord_koz = strtof(v, NULL);
    else if (strcmp(k, "ui_kep_r") == 0)     cfg.ui.kep_r = strtof(v, NULL);
    else if (strcmp(k, "ui_panel_w") == 0)   cfg.ui.panel_w = strtof(v, NULL);
    else if (strcmp(k, "ui_fejlec_h") == 0)  cfg.ui.fejlec_h = strtof(v, NULL);
}

// C11 7.21.5.3 (fopen), 7.21.7.2 (fgets), 7.24.5.2 (strchr), 7.24.6.1 (memset) - https://www.open-std.org/jtc1/sc22/wg14/www/docs/n1570.pdf
bool config_betolt(const char *ut) {
    FILE *f = fopen(ut, "r");
    if (!f) {
        fprintf(stderr, "Nem sikerult megnyitni: %s\n", ut);
        return false;
    }

    memset(&cfg, 0, sizeof(cfg));

    char sor[MAX_SOR];
    while (fgets(sor, sizeof(sor), f)) {
        char *s = trim(sor);
        if (*s == '\0' || *s == '#') continue;

        char *eq = strchr(s, '=');
        if (!eq) continue;

        *eq = '\0';
        ertek_beallit(trim(s), trim(eq + 1));
    }

    fclose(f);
    return true;
}
