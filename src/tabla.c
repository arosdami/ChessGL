#include "tabla.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum {
    SOR_S_TISZT  = 0,
    SOR_S_GYALOG = 1,
    SOR_F_GYALOG = 6,
    SOR_F_TISZT  = 7
};

enum {
    OSZ_A = 0,
    OSZ_B = 1,
    OSZ_C = 2,
    OSZ_D = 3,
    OSZ_E = 4,
    OSZ_F = 5,
    OSZ_G = 6,
    OSZ_H = 7
};

enum {
    IRANY_F = -1,
    IRANY_S = 1,
    EGY     = 1,
    KETTO   = 2
};

static const Babu URES_B = {URES, NINCS_SZIN};

static Szin masik(Szin sz) {
    return (sz == FEHER) ? FEKETE : FEHER;
}

static bool benne(int s, int o) {
    return s >= 0 && s < MERET && o >= 0 && o < MERET;
}

static bool ures_e(const Jatek *j, int s, int o) {
    return j->mezo[s][o].tipus == URES;
}

static bool sajat_e(const Jatek *j, int s, int o, Szin sz) {
    return j->mezo[s][o].tipus != URES && j->mezo[s][o].szin == sz;
}

static bool ellenfel_e(const Jatek *j, int s, int o, Szin sz) {
    return j->mezo[s][o].tipus != URES && j->mezo[s][o].szin != sz;
}

// C11 6.2.2 (static forward deklaracio) - https://www.open-std.org/jtc1/sc22/wg14/www/docs/n1570.pdf
static bool tamadott_e(const Jatek *j, int cs, int co, Szin tamado);

// C11 6.5.2.5 (compound literal), 7.24.6.1 (memset), 7.21.6.5 (snprintf) - https://www.open-std.org/jtc1/sc22/wg14/www/docs/n1570.pdf
void tabla_init(Jatek *j) {
    static const BabuTipus TISZTEK[MERET] = {
        BASTYA, HUSZAR, FUTO, KIRALYNO, KIRALY, FUTO, HUSZAR, BASTYA
    };

    memset(j, 0, sizeof(*j));

    for (int o = 0; o < MERET; o++) {
        j->mezo[SOR_S_TISZT][o]  = (Babu){TISZTEK[o], FEKETE};
        j->mezo[SOR_S_GYALOG][o] = (Babu){GYALOG,     FEKETE};
        j->mezo[SOR_F_GYALOG][o] = (Babu){GYALOG,     FEHER};
        j->mezo[SOR_F_TISZT][o]  = (Babu){TISZTEK[o], FEHER};
    }

    j->kovetkezo = FEHER;
    j->kiv_sor   = NINCS;
    j->kiv_osz   = NINCS;
    j->van_kiv   = false;
    j->allapot   = ALL_FUT;
    j->ep_sor    = NINCS;
    j->ep_osz    = NINCS;
    snprintf(j->utolso, sizeof(j->utolso), "-");
}

// C11 7.22.6.1 (abs) - https://www.open-std.org/jtc1/sc22/wg14/www/docs/n1570.pdf
static bool gyalog_jo(const Jatek *j, int sr, int so, int cr, int co) {
    Babu b = j->mezo[sr][so];
    int irany = (b.szin == FEHER) ? IRANY_F : IRANY_S;
    int alap  = (b.szin == FEHER) ? SOR_F_GYALOG : SOR_S_GYALOG;
    int ds    = cr - sr;
    int dob   = co - so;

    if (dob == 0) {
        if (ds == irany && ures_e(j, cr, co)) return true;
        if (sr == alap && ds == KETTO * irany &&
            ures_e(j, sr + irany, so) && ures_e(j, cr, co)) {
            return true;
        }
        return false;
    }

    if (abs(dob) == EGY && ds == irany) {
        if (ellenfel_e(j, cr, co, b.szin)) return true;
        if (j->ep_sor == cr && j->ep_osz == co) return true;
    }
    return false;
}

static bool ut_szabad(const Jatek *j, int sr, int so, int cr, int co) {
    int ds  = (cr > sr) - (cr < sr);
    int dob = (co > so) - (co < so);
    int s = sr + ds;
    int o = so + dob;

    while (s != cr || o != co) {
        if (!ures_e(j, s, o)) return false;
        s += ds;
        o += dob;
    }
    return true;
}

static bool bastya_jo(const Jatek *j, int sr, int so, int cr, int co) {
    if (sr != cr && so != co) return false;
    return ut_szabad(j, sr, so, cr, co);
}

static bool futo_jo(const Jatek *j, int sr, int so, int cr, int co) {
    if (abs(cr - sr) != abs(co - so)) return false;
    return ut_szabad(j, sr, so, cr, co);
}

static bool huszar_jo(int sr, int so, int cr, int co) {
    int ds  = abs(cr - sr);
    int dob = abs(co - so);
    return (ds == KETTO && dob == EGY) || (ds == EGY && dob == KETTO);
}

static bool kiralyno_jo(const Jatek *j, int sr, int so, int cr, int co) {
    return bastya_jo(j, sr, so, cr, co) || futo_jo(j, sr, so, cr, co);
}

static bool sanc_jo(const Jatek *j, int sr, int so, int co, Szin sz) {
    bool k_mozg = (sz == FEHER) ? j->f_kiraly_mozg : j->s_kiraly_mozg;
    if (k_mozg || so != OSZ_E) return false;

    Szin tamado = masik(sz);
    if (tamadott_e(j, sr, so, tamado)) return false;

    if (co == OSZ_G) {
        bool b_mozg = (sz == FEHER) ? j->f_bastya_h : j->s_bastya_h;
        Babu sarok  = j->mezo[sr][OSZ_H];
        if (b_mozg || sarok.tipus != BASTYA || sarok.szin != sz) return false;
        if (!ures_e(j, sr, OSZ_F) || !ures_e(j, sr, OSZ_G)) return false;
        return !tamadott_e(j, sr, OSZ_F, tamado);
    }

    if (co == OSZ_C) {
        bool b_mozg = (sz == FEHER) ? j->f_bastya_a : j->s_bastya_a;
        Babu sarok  = j->mezo[sr][OSZ_A];
        if (b_mozg || sarok.tipus != BASTYA || sarok.szin != sz) return false;
        if (!ures_e(j, sr, OSZ_B) || !ures_e(j, sr, OSZ_C) || !ures_e(j, sr, OSZ_D)) {
            return false;
        }
        return !tamadott_e(j, sr, OSZ_D, tamado);
    }

    return false;
}

static bool kiraly_jo(const Jatek *j, int sr, int so, int cr, int co) {
    Babu b = j->mezo[sr][so];
    if (abs(cr - sr) <= EGY && abs(co - so) <= EGY && !(sr == cr && so == co)) {
        return !sajat_e(j, cr, co, b.szin);
    }
    if (sr == cr && abs(co - so) == KETTO) {
        return sanc_jo(j, sr, so, co, b.szin);
    }
    return false;
}

// C11 6.8.4.2 (switch) - https://www.open-std.org/jtc1/sc22/wg14/www/docs/n1570.pdf
static bool tamadott_e(const Jatek *j, int cs, int co, Szin tamado) {
    for (int s = 0; s < MERET; s++) {
        for (int o = 0; o < MERET; o++) {
            Babu b = j->mezo[s][o];
            if (b.tipus == URES || b.szin != tamado) continue;

            int ds  = cs - s;
            int dob = co - o;
            bool ok = false;

            switch (b.tipus) {
                case GYALOG: {
                    int irany = (b.szin == FEHER) ? IRANY_F : IRANY_S;
                    ok = (abs(dob) == EGY && ds == irany);
                    break;
                }
                case BASTYA:   ok = bastya_jo(j, s, o, cs, co); break;
                case HUSZAR:   ok = huszar_jo(s, o, cs, co);    break;
                case FUTO:     ok = futo_jo(j, s, o, cs, co);   break;
                case KIRALYNO: ok = kiralyno_jo(j, s, o, cs, co); break;
                case KIRALY:   ok = (abs(ds) <= EGY && abs(dob) <= EGY && (ds || dob)); break;
                default:       break;
            }
            if (ok) return true;
        }
    }
    return false;
}

static bool kiraly_hely(const Jatek *j, Szin sz, int *ks, int *ko) {
    for (int s = 0; s < MERET; s++) {
        for (int o = 0; o < MERET; o++) {
            if (j->mezo[s][o].tipus == KIRALY && j->mezo[s][o].szin == sz) {
                *ks = s;
                *ko = o;
                return true;
            }
        }
    }
    return false;
}

bool sakkban_e(const Jatek *j, Szin szin) {
    int ks = 0, ko = 0;
    if (!kiraly_hely(j, szin, &ks, &ko)) return false;
    return tamadott_e(j, ks, ko, masik(szin));
}

void lepes_gyors(Jatek *j, int sr, int so, int cr, int co) {
    Babu b = j->mezo[sr][so];

    if (b.tipus == GYALOG && abs(co - so) == EGY && ures_e(j, cr, co)) {
        j->mezo[sr][co] = URES_B;
    }

    if (b.tipus == KIRALY && abs(co - so) == KETTO) {
        if (co == OSZ_G) {
            j->mezo[sr][OSZ_F] = j->mezo[sr][OSZ_H];
            j->mezo[sr][OSZ_H] = URES_B;
        } else if (co == OSZ_C) {
            j->mezo[sr][OSZ_D] = j->mezo[sr][OSZ_A];
            j->mezo[sr][OSZ_A] = URES_B;
        }
    }

    if (b.tipus == GYALOG && (cr == SOR_S_TISZT || cr == SOR_F_TISZT)) {
        b.tipus = KIRALYNO;
    }

    if (b.tipus == KIRALY) {
        if (b.szin == FEHER) j->f_kiraly_mozg = true;
        else                 j->s_kiraly_mozg = true;
    }
    if (b.tipus == BASTYA) {
        if (b.szin == FEHER && so == OSZ_A)  j->f_bastya_a = true;
        if (b.szin == FEHER && so == OSZ_H)  j->f_bastya_h = true;
        if (b.szin == FEKETE && so == OSZ_A) j->s_bastya_a = true;
        if (b.szin == FEKETE && so == OSZ_H) j->s_bastya_h = true;
    }

    j->mezo[cr][co] = b;
    j->mezo[sr][so] = URES_B;

    j->ep_sor = NINCS;
    j->ep_osz = NINCS;
    if (b.tipus == GYALOG && abs(cr - sr) == KETTO) {
        int irany = (b.szin == FEHER) ? IRANY_F : IRANY_S;
        j->ep_sor = sr + irany;
        j->ep_osz = so;
    }

    j->kovetkezo = masik(j->kovetkezo);
}

bool lepes_jo(const Jatek *j, int sr, int so, int cr, int co) {
    if (!benne(sr, so) || !benne(cr, co)) return false;
    if (sr == cr && so == co) return false;

    Babu b = j->mezo[sr][so];
    if (b.tipus == URES || b.szin != j->kovetkezo) return false;
    if (sajat_e(j, cr, co, b.szin)) return false;

    bool ok = false;
    switch (b.tipus) {
        case GYALOG:   ok = gyalog_jo(j, sr, so, cr, co);   break;
        case BASTYA:   ok = bastya_jo(j, sr, so, cr, co);   break;
        case HUSZAR:   ok = huszar_jo(sr, so, cr, co);      break;
        case FUTO:     ok = futo_jo(j, sr, so, cr, co);     break;
        case KIRALYNO: ok = kiralyno_jo(j, sr, so, cr, co); break;
        case KIRALY:   ok = kiraly_jo(j, sr, so, cr, co);   break;
        default:       break;
    }
    if (!ok) return false;

    Jatek proba = *j;
    lepes_gyors(&proba, sr, so, cr, co);
    return !sakkban_e(&proba, b.szin);
}

static char babu_betu(BabuTipus t) {
    switch (t) {
        case GYALOG:   return ' ';
        case BASTYA:   return 'B';
        case HUSZAR:   return 'H';
        case FUTO:     return 'F';
        case KIRALYNO: return 'Q';
        case KIRALY:   return 'K';
        default:       return '?';
    }
}

// C11 7.21.6.5 (snprintf) - https://www.open-std.org/jtc1/sc22/wg14/www/docs/n1570.pdf
bool lepes_lep(Jatek *j, int sr, int so, int cr, int co) {
    if (!lepes_jo(j, sr, so, cr, co)) return false;

    Babu b = j->mezo[sr][so];
    bool ep   = (b.tipus == GYALOG && abs(co - so) == EGY && ures_e(j, cr, co));
    bool sanc = (b.tipus == KIRALY && abs(co - so) == KETTO);

    lepes_gyors(j, sr, so, cr, co);

    static const char OSZLOPOK[] = "abcdefgh";
    char sz_jel = (b.szin == FEHER) ? 'F' : 'S';
    char extra  = ' ';
    if (ep) extra = 'e';
    else if (sanc) extra = (co == OSZ_G) ? 'r' : 'l';

    snprintf(j->utolso, sizeof(j->utolso), "%c%c%c%c-%c%c%c",
             sz_jel, babu_betu(b.tipus),
             OSZLOPOK[so], (char)('8' - sr),
             OSZLOPOK[co], (char)('8' - cr),
             extra);

    if (!van_lepes(j, j->kovetkezo)) {
        j->allapot = sakkban_e(j, j->kovetkezo) ? ALL_MATT : ALL_PATT;
    }

    j->van_kiv = false;
    j->kiv_sor = NINCS;
    j->kiv_osz = NINCS;
    return true;
}

void lepesek_keres(const Jatek *j, int sor, int osz, bool cel[MERET][MERET]) {
    memset(cel, 0, sizeof(bool) * MERET * MERET);

    if (!benne(sor, osz)) return;
    if (j->mezo[sor][osz].szin != j->kovetkezo) return;

    for (int s = 0; s < MERET; s++) {
        for (int o = 0; o < MERET; o++) {
            if (lepes_jo(j, sor, osz, s, o)) {
                cel[s][o] = true;
            }
        }
    }
}

bool van_lepes(const Jatek *j, Szin szin) {
    Jatek p = *j;
    p.kovetkezo = szin;

    for (int s = 0; s < MERET; s++) {
        for (int o = 0; o < MERET; o++) {
            Babu b = p.mezo[s][o];
            if (b.tipus == URES || b.szin != szin) continue;

            for (int cs = 0; cs < MERET; cs++) {
                for (int co = 0; co < MERET; co++) {
                    if (lepes_jo(&p, s, o, cs, co)) return true;
                }
            }
        }
    }
    return false;
}
