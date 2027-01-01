/* ROM 0x0064A4: service menu delay-editor tail; updates A5-0x58E, clears 4x12 text box via Pb_00604A, or yields via 0x0063EE trap #$5. */
#include "pb_auto.h"

int Pb_0064A4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d1w;
    int rc;

    switch (r->pc) {
    case 0x000064A4u: goto L_0064A4;
    default: return -1;
    }

L_0064A4:
    if ((r->sr & 0x0004u) == 0u) {                  /* 0x0064A4 bne.w $64be */
        goto L_0064BE;
    }

    if ((rd8(m, a5 - 0x06ABu) & 0x10u) != 0u) {     /* 0x0064A8..0x0064AE btst.b #$4, -$6ab(a5) ; bne.w $64b6 */
        d1w = (uint16_t)r->d[1];
        d1w = (uint16_t)(d1w + d1w);                /* 0x0064B6 add.w d1, d1 */
        d1w = (uint16_t)(0u - d1w);                 /* 0x0064B8 neg.w d1 */
        r->d[1] = set_word(r->d[1], d1w);
        wr16(m, a5 - 0x058Eu, d1w);                 /* 0x0064BA move.w d1, -$58e(a5) */
        goto L_0064BE;
    }

    {
        uint32_t sp = r->a[7];                      /* 0x0064B2 bra.w $63ee -> 0x0063EE trap #$5 */
        r->sr |= 0x0004u;
        wr16(m, sp - 2u, 0x0094u);
        wr32(m, sp - 6u, 0x000063F0u);
        wr16(m, sp - 8u, r->sr);
        r->a[7] = sp - 8u;
        r->sr = (r->sr & 0x3FFFu) | 0x2000u;
        r->pc = 0x00001108u;
        return 0;
    }

L_0064BE:
    push_long(m, r, r->a[0]);                       /* 0x0064BE move.l a0, -(a7) */
    push_word(m, r, 0x0004u);                       /* 0x0064C0 move.w #$4, -(a7) */
    push_word(m, r, 0x000Cu);                       /* 0x0064C4 move.w #$c, -(a7) */
    push_long(m, r, 0x000064CEu);                   /* 0x0064C8 jsr $604a.l */
    if ((rc = Pb_00604A(m, r)) < 0) return rc;
    r->a[7] += 8u;                                  /* 0x0064CE lea.l $8(a7), a7 */
    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x0064D2 movem.l (a7)+, d0-d1/a0-a1 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[1] = rd32(m, r->a[7] + 12u);
    r->a[7] += 16u;
    r->pc = 0x000064D6u;                            /* 0x0064D6 rts */
    return 0;
}
