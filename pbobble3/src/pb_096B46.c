/* ROM 0x096B46: update player facing direction at A5+0x3086 from input byte table at 0x080880. */
#include "pb_auto.h"

int Pb_096B46(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = 0x080880u;                        /* 0x096B46 lea.l $80880.l, a0 */
    uint32_t d0;
    uint32_t d1;

    d0 = rd8(m, a5 + 0x308Au);                      /* 0x096B4C..0x096B4E */
    d0 = (d0 & 0xFFFFFF00u) | rd8(m, rd32(m, a0 + (uint32_t)((int32_t)(int16_t)d0 * 4))); /* 0x096B52 */
    d1 = set_word(r->d[1], rd16(m, a5 + 0x3086u));  /* 0x096B56 */
    if ((d0 & (1u << 3)) != 0u)                     /* 0x096B5A..0x096B5E btst.b #$3, d0 ; beq.b */
        d1 = 1u;                                    /* 0x096B60 moveq #$1, d1 */
    if ((d0 & (1u << 2)) != 0u)                     /* 0x096B62..0x096B66 btst.b #$2, d0 ; beq.b */
        d1 = 0u;                                    /* 0x096B68 moveq #$0, d1 */
    d1 = set_word(d1, (uint16_t)(d1 & 1u));         /* 0x096B6A andi.w #$1, d1 */
    wr16(m, a5 + 0x3086u, (uint16_t)d1);            /* 0x096B6E move.w d1, $3086(a5) */

    r->a[0] = a0;
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[7] += 4u;                                  /* 0x096B72 rts */
    return 0;
}
