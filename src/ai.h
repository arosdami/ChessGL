#ifndef AI_H
#define AI_H

#include <stdbool.h>
#include "tabla.h"

// C11 6.7.2.2 (enum), 6.7.6.3 (void param) - https://www.open-std.org/jtc1/sc22/wg14/www/docs/n1570.pdf
typedef enum {
    AI_KONNYU = 1,
    AI_NORMAL = 2,
    AI_EROS   = 3
} AiSzint;

void    ai_szint_beallit(AiSzint szint);
AiSzint ai_szint(void);

bool ai_valaszt(const Jatek *j, Szin szin,
                int *sr_ki, int *so_ki, int *cr_ki, int *co_ki);

#endif
