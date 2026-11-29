/* ROM 0x006DDE: fill the 29 words at 0x61C000 with a 0x80 stride with the
 * constant 0x0201 (D1 built as 1 -> <<8 -> doubled -> low byte = 1). */
#include "ea_auto.h"

int Ea_006DDE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0], d1 = r->d[1], a0 = r->a[0];
    uint16_t count, v;

    push_long(m, r, a0);                           /* 0x006DDE movem.l d0-d1/a0,-(a7) */
    push_long(m, r, d1);
    push_long(m, r, d0);

    a0 = 0x0061C000u;                              /* 0x006DE2 lea.l $61C000.l,a0 */
    d0 = 0x0000001Cu;                              /* 0x006DE8 moveq #$1c,d0 */
    d1 = set_word(d1, 0x0001u);                    /* 0x006DEA move.w #$1,d1 */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 << 8)); /* 0x006DEE lsl.w #$8,d1 */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 + (uint16_t)d1)); /* 0x006DF0 add.w d1,d1 */
    d1 = set_word(d1, (uint16_t)(((uint16_t)d1 & 0xFF00u) | 0x0001u)); /* 0x006DF2 move.b #$1,d1 */

    count = (uint16_t)d0;
    v = (uint16_t)d1;
    for (;;) {                                     /* 0x006DF6 move.w d1,(a0) */
        wr16(m, a0, v);
        a0 += 0x80u;                               /* 0x006DF8 lea.l $80(a0),a0 */
        count--;                                   /* 0x006DFC dbra d0,$6df6 */
        if (count == 0xFFFFu)
            break;
    }
    d0 = set_word(d0, count);

    r->d[0] = rd32(m, sp - 12u);                   /* 0x006E00 movem.l (a7)+,d0-d1/a0 */
    r->d[1] = rd32(m, sp - 8u);
    r->a[0] = rd32(m, sp - 4u);
    r->a[7] = sp + 4u;                             /* rts */
    return 0;
}
