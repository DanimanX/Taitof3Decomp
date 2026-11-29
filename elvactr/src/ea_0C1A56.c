/* ROM 0x0C1A56: latch the per-frame movement step of the object pointed to by
 * long(A4+0x42) into A4+0x48 (x) and A4+0x4A (y), so 0x0C1A8C can add it to
 * A4+0xA0/+0xA4. The word at (*(A4+0x9C))+0x20 gates the variant:
 *
 *   0C1A56  bftst ([$9c,a4],$20){14:1}   ; bit 14 (0x0002) of *(A4+$9C)+$20
 *   0C1A60  beq.b $c1a1e                 ; clear -> sibling entry, which
 *                                        ; also needs word +4 of the target
 *                                        ; and clears +48/+4A on every miss
 *   0C1A62  d0 = long(A4+$42) ; ble.b $c1a8a
 *   0C1A68  a0 = d0 ; d0.w = w[a0+$18] | w[a0+$1A] ; beq -> clr.l +$42
 *   0C1A74  w[A4+$48] = w[a0+$18] ; w[A4+$4A] = w[a0+$1A]
 *   0C1A80  tst.w (A4+$86) ; bpl.b $c1a8a ; else clr.l +$42
 *
 * The bit-set path never looks at w[a0+4] and never clears +$48/+$4A; on a
 * negative (A4+$86) it only drops the +$42 pointer. Registers: D0 and A0 are
 * left as the walk leaves them, everything else is untouched. */
#include "ea_auto.h"

int Ea_0C1A56(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0, a0;

    /* 0x0C1A56 bftst ([$9c,a4],$20){14:1}: control-mode EA - the long at
     * A4+0x9C is a pointer, the outer displacement 0x20 applies to it; offset
     * 14 of a word field is bit 6 of the second byte, i.e. 0x0002. */
    if ((rd16(m, rd32(m, a4 + 0x9Cu) + 0x20u) & 0x0002u) == 0u)
        goto L_0C1A1E;
    /* 0x0C1A60 beq.b $c1a1e is the fall-through of the test above. */

    d0 = rd32(m, a4 + 0x42u);                      /* 0x0C1A62 */
    r->d[0] = d0;
    if ((int32_t)d0 <= 0)                          /* 0x0C1A66 ble.b */
        goto L_0C1A8A;

    a0 = d0;                                       /* 0x0C1A68 movea.l d0,a0 */
    r->a[0] = a0;
    d0 = set_word(d0, rd16(m, a0 + 0x18u));        /* 0x0C1A6A move.w */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 | rd16(m, a0 + 0x1Au))); /* 0x0C1A6E */
    r->d[0] = d0;
    if ((uint16_t)d0 == 0u)                        /* 0x0C1A72 beq.b $c1a86 */
        goto L_0C1A86;

    wr16(m, a4 + 0x48u, rd16(m, a0 + 0x18u));      /* 0x0C1A74 */
    wr16(m, a4 + 0x4Au, rd16(m, a0 + 0x1Au));      /* 0x0C1A7A */
    if ((int16_t)rd16(m, a4 + 0x86u) >= 0)         /* 0x0C1A80 tst.w / 0x0C1A84 bpl */
        goto L_0C1A8A;

L_0C1A86:
    wr32(m, a4 + 0x42u, 0u);                       /* 0x0C1A86 clr.l $42(a4) */
    goto L_0C1A8A;

    /* ---- sibling entry 0x0C1A1E (bit 14 clear) ------------------------ */
L_0C1A1E:
    d0 = rd32(m, a4 + 0x42u);                      /* 0x0C1A1E */
    r->d[0] = d0;
    if ((int32_t)d0 <= 0)                          /* 0x0C1A22 ble.b $c1a4c */
        goto L_0C1A4C;

    a0 = d0;                                       /* 0x0C1A24 movea.l d0,a0 */
    r->a[0] = a0;
    if (rd16(m, a0 + 0x04u) == 0u)                 /* 0x0C1A26 tst.w / beq */
        goto L_0C1A48;

    d0 = set_word(d0, rd16(m, a0 + 0x18u));        /* 0x0C1A2C */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 | rd16(m, a0 + 0x1Au))); /* 0x0C1A30 */
    r->d[0] = d0;
    if ((uint16_t)d0 == 0u)                        /* 0x0C1A34 beq.b $c1a48 */
        goto L_0C1A48;

    wr16(m, a4 + 0x48u, rd16(m, a0 + 0x18u));      /* 0x0C1A36 */
    wr16(m, a4 + 0x4Au, rd16(m, a0 + 0x1Au));      /* 0x0C1A3C */
    if ((int16_t)rd16(m, a4 + 0x86u) >= 0)         /* 0x0C1A42 tst.w / 0x0C1A46 bpl */
        goto L_0C1A54;

L_0C1A48:
    wr32(m, a4 + 0x42u, 0u);                       /* 0x0C1A48 clr.l $42(a4) */
L_0C1A4C:
    wr16(m, a4 + 0x48u, 0u);                       /* 0x0C1A4C clr.w $48(a4) */
    wr16(m, a4 + 0x4Au, 0u);                       /* 0x0C1A50 clr.w $4a(a4) */

L_0C1A54:
L_0C1A8A:
    r->a[7] += 4u;                                 /* 0x0C1A54 / 0x0C1A8A rts */
    return 0;
}
