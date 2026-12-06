/* ROM 0x0CD6EA: refresh the four corner positions of the object at A4 from its
 * 0x44(A4) descriptor: the long at descriptor+8 (offset by the word at A4+0x0C
 * in both halves) goes to A4+0x24, descriptor+0x0C (offset by A4+0x10) to
 * A4+0x2C, descriptor+0x10 (offset by A4+0x0C) to A4+0x34 and descriptor+0x14
 * (offset by A4+0x10) to A4+0x3C. Only a zero descriptor+8 entry skips the offset. */
#include "ea_auto.h"

/* add.w d,low ; swap ; add.w d,high-half ; swap -- both 16-bit halves of the
 * long grow by the same word. */
static uint32_t shift_both(uint32_t v, uint16_t d)
{
    return ((v + 0x00010000u * (uint32_t)d) & 0xFFFF0000u)   /* high half */
           | (((v & 0x0000FFFFu) + d) & 0x0000FFFFu);        /* low half */
}

int Ea_0CD6EA(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    uint32_t a0 = rd32(m, a4 + 0x44u);              /* 0x0CD6EA movea.l $44(a4),a0 */
    uint32_t d0 = r->d[0], d1, d2 = r->d[2];

    d0 = set_word(d0, rd16(m, a4 + 0x0Cu));         /* 0x0CD6EE move.w $c(a4),d0 */
    d2 = set_word(d2, rd16(m, a4 + 0x10u));         /* 0x0CD6F2 move.w $10(a4),d2 */

    d1 = rd32(m, a0 + 8u);                          /* 0x0CD6F6 */
    if (d1 != 0u)                                   /* 0x0CD6FA beq.b */
        d1 = shift_both(d1, (uint16_t)d0);          /* 0x0CD6FC..0x0CD702 */
    wr32(m, a4 + 0x24u, d1);                        /* 0x0CD704 move.l d1,$24(a4) */
    d1 = shift_both(rd32(m, a0 + 0x0Cu), (uint16_t)d2); /* 0x0CD708..0x0CD712 */
    wr32(m, a4 + 0x2Cu, d1);                        /* 0x0CD714 move.l d1,$2c(a4) */
    d1 = shift_both(rd32(m, a0 + 0x10u), (uint16_t)d0); /* 0x0CD718..0x0CD722 */
    wr32(m, a4 + 0x34u, d1);                        /* 0x0CD724 move.l d1,$34(a4) */
    d1 = shift_both(rd32(m, a0 + 0x14u), (uint16_t)d2); /* 0x0CD728..0x0CD732 */
    wr32(m, a4 + 0x3Cu, d1);                        /* 0x0CD734 move.l d1,$3c(a4) */

    r->d[0] = d0;
    r->d[1] = d1;                                   /* the last corner is left in D1 */
    r->d[2] = d2;
    r->a[0] = a0;
    r->a[7] += 4u;                                  /* 0x0CD738 rts */
    return 0;
}
