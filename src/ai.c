#include "ai.h"
#include "config.h"

// C11 6.2.2, 6.2.4 (static belso allapot) - https://www.open-std.org/jtc1/sc22/wg14/www/docs/n1570.pdf
static AiSzint akt_szint = AI_KONNYU;

void ai_szint_beallit(AiSzint szint) {
    if (szint < AI_KONNYU) szint = AI_KONNYU;
    if (szint > AI_EROS)   szint = AI_EROS;
    akt_szint = szint;
}

AiSzint ai_szint(void) {
    return akt_szint;
}

static int babu_pont(BabuTipus t) {
    switch (t) {
        case GYALOG:   return cfg.ai.gyalog;
        case HUSZAR:   return cfg.ai.huszar;
        case FUTO:     return cfg.ai.futo;
        case BASTYA:   return cfg.ai.bastya;
        case KIRALYNO: return cfg.ai.kiralyno;
        case KIRALY:   return cfg.ai.kiraly;
        default:       return 0;
    }
}

static int ertekel(const Jatek *j, Szin ai_szin) {
    int pont = 0;

    for (int s = 0; s < MERET; s++) {
        for (int o = 0; o < MERET; o++) {
            Babu b = j->mezo[s][o];
            int p = babu_pont(b.tipus);
            if (b.szin == ai_szin) pont += p;
            else if (b.szin != NINCS_SZIN) pont -= p;
        }
    }
    return pont;
}

// C11 6.5.2.2 (rekurzio), 6.5.16.1 (struct ertekadas) - https://www.open-std.org/jtc1/sc22/wg14/www/docs/n1570.pdf
static int minimax(const Jatek *j, int melyseg, int alfa, int beta, Szin ai_szin) {
    if (melyseg == 0) return ertekel(j, ai_szin);

    bool max_kor = (j->kovetkezo == ai_szin);
    int legjobb  = max_kor ? -cfg.ai.vegtelen : cfg.ai.vegtelen;
    bool volt    = false;
    bool cel[MERET][MERET];

    for (int sr = 0; sr < MERET; sr++) {
        for (int so = 0; so < MERET; so++) {
            Babu b = j->mezo[sr][so];
            if (b.tipus == URES || b.szin != j->kovetkezo) continue;

            lepesek_keres(j, sr, so, cel);
            for (int cr = 0; cr < MERET; cr++) {
                for (int co = 0; co < MERET; co++) {
                    if (!cel[cr][co]) continue;

                    Jatek kov = *j;
                    lepes_gyors(&kov, sr, so, cr, co);

                    int pont = minimax(&kov, melyseg - 1, alfa, beta, ai_szin);
                    volt = true;

                    if (max_kor) {
                        if (pont > legjobb) legjobb = pont;
                        if (legjobb > alfa) alfa = legjobb;
                    } else {
                        if (pont < legjobb) legjobb = pont;
                        if (legjobb < beta) beta = legjobb;
                    }

                    if (beta <= alfa) return legjobb;
                }
            }
        }
    }

    if (!volt) {
        if (sakkban_e(j, j->kovetkezo)) {
            return max_kor ? (-cfg.ai.matt - melyseg) : (cfg.ai.matt + melyseg);
        }
        return 0;
    }

    return legjobb;
}

bool ai_valaszt(const Jatek *j, Szin szin,
                int *sr_ki, int *so_ki, int *cr_ki, int *co_ki) {
    Jatek alap = *j;
    alap.kovetkezo = szin;

    int legjobb = -cfg.ai.vegtelen;
    bool talalt = false;
    bool cel[MERET][MERET];
    int melyseg = (int)akt_szint - 1;

    for (int sr = 0; sr < MERET; sr++) {
        for (int so = 0; so < MERET; so++) {
            Babu b = alap.mezo[sr][so];
            if (b.tipus == URES || b.szin != szin) continue;

            lepesek_keres(&alap, sr, so, cel);
            for (int cr = 0; cr < MERET; cr++) {
                for (int co = 0; co < MERET; co++) {
                    if (!cel[cr][co]) continue;

                    Jatek kov = alap;
                    lepes_gyors(&kov, sr, so, cr, co);

                    int pont = minimax(&kov, melyseg, -cfg.ai.vegtelen, cfg.ai.vegtelen, szin);
                    if (!talalt || pont > legjobb) {
                        legjobb = pont;
                        *sr_ki  = sr;
                        *so_ki  = so;
                        *cr_ki  = cr;
                        *co_ki  = co;
                        talalt  = true;
                    }
                }
            }
        }
    }

    return talalt;
}
