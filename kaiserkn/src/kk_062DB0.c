/* ROM 0x062DB0: injected counter step, dispatch to delay or main loop. */
#include "kk_auto.h"

int Kk_062DB0(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->d[2] = set_word(r->d[2], (uint16_t)(r->d[2] + 1u)); /* 0x062DB0 */
    if ((uint16_t)r->d[2] == 3) r->pc = 0x00062DC6u; /* 0x062DB2..0x062DB6 */
    else if ((uint16_t)r->d[2] == 5) r->pc = 0x00062DD4u; /* 0x062DBA..0x062DBE */
    else r->pc = 0x000629A4u; /* 0x062DC2 */
    return 0;
}
