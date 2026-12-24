/* ROM 0x096C7C: copy length-prefixed byte packet at A0 into sound DPRAM 0xC00000 ring buffer via 0x096EBC. */
#include "kk_auto.h"

int Kk_096C7C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a1 = 0x00C00000u;                                     /* 0x096C80 lea.l $c00000.l,a1 */
    uint16_t d1w = (uint16_t)(rd16(m, a1 + 0x0480u) >> 1);         /* 0x096C86..0x096C8A move.w $480(a1),d1 ; lsr.w #$1,d1 */

    r->a[7] = sp - 20u;                                            /* 0x096C7C movem.l d0-d1/a0-a2,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->a[0]);
    wr32(m, r->a[7] + 12u, r->a[1]);
    wr32(m, r->a[7] + 16u, r->a[2]);

    r->a[1] = a1;
    r->d[1] = set_word(r->d[1], d1w);
    push_long(m, r, 0x00096C90u);                                  /* 0x096C8C bsr.w $96ebc */
    Kk_096EBC(m, r);

    d1w = (uint16_t)((uint16_t)r->d[1] << 1);                      /* 0x096C90 add.w d1,d1 */
    wr16(m, a1 + 0x0480u, d1w);                                    /* 0x096C92 move.w d1,$480(a1) */

    r->d[0] = rd32(m, r->a[7] + 0u);                               /* 0x096C96 movem.l (a7)+,d0-d1/a0-a2 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[1] = rd32(m, r->a[7] + 12u);
    r->a[2] = rd32(m, r->a[7] + 16u);
    r->a[7] = sp + 4u;                                             /* 0x096C9A rts */
    return 0;
}
