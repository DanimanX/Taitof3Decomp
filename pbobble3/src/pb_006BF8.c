/* ROM 0x006BF8: service-mode test submenu loop (0x006BDC..0x006C32) yielding via trap #$5. */
#include "pb_auto.h"

int Pb_006BF8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int rc;

    switch (r->pc) {
    case 0x00006BEAu: goto L_006BEA;
    case 0x00006BF8u: goto L_006BF8;
    default: goto L_006BDC;
    }

L_006BDC:
    wr16(m, a5 - 0x04B6u, 0u);                      /* 0x006BDC clr.w -$4b6(a5) */
    wr32(m, a5 - 0x04B4u, 0x00407AC8u);             /* 0x006BE0 move.l #$407ac8, -$4b4(a5) */

L_006BE8:
    r->pc = 0x00006BE8u;                            /* 0x006BE8 trap #$5 */
    return 0;

L_006BEA:
    r->a[0] = rd32(m, a5 - 0x0562u);                /* 0x006BEA movea.l -$562(a5), a0 */
    push_long(m, r, r->a[0]);                       /* 0x006BEE move.l a0, -(a7) */
    push_word(m, r, 0x0006u);                       /* 0x006BF0 move.w #$6, -(a7) */
    push_word(m, r, 0x000Au);                       /* 0x006BF4 move.w #$a, -(a7) */

L_006BF8:
    push_word(m, r, 0x0018u);                       /* 0x006BF8 move.w #$18, -(a7) */
    push_long(m, r, 0x00006C02u);                   /* 0x006BFC jsr $5f96.l */
    if ((rc = Pb_005F96(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 10u;                                 /* 0x006C02 lea.l $a(a7), a7 */

    push_long(m, r, 0x00006C0Au);                   /* 0x006C06 bsr.w $7444 */
    if ((rc = Pb_007444(m, r)) < 0) {
        return rc;
    }

    push_long(m, r, 0x00006C0Eu);                   /* 0x006C0A bsr.w $6cb4 */
    if ((rc = Pb_006CB4(m, r)) < 0) {
        return rc;
    }

    push_long(m, r, 0x00006C12u);                   /* 0x006C0E bsr.w $6daa */
    r->pc = 0x00006DAAu;
    if ((rc = Pb_006DAA(m, r)) < 0) {
        return rc;
    }
    if (r->pc == 0x00006E5Au) {
        r->a[7] += 4u;                              /* Pb_006DAA returned via 0x006E5A rts */
    } else if (r->pc == 0x00006DE6u || r->pc == 0x00006E58u) {
        uint32_t sp = r->a[7];
        if (r->pc == 0x00006DE6u) {
            /* Pb_006DAA does not update CCR (0x006DCC add.w clears X; 0x006DE2 clr.w sets Z=1, N=V=C=0). */
            r->sr = (r->sr & 0xFFE0u) | 0x0004u;
        }
        wr16(m, sp - 2u, 0x0094u);
        wr32(m, sp - 6u, r->pc + 2u);
        wr16(m, sp - 8u, r->sr);
        r->a[7] = sp - 8u;
        r->sr = (r->sr & 0x3FFFu) | 0x2000u;
        r->pc = 0x00001108u;
        return 0;
    } else if (r->pc == 0x00001108u) {
        return 0;
    }

    if ((rd8(m, a5 - 0x06ABu) & 0x20u) == 0u) {     /* 0x006C12..0x006C18 btst.b #$5, -$6ab(a5) ; beq.b $6be8 */
        goto L_006BE8;
    }

    r->a[0] = rd32(m, a5 - 0x0562u);                /* 0x006C1A movea.l -$562(a5), a0 */
    push_long(m, r, r->a[0]);                       /* 0x006C1E move.l a0, -(a7) */
    push_word(m, r, 0x000Au);                       /* 0x006C20 move.w #$a, -(a7) */
    push_word(m, r, 0x0018u);                       /* 0x006C24 move.w #$18, -(a7) */
    push_long(m, r, 0x00006C2Eu);                   /* 0x006C28 jsr $604a.l */
    if ((rc = Pb_00604A(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 8u;                                  /* 0x006C2E lea.l $8(a7), a7 */
    r->pc = 0x00006C32u;                            /* 0x006C32 rts */
    return 0;
}
