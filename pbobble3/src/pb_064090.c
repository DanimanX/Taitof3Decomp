/* ROM 0x064090: UNVERIFIED (dead code in unver_ok.tsv, inj.py gives 0 pairs; calls 0x004E6E which is ASCII "3648" inside string "2147483648-+ " at 0x004E68): update object pool counters at A5-0x60D4/0x60D2, call 0x004E6E, and set object A4->+0x20 and handler Pb_0640BC. */
#include "pb_auto.h"

int Pb_064090(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];

    if ((int16_t)rd16(m, a4 + 0x5Cu) < 0) {             /* 0x064090..0x064094 tst.w $5c(a4) ; blt.b $640a0 */
        wr16(m, a5 - 0x60D2u, (uint16_t)(rd16(m, a5 - 0x60D2u) + 1u)); /* 0x0640A0 addq.w #$1, -$60d2(a5) */
    } else {
        uint16_t d2w = rd16(m, a5 - 0x60D4u);           /* 0x064096 move.w -$60d4(a5), d2 */
        d2w = (uint16_t)(d2w - rd16(m, a5 - 0x60D2u));  /* 0x06409A sub.w -$60d2(a5), d2 */
        r->d[2] = set_word(r->d[2], d2w);
                                                        /* 0x06409E bra.b $640a4 */
    }

    wr16(m, a5 - 0x60D4u, (uint16_t)(rd16(m, a5 - 0x60D4u) + 1u)); /* 0x0640A4 addq.w #$1, -$60d4(a5) */

    push_long(m, r, 0x000640ACu);                       /* 0x0640A8 jsr $4e6e.w */
    r->pc = 0x00004E6Eu;                                /* 0x004E6E is ASCII "3648" inside string "2147483648-+ " at 0x004E68 */
    return 0;

    r->a[0] = a4 + 0x34u;                               /* 0x0640AC lea.l $34(a4), a0 */
    wr32(m, a4 + 0x20u, r->a[0]);                       /* 0x0640B0 move.l a0, $20(a4) */
    r->a[6] = 0x000640BCu;                              /* 0x0640B4 lea.l $640bc(pc), a6 */
    wr32(m, a4, r->a[6]);                               /* 0x0640B8 move.l a6, (a4) */
    r->a[7] += 4u;                                      /* 0x0640BA rts */
    return 0;
}
