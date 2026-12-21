/* ROM 0x005016: select a word from the four-entry table using bits 4..3 of A5+0x3160. */
#include "kk_auto.h"

int Kk_005016(const f3mem_t *m, f3regs_t *r)
{
    uint16_t value = rd16(m, r->a[5] + 0x3160u);                 /* 0x005016 */
    uint16_t index = (value >> 3) & 3u;                          /* 0x00501A..0x00501C */
    r->d[0] = set_word(r->d[0], index);
    wr16(m, r->a[5] + 0x13C2u, rd16(m, 0x00500Eu + 2u * index)); /* 0x005020 */
    r->a[7] += 4u;                                               /* 0x005026 rts */
    return 0;
}
