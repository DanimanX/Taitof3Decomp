/* ROM 0x0EE940: read the character-RAM word at
 *   0x61C000 + 2*(A6+0xE) + (((A6+0xC) + A5[-0x78A2]) & 0x3F) * 0x80
 * and store it (zero-extended long) at A6-8. D1 is untouched, D0 = the word. */
#include "bb_auto.h"

#define LO(x) ((uint16_t)(x))

int Bb_0EE940(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0, d0, d1;
    uint32_t sa = r->a[5];

    wr16(m, r->a[7] - 2u, (uint16_t)r->d[1]);             /* 0x0EE940 move.w d1,-(a7) */
    d1 = r->d[1]; d0 = r->d[0];
    d1 = set_word(d1, (uint16_t)rd16(m, r->a[6] + 0x0Cu)); /* 0x0EE942 move.w $c(a6),d1 */
    d0 = set_word(d0, (uint16_t)rd16(m, r->a[6] + 0x0Eu)); /* 0x0EE946 move.w $e(a6),d0 */
    d0 = set_word(d0, (uint16_t)(LO(d0) + rd16(m, sa - 0x78A4u))); /* 0x0EE94A add.w */
    d1 = set_word(d1, (uint16_t)(LO(d1) + rd16(m, sa - 0x78A2u))); /* 0x0EE94E add.w */

    a0 = 0x61C000u;                                        /* 0x0EE952 lea.l */
    a0 = (a0 + (uint32_t)(int32_t)(int16_t)rd16(m, r->a[6] + 0x0Eu)) & 0xFFFFFFFFu; /* 0x0EE958 */
    a0 = (a0 + (uint32_t)(int32_t)(int16_t)rd16(m, r->a[6] + 0x0Eu)) & 0xFFFFFFFFu; /* 0x0EE95C */

    wr16(m, r->a[7] - 4u, (uint16_t)LO(d0));               /* 0x0EE960 move.w d0,-(a7) */
    wr16(m, r->a[7] - 6u, (uint16_t)rd16(m, r->a[6] + 0x0Cu)); /* 0x0EE962 */
    d0 = set_word(0u, (uint16_t)rd16(m, r->a[7] - 6u));    /* 0x0EE966 move.w (a7)+,d0 */
    d0 = set_word(d0, (uint16_t)(LO(d0) & 0x3Fu));         /* 0x0EE968 andi.w #$3f */
    d0 = set_word(d0, (uint16_t)(LO(d0) << 7));            /* 0x0EE96C lsl.w #$7 */
    a0 = (a0 + (uint32_t)(int32_t)(int16_t)LO(d0)) & 0xFFFFFFFFu; /* 0x0EE96E adda.w */
    d0 = 0u;                                               /* 0x0EE970 / 0x0EE972 clr.l d0 */
    d0 = (uint32_t)rd16(m, a0);                            /* 0x0EE974 move.w (a0),d0 */
    wr32(m, r->a[6] - 8u, d0);                             /* 0x0EE976 move.l d0,-$8(a6) */

    r->d[1] = set_word(r->d[1], (uint16_t)rd16(m, r->a[7] - 2u)); /* 0x0EE97A move.w (a7)+,d1 */
    r->d[0] = d0;
    r->a[0] = a0;
    r->a[7] += 4u;                                         /* 0x0EE97C rts */
    return 0;
}
