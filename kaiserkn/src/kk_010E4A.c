/* ROM 0x010E4A: run fighter state 0x21 (table 0x0103E2): handle grounded attack at 0x010B6E or airborne special/attack via 0x0074EE, 0x007C16(0xB0), and 0x005CA8. */
#include "kk_auto.h"

int Kk_010E4A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    if ((int8_t)rd8(m, a2) >= 0) {                                 /* 0x010E4A..0x010E4C tst.b (a2) ; bpl.w $10b6e */
        return (r->pc = 0x010B6Eu, Kk_010B6E(m, r));
    }

    push_long(m, r, 0x00010E54u);                                  /* 0x010E50 jsr $74ee.w */
    if (Kk_0074EE(m, r) < 0) {
        return -1;
    }

    if ((rd8(m, a2 + 1u) & 0x20u) != 0u) {                         /* 0x010E54..0x010E5A btst.b #$5,$1(a2) ; beq.b $10e66 */
        wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) & ~0x20u));      /* 0x010E5C bclr.b #$5,$1(a2) */
        { r->pc = 0x0103D4u; return 0; }                                                  /* 0x010E62 bra.w $103d4 (dispatcher, stack untouched) */
    }

    push_long(m, r, r->d[0]);                                      /* 0x010E66 movem.l d0,-(a7) */
    r->d[0] = set_word(r->d[0], 0x00B0u);                          /* 0x010E6A move.w #$b0,d0 */
    push_long(m, r, 0x00010E74u);                                  /* 0x010E6E jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x010E74 movem.l (a7)+,d0 */
    r->a[7] += 4u;

    if (rd32(m, a2 + 0x34u) == 0u) {                               /* 0x010E78..0x010E7C tst.l $34(a2) ; bne.b $10e88 */
        wr16(m, a2 + 0x5Au, 0x0039u);                              /* 0x010E7E move.w #$39,$5a(a2) */
    } else {
        wr16(m, a2 + 0x5Au, 0x0043u);                              /* 0x010E88 move.w #$43,$5a(a2) */
    }

    if ((rd8(m, a2) & 0x80u) == 0u) {                              /* 0x010E84 / 0x010E8E jmp $5ca8.w -> 0x005CA8 btst.b #$7,$0(a2) */
        /* 0x005CAE (not counted: impossible, bit 7 of (A2) was tested as set at the entry and nothing clears it) */
        return -1;
    }
    return (r->pc = 0x005CD6u, Kk_005CD6(m, r));                                       /* 0x005CB2 bra.b $5cd6 */
}
