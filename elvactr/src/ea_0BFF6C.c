/* ROM 0x0BFF6C: predicate of the object-script table (A4 = object record):
 * returns D0 = 0xFFFFFFFF when the +0xB2 word is 2, +0x30 is non-negative,
 * the +0x108 counter is below 0xB and the +0x38 word is zero; else D0 = 0.
 * Reads only; no memory is written and no other register changes. */
#include "ea_auto.h"

int Ea_0BFF6C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t v;

    /* 0BFF6C cmpi.w #$2,$b2(A4) ; 0BFF72 bne -> 0BFF9A */
    if (rd16(m, a4 + 0x00B2u) != 2u)
        goto zero;

    /* 0BFF74 jsr 0x0C2904 = tst.w $30(A4) ; spl.b D0 ; ext.w D0
     * 0BFF7A beq -> 0BFF9A (the word must not be negative) */
    v = rd16(m, a4 + 0x0030u);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((v & 0x8000u) ? 0x0000u : 0xFFFFu);
    if ((uint16_t)r->d[0] == 0u)
        goto zero;

    /* 0BFF7C bra -> 0BFF86 (0x0BFF7E..0x0BFF84 is a second table entry)
     * 0BFF86 cmpi.w #$b,$108(A4) ; 0BFF8C bge -> 0BFF9A (signed) */
    if ((int16_t)rd16(m, a4 + 0x0108u) >= 0x000B)
        goto zero;

    /* 0BFF8E jsr 0x0C2A0C = tst.w $38(A4) ; seq.b D0 ; ext.w D0
     * 0BFF94 beq -> 0BFF9A (the word must be zero) */
    v = rd16(m, a4 + 0x0038u);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(v == 0u ? 0xFFFFu : 0x0000u);
    if ((uint16_t)r->d[0] == 0u)
        goto zero;

    /* 0BFF96 moveq #$ff,D0 ; 0BFF98 rts */
    r->d[0] = 0xFFFFFFFFu;
    r->sr = (uint16_t)((r->sr & ~0x000Fu) | 0x0008u);
    r->a[7] += 4u;
    return 0;

zero:
    /* 0BFF9A moveq #$0,D0 ; 0BFF9C rts */
    r->d[0] = 0u;
    r->sr = (uint16_t)((r->sr & ~0x000Fu) | 0x0004u);
    r->a[7] += 4u;
    return 0;
}
