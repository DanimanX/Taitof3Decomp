/* ROM 0x0BFF7E: object-script predicate (A4 = object record): returns
 * D0 = 0xFFFFFFFF only when the +0xB2 word is 2, the +0x108 counter is below
 * 0x0B (signed) and the +0x38 word is zero; every other path returns D0 = 0.
 * Reads only (the jsr's return address is the one stack write); no other
 * register changes. */
#include "ea_auto.h"

/* ROM 0x0C2A0C: tst.w 0x38(A4) ; seq.b D0 ; ext.w D0 ; rts
 * SEQ sets the low byte to 0xFF when Z is set (word == 0), so D0.w becomes
 * 0xFFFF when A4+0x38 is zero and 0x0000 otherwise; the high word of D0 is
 * untouched. Pops its return address like rts. */
static void sub_0C2A0C(const f3mem_t *m, f3regs_t *r)
{
    uint16_t v = rd16(m, r->a[4] + 0x0038u);
    uint32_t b = (v == 0u) ? 0xFFu : 0x00u;     /* 0x0C2A10 seq.b D0 */

    r->d[0] = (r->d[0] & 0xFFFF0000u) | (b ? 0xFFFFu : 0x0000u); /* 0x0C2A12 ext.w D0 */
    r->a[7] += 4u;                              /* 0x0C2A14 rts */
}

int Ea_0BFF7E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];

    /* 0x0BFF7E cmpi.w #$2,0xB2(A4) ; 0x0BFF84 bne -> 0x0BFF9A */
    if (rd16(m, a4 + 0x00B2u) != 2u) {
        r->d[0] = 0u;                           /* 0x0BFF9A moveq #0,D0 */
        r->sr = (uint16_t)((r->sr & ~0x000Fu) | 0x0004u);
        r->a[7] = sp + 4u;                      /* 0x0BFF9C rts */
        return 0;
    }

    /* 0x0BFF86 cmpi.w #$0B,0x108(A4) ; 0x0BFF8C bge (signed) -> 0x0BFF9A */
    if ((int16_t)rd16(m, a4 + 0x0108u) >= 0x000B) {
        r->d[0] = 0u;                           /* 0x0BFF9A moveq #0,D0 */
        r->sr = (uint16_t)((r->sr & ~0x000Fu) | 0x0004u);
        r->a[7] = sp + 4u;
        return 0;
    }

    /* 0x0BFF8E jsr $0C2A0C ; 0x0BFF94 beq -> 0x0BFF9A (word must be zero) */
    push_long(m, r, 0x0BFF94u);
    sub_0C2A0C(m, r);
    if ((uint16_t)r->d[0] == 0u) {
        r->d[0] = 0u;                           /* 0x0BFF9A moveq #0,D0 */
        r->sr = (uint16_t)((r->sr & ~0x000Fu) | 0x0004u);
        r->a[7] = sp + 4u;
        return 0;
    }

    r->d[0] = 0xFFFFFFFFu;                      /* 0x0BFF96 moveq #-1,D0 */
    r->sr = (uint16_t)((r->sr & ~0x000Fu) | 0x0008u);
    r->a[7] = sp + 4u;                          /* 0x0BFF98 rts */
    return 0;
}
