/* ROM 0x00DBC2: tail-branch to the insert-coin / press-start HUD update. */
#include "bb_auto.h"

int Bb_00DBC2(const f3mem_t *m, f3regs_t *r)
{
    return Bb_00DBDA(m, r);                    /* 0x00DBC2 bra.b */
}
