/* ROM 0x02B6E8: CPU fighter decision and action handlers. */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_02B6E8(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0002B718u: goto L_02B718;
    default: goto L_02B6E8;
    }

L_02B6E8:
    if ((int16_t)rd16(m, rd32(m, r->a[3] + 0x2Cu) + 1u) >= 0) {        /* 0x02B6E8 tst.w ([$2c, a3], $1); 0x02B6F0 bmi.b $2b6fe */
        if ((int16_t)rd16(m, rd32(m, r->a[3] + 0x30u) + 1u) >= 0) return leave(r, 0x0002AE64u); /* 0x02B6F2 tst.w ([$30, a3], $1); 0x02B6FA bpl.w $2ae64 */
    }
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, r->a[2] + 1u);          /* 0x02B6FE move.b $1(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));             /* 0x02B702 andi.w #$3, d0 */
    if ((uint16_t)r->d[0] != 0u) {                                     /* 0x02B706 beq.b $2b70c */
        wr16(m, r->a[2] + 0x58u, 0u);                                  /* 0x02B708 clr.w $58(a2) */
    }
    wr8(m, r->a[2] + 0x67u, 0xFFu);                                    /* 0x02B70C move.b #$ff, $67(a2) */
    push_long(m, r, 0x0002B718u);                                        /* 0x02B712 jsr $2a8a2.l */
    return leave(r, 0x0002A8A2u);
L_02B718:
    goto L_02B6E8;                                                     /* 0x02B718 bra.b $2b6e8 */
}
