#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include "ai.h"
#include "babu.h"
#include "config.h"
#include "jatek_rajz.h"
#include "menu.h"
#include "rajz.h"
#include "tabla.h"

static const char *const CFG_UT = "resources/config.cfg";

// C11 6.2.4 (static nullazott allapot) - https://www.open-std.org/jtc1/sc22/wg14/www/docs/n1570.pdf
typedef struct {
    Jatek jatek;
    bool  kijelolt[MERET][MERET];
    bool  eger_elozo;
    bool  folytathato;
    bool  uj_jatek;
    bool  easter_egg;
} App;

static App app;

static bool kattintott_e(void) {
    bool most = rajz_gomb(GLFW_MOUSE_BUTTON_LEFT);
    bool katt = most && !app.eger_elozo;
    app.eger_elozo = most;
    return katt;
}

static void jatek_reset(void) {
    tabla_init(&app.jatek);
    memset(app.kijelolt, 0, sizeof(app.kijelolt));
}

static void jatek_katt(bool katt) {
    Jatek *j = &app.jatek;
    if (!katt || j->allapot != ALL_FUT) return;
    if (menu_mod() == MOD_AI && j->kovetkezo == FEKETE) return;

    Teglalap bal, jf, ja;
    jatek_panelek(&bal, &jf, &ja);

    float tx = 0, ty = 0, mezo = 0;
    jatek_tabla_hely(&bal, &tx, &ty, &mezo);

    int o = (int)((rajz_eger_x() - tx) / mezo);
    int s = (int)((rajz_eger_y() - ty) / mezo);
    if (s < 0 || s >= MERET || o < 0 || o >= MERET) return;

    if (!j->van_kiv) {
        Babu b = j->mezo[s][o];
        if (b.tipus != URES && b.szin == j->kovetkezo) {
            j->van_kiv = true;
            j->kiv_sor = s;
            j->kiv_osz = o;
        }
        return;
    }

    if (s == j->kiv_sor && o == j->kiv_osz) {
        j->van_kiv = false;
        return;
    }

    if (lepes_lep(j, j->kiv_sor, j->kiv_osz, s, o)) return;

    Babu b = j->mezo[s][o];
    if (b.tipus != URES && b.szin == j->kovetkezo) {
        j->kiv_sor = s;
        j->kiv_osz = o;
    }
}

static void ai_lep(void) {
    int sr = 0, so = 0, cr = 0, co = 0;
    if (!ai_valaszt(&app.jatek, FEKETE, &sr, &so, &cr, &co)) return;
    lepes_lep(&app.jatek, sr, so, cr, co);
}

// C11 6.3.2.2 (void cast nem hasznalt parameterhez) - https://www.open-std.org/jtc1/sc22/wg14/www/docs/n1570.pdf
static void meret_cb(GLFWwindow *w, int szel, int mag) {
    (void)w;
    rajz_meret(szel, mag);
}

static void billentyu_cb(GLFWwindow *w, int key, int sc, int act, int mod) {
    (void)sc;
    (void)mod;
    if (act != GLFW_PRESS) return;

    Kepernyo k = menu_akt();
    if (key == GLFW_KEY_ESCAPE) {
        if (k == KEP_JATEK || k == KEP_NEVJEGY || k == KEP_AI) {
            menu_valt(KEP_MENU);
        } else if (k == KEP_MENU) {
            glfwSetWindowShouldClose(w, GLFW_TRUE);
        }
    } else if (key == GLFW_KEY_F11) {
        rajz_teljes_kep(!rajz_teljes_e());
    } else if (key == GLFW_KEY_R && k == KEP_JATEK) {
        app.uj_jatek = true;
    } else if (key == GLFW_KEY_E) {
        app.easter_egg = !app.easter_egg;
    }
}

static void menu_frissit(bool katt) {
    menu_fo_rajzol(app.folytathato);

    switch (menu_fo_katt(katt, app.folytathato)) {
        case GOMB_FOLYTAT:
            menu_valt(KEP_JATEK);
            break;
        case GOMB_UJ:
            jatek_reset();
            menu_mod_beallit(MOD_2P);
            app.folytathato = true;
            menu_valt(KEP_JATEK);
            break;
        case GOMB_AI:
            menu_valt(KEP_AI);
            break;
        case GOMB_NEVJEGY:
            menu_valt(KEP_NEVJEGY);
            break;
        case GOMB_KILEP:
            menu_valt(KEP_KILEP);
            break;
        case GOMB_NINCS:
        default:
            break;
    }
}

static void ai_menu_frissit(bool katt) {
    menu_ai_rajzol();

    AiSzint sz = AI_KONNYU;
    if (menu_ai_katt(katt, &sz)) {
        ai_szint_beallit(sz);
        jatek_reset();
        menu_mod_beallit(MOD_AI);
        app.folytathato = true;
        menu_valt(KEP_JATEK);
    }
}

static void jatek_frissit(bool katt) {
    if (app.uj_jatek) {
        jatek_reset();
        app.uj_jatek = false;
    }

    memset(app.kijelolt, 0, sizeof(app.kijelolt));
    if (app.jatek.van_kiv) {
        lepesek_keres(&app.jatek, app.jatek.kiv_sor, app.jatek.kiv_osz, app.kijelolt);
    }

    jatek_rajzol(&app.jatek, app.kijelolt, app.easter_egg);
    jatek_katt(katt);

    if (menu_mod() == MOD_AI &&
        app.jatek.kovetkezo == FEKETE &&
        app.jatek.allapot == ALL_FUT) {
        ai_lep();
    }
}

// C11 5.1.2.2.1 (main), 7.22 (EXIT_SUCCESS / EXIT_FAILURE) - https://www.open-std.org/jtc1/sc22/wg14/www/docs/n1570.pdf
int main(void) {
    if (!config_betolt(CFG_UT)) return EXIT_FAILURE;

    if (!rajz_init()) {
        fprintf(stderr, "Nem sikerult inicializalni az ablakot.\n");
        return EXIT_FAILURE;
    }

    GLFWwindow *ablak = glfwGetCurrentContext();
    glfwSetWindowSizeCallback(ablak, meret_cb);
    glfwSetKeyCallback(ablak, billentyu_cb);

    if (cfg.teljes_kep) rajz_teljes_kep(true);

    menu_init();
    babu_tex_beallit(rajz_tex_betolt(cfg.tex_babuk));
    menu_kep_beallit(rajz_tex_betolt(cfg.tex_kep));

    jatek_reset();

    while (!rajz_bezarva()) {
        bool katt = kattintott_e();

        switch (menu_akt()) {
            case KEP_MENU:    menu_frissit(katt);    break;
            case KEP_AI:      ai_menu_frissit(katt); break;
            case KEP_JATEK:   jatek_frissit(katt);   break;
            case KEP_NEVJEGY: menu_nevjegy_rajzol(); break;
            case KEP_KILEP:
                menu_kilep_rajzol();
                if (glfwGetKey(ablak, GLFW_KEY_I) == GLFW_PRESS) {
                    glfwSetWindowShouldClose(ablak, GLFW_TRUE);
                }
                if (glfwGetKey(ablak, GLFW_KEY_N) == GLFW_PRESS) {
                    menu_valt(KEP_MENU);
                }
                break;
        }

        rajz_frissit();
    }

    rajz_bezar();
    return EXIT_SUCCESS;
}
