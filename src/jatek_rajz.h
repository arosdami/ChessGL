#ifndef JATEK_RAJZ_H
#define JATEK_RAJZ_H

#include <stdbool.h>
#include "rajz.h"
#include "tabla.h"

// C11 6.7.3 (const pointer) - https://www.open-std.org/jtc1/sc22/wg14/www/docs/n1570.pdf
void jatek_panelek(Teglalap *bal, Teglalap *jf, Teglalap *ja);
void jatek_tabla_hely(const Teglalap *panel, float *tx, float *ty, float *mezo);
void jatek_rajzol(const Jatek *j, bool kijelolt[MERET][MERET], bool easter_egg);

#endif
