/* ROM 0x0AED6A: re-probe the A4 object's world box through the shared 0x004466
 * box updater, clear the A4+0xAC word, and when the A4+0xC4 sweep flag is
 * nonzero toggle bit 0 of the A4+0xAD byte.
 *
 *   0AED6A  jsr $4466.w            ; probe/clip helper below
 *   0AED6E  clr.w $ac(a4)
 *   0AED72  tst.w $c4(a4)
 *   0AED76  beq.b $aed7e
 *   0AED78  bchg.b #0,$ad(a4)
 *   0AED7E  rts
 *
 * The only registers the routine itself changes are D0..D2/A0 (left by the
 * helper calls) and the A4-relative words above; A4, SP and the rest survive.
 * All A4-relative fields here land in ROM space with this A4 (0x14), so the
 * ROM ignores the stores and the loads read the ROM image. */
#include "ea_auto.h"

/* ROM 0x004466: probe the strip map at (A4+0x46, A4+0x4A-8) with 0x0BD9F2,
 * copy the hit record's four words into A4+0xC0..0xC6, nudge the signed
 * A4+0x4A depth by +0x18000/-0x10000 when the probe key differs, then clip
 * the box through 0x00456E and 0x004590 and widen the stored A4+0xC0/A4+0xC2
 * extremes.  D0 is the probe result, saved across both clips. */
static int h_4466(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0, a0;
    uint16_t depth;

    /* 0x004466: D0.w = word at A4+0x46 (high half of D0 kept) */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x46u);
    /* 0x00446A: D1.w = word at A4+0x4A */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x4Au);
    /* 0x00446E: addi.w #0,D0 (no change, flags only) */
    d0 = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0] + 0u);
    r->d[0] = d0;
    /* 0x004472: addi.w #-$8,D1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u)
            | (uint16_t)((uint16_t)r->d[1] + 0xFFF8u);

    /* 0x004476: jsr 0x0BD9F2 (map probe; returns key in D0.w, record in A0) */
    push_long(m, r, 0x00447Cu);
    Ea_0BD9F2(m, r);
    d0 = r->d[0];
    a0 = r->a[0];

    /* 0x00447C: A4+0xBE.w = probe key */
    wr16(m, a4 + 0xBEu, (uint16_t)d0);
    /* 0x004480..0x004496: A4+0xC0..A4+0xC6 = record words 0..6 */
    wr16(m, a4 + 0xC0u, rd16(m, a0 + 0u));
    wr16(m, a4 + 0xC2u, rd16(m, a0 + 2u));
    wr16(m, a4 + 0xC4u, rd16(m, a0 + 4u));
    wr16(m, a4 + 0xC6u, rd16(m, a0 + 6u));

    /* 0x004496: cmp.w A4+0x4A,D0 -> bump the depth toward the probe key */
    depth = rd16(m, a4 + 0x4Au);
    if ((uint16_t)d0 != depth) {
        if ((int16_t)(uint16_t)d0 < (int16_t)depth)
            /* 0x0044A8: subi.l #$10000,A4+0x4A */
            wr32(m, a4 + 0x4Au, rd32(m, a4 + 0x4Au) - 0x10000u);
        else
            /* 0x00449E: addi.l #$18000,A4+0x4A */
            wr32(m, a4 + 0x4Au, rd32(m, a4 + 0x4Au) + 0x18000u);
    }

    /* 0x0044B0: movem.l D0,-(SP) -- save the probe key across the clips */
    push_long(m, r, d0);

    /* 0x0044B4: bsr 0x00456E */
    push_long(m, r, 0x0044B8u);
    Ea_00456E(m, r);
    a4 = r->a[4];
    d0 = r->d[0];
    /* 0x0044B8: cmp.w A4+0xC0,D0 ; ble skip ; keep the larger edge */
    if ((int16_t)(uint16_t)d0 > (int16_t)rd16(m, a4 + 0xC0u))
        wr16(m, a4 + 0xC0u, (uint16_t)d0);

    /* 0x0044C2: bsr 0x004590 */
    push_long(m, r, 0x0044C6u);
    Ea_004590(m, r);
    a4 = r->a[4];
    d0 = r->d[0];
    /* 0x0044C6: cmp.w A4+0xC2,D0 ; bge skip ; keep the smaller edge */
    if ((int16_t)(uint16_t)d0 < (int16_t)rd16(m, a4 + 0xC2u))
        wr16(m, a4 + 0xC2u, (uint16_t)d0);

    /* 0x0044D0: movem.l (SP)+,D0 -- restore the probe key */
    r->d[0] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    /* 0x0044D4: rts -- pops the return address the jsr pushed */
    r->a[7] += 4u;
    return 0;
}

int Ea_0AED6A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4;
    uint8_t b;

    /* 0x0AED6A: jsr $4466.w */
    push_long(m, r, 0x0AED6Eu);
    h_4466(m, r);

    a4 = r->a[4];
    /* 0x0AED6E: clr.w A4+0xAC */
    wr16(m, a4 + 0xACu, 0u);

    /* 0x0AED72: tst.w A4+0xC4 ; 0x0AED76 beq -> rts */
    if (rd16(m, a4 + 0xC4u) != 0u) {
        /* 0x0AED78: bchg.b #0,A4+0xAD */
        b = rd8(m, a4 + 0xADu);
        wr8(m, a4 + 0xADu, (uint8_t)(b ^ 0x01u));
    }

    /* 0x0AED7E: rts -- pops the caller's return address */
    r->a[7] += 4u;
    return 0;
}
