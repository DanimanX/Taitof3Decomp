/* ROM 0x010E02: run fighter state 0x20 (table 0x0103E2): handle grounded attack at 0x010B24 or airborne special/attack via 0x0074EE, 0x007C16(0xAF), and 0x005C9A. */
#include "kk_auto.h"

int Kk_010E02(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    if ((int8_t)rd8(m, a2) >= 0) {                                 /* 0x010E02..0x010E04 tst.b (a2) ; bpl.w $10b24 */
        return (r->pc = 0x010B24u, Kk_010B24(m, r));
    }

    push_long(m, r, 0x00010E0Cu);                                  /* 0x010E08 jsr $74ee.w */
    if (Kk_0074EE(m, r) < 0) {
        return -1;
    }

    if ((rd8(m, a2 + 1u) & 0x20u) != 0u) {                         /* 0x010E0C..0x010E12 btst.b #$5,$1(a2) ; beq.b $10e1e */
        wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) & ~0x20u));      /* 0x010E14 bclr.b #$5,$1(a2) */
        { r->pc = 0x0103D4u; return 0; }                                                  /* 0x010E1A bra.w $103d4 (dispatcher, stack untouched) */
    }

    push_long(m, r, r->d[0]);                                      /* 0x010E1E movem.l d0,-(a7) */
    r->d[0] = set_word(r->d[0], 0x00AFu);                          /* 0x010E22 move.w #$af,d0 */
    push_long(m, r, 0x00010E2Cu);                                  /* 0x010E26 jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x010E2C movem.l (a7)+,d0 */
    r->a[7] += 4u;

    if (rd32(m, a2 + 0x34u) == 0u) {                               /* 0x010E30..0x010E34 tst.l $34(a2) ; bne.b $10e40 */
        wr16(m, a2 + 0x5Au, 0x0038u);                              /* 0x010E36 move.w #$38,$5a(a2) */
    } else {
        wr16(m, a2 + 0x5Au, 0x0042u);                              /* 0x010E40 move.w #$42,$5a(a2) */
    }

    if ((rd8(m, a2) & 0x80u) == 0u) {                              /* 0x010E3C / 0x010E46 jmp $5c9a.w -> 0x005C9A btst.b #$7,$0(a2) */
        /* 0x005CA0 (not counted: impossible, bit 7 of (A2) was tested as set at the entry and nothing clears it) */
        return -1;
    }
    return (r->pc = 0x005CD6u, Kk_005CD6(m, r));                                       /* 0x005CA4 bra.w $5cd6 */
}
