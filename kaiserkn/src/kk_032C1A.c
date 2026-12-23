/* ROM 0x032C1A: AI state branch on distance D2.w against 0xB0: if < 0xB0 enter 0x032BE2 (move 0x1B, yield via 0x02A8A2); else check A2+0x2C byte +1 (call 0x02A96A with 0x2E if >= 0) then dispatch through 0x032B90 (match A3+0x5A in 0x2F..0x32 -> Kk_02A770 + yield via 0x02A8A2, else branch to 0x030FBC). */
#include "kk_auto.h"

static int sKk_02A8A2_yield(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, 0x0001u);                                        /* 0x02A8A2 move.w #$1, -(a7) */
    push_long(m, r, 0x0002A8AAu);                                    /* 0x02A8A6 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;
}

int Kk_032C1A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];
    uint16_t s5a;

    switch (r->pc) {
    case 0x032C36u: goto L_032C36;
    case 0x032C1Au: break;
    default: return -1;
    }

    if ((uint16_t)r->d[2] < 0x00B0u) {                               /* 0x032C1A cmpi.w #$b0, d2; 0x032C1E bcs.w $32be2 */
        wr16(m, a2 + 0x58u, 0x001Bu);                                /* 0x032BE2 move.w #$1b, $58(a2) */
        push_long(m, r, 0x00032BEEu);                                /* 0x032BE8 jsr $2a8a2.l */
        return sKk_02A8A2_yield(m, r);
    }

    r->a[0] = rd32(m, a2 + 0x2Cu);                                   /* 0x032C22 movea.l $2c(a2), a0 */
    if ((int8_t)rd8(m, r->a[0] + 1u) >= 0) {                         /* 0x032C26 tst.b $1(a0); 0x032C2A bmi.b $32c36 */
        r->d[0] = set_word(r->d[0], 0x002Eu);                        /* 0x032C2C move.w #$2e, d0 */
        push_long(m, r, 0x00032C36u);                                /* 0x032C30 jsr $2a96a.l */
        /* ROM 0x02A96A: set move A2+0x58 = D0.w, D1 = 8, decrement to 7, yield via 0x02A8A2. */
        wr16(m, a2 + 0x58u, (uint16_t)r->d[0]);                      /* 0x02A96A move.w d0, $58(a2) */
        r->d[1] = 0x00000008u;                                       /* 0x02A96E moveq #$8, d1 */
        r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 1u));       /* 0x02A970 subq.w #$1, d1 */
        push_long(m, r, 0x0002A97Au);                                /* 0x02A976 jsr $2a8a2(pc) */
        return sKk_02A8A2_yield(m, r);
    }

L_032C36:
    /* 0x032C36 bra.w $32b90 */
    s5a = rd16(m, a3 + 0x5Au);                                       /* 0x032B90..0x032BB4 */
    if (s5a == 0x002Fu || s5a == 0x0030u || s5a == 0x0031u || s5a == 0x0032u) {
        push_long(m, r, 0x00032BC2u);                                /* 0x032BBC jsr $2a770.l */
        if (Kk_02A770(m, r) < 0) return -1;
        wr16(m, a2 + 0x58u, 0x0000u);                                /* 0x032BC2 clr.w $58(a2) */
        push_long(m, r, 0x00032BCCu);                                /* 0x032BC6 jsr $2a8a2.l */
        return sKk_02A8A2_yield(m, r);
    }

    r->pc = 0x030FBCu;                                               /* 0x032BB8 bra.w $30fbc */
    return 0;
}
