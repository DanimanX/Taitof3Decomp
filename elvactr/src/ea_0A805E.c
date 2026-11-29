/* ROM 0x0A805E: refresh the elevator object's support boxes at A4. It probes
 * the map/object list under (A4+$46, A4+$4A) through 0x0BD9F2 (key -> +$BE,
 * the hit record's four box words -> +$C0..+$C6), nudges the object's Y at
 * +$4A by +$18000/-$10000 until the probe key matches it, then widens the
 * saved box through 0x00456E/0x004590, clears A4+$AC and toggles bit 0 of
 * A4+$AD when the hit record left a non-zero span at +$C4:
 *
 *   0A805E  jsr $4466.w
 *   0A8062  clr.w $ac(a4) ; tst.w $c4(a4) ; beq.b $a8072
 *   0A806C  bchg.b #$0, $ad(a4) ; rts
 *
 * None of the callees touches A4; D0/D1 and A0 are the only registers the
 * chain leaves changed (D2-D4/A1/A2 are restored by the helpers' movem). */
#include "ea_auto.h"

/* 0x004466: probe under the object and reconcile its Y with the probe key:
 *
 *   004466  move.w $46(a4),d0 ; move.w $4a(a4),d1
 *   00446E  addi.w #$0,d0 ; addi.w #$fff8,d1
 *   004476  jsr $0BD9F2
 *   00447C  move.w d0,$be(a4) ; (a0)+0/2/4/6 -> $c0/$c2/$c4/$c6(a4)
 *   004496  cmp.w $4a(a4),d0 ; beq -> $44b0 ; blt -> $44a8
 *   00449E  addi.l #$18000,$4a(a4)  |  0044A8 subi.l #$10000,$4a(a4)
 *   0044B0  movem.l d0,-(a7) ; bsr $456e ; cmp/ble $c0 ; bsr $4590 ;
 *   0044C6  cmp/bge $c2 ; movem.l (a7)+,d0 ; rts
 *
 * 0x0BD9F2 leaves the key word in D0.w and the record in A0; A0 keeps the
 * pointer that 0x004590 rebuilt from the stack. */
static int h_004466(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];                  /* return address at SP */
    uint32_t a4 = r->a[4];
    uint32_t a0;
    uint16_t d0w, y;

    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x46u));    /* 0x004466 */
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x4Au));    /* 0x00446A */
    /* 0x00446E addi.w #$0,d0 only sets flags */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 8u)); /* 0x004472 addi.w #$fff8 */

    push_long(m, r, 0x00447Cu);             /* 0x004476 jsr $0BD9F2 */
    Ea_0BD9F2(m, r);

    a0 = r->a[0];
    wr16(m, a4 + 0xBEu, (uint16_t)r->d[0]);  /* 0x00447C move.w d0,$be(a4) */
    wr16(m, a4 + 0xC0u, rd16(m, a0 + 0u));   /* 0x004480 move.w (a0),$c0(a4) */
    wr16(m, a4 + 0xC2u, rd16(m, a0 + 2u));   /* 0x004484 move.w $2(a0),$c2(a4) */
    wr16(m, a4 + 0xC4u, rd16(m, a0 + 4u));   /* 0x00448A move.w $4(a0),$c4(a4) */
    wr16(m, a4 + 0xC6u, rd16(m, a0 + 6u));   /* 0x004490 move.w $6(a0),$c6(a4) */

    /* 0x004496 cmp.w $4a(a4),d0 ; 0x00449A beq ; 0x00449C blt */
    d0w = (uint16_t)r->d[0];
    y = rd16(m, a4 + 0x4Au);
    if ((int16_t)d0w != (int16_t)y) {
        if ((int16_t)d0w < (int16_t)y)
            wr32(m, a4 + 0x4Au, rd32(m, a4 + 0x4Au) - 0x10000u); /* 0x0044A8 */
        else
            wr32(m, a4 + 0x4Au, rd32(m, a4 + 0x4Au) + 0x18000u); /* 0x00449E */
    }

    push_long(m, r, r->d[0]);               /* 0x0044B0 movem.l d0,-(a7) */
    push_long(m, r, 0x0044B8u);             /* 0x0044B4 bsr $456e */
    Ea_00456E(m, r);
    /* 0x0044B8 cmp.w $c0(a4),d0 ; 0x0044BC ble */
    if ((int16_t)(uint16_t)r->d[0] > (int16_t)rd16(m, a4 + 0xC0u))
        wr16(m, a4 + 0xC0u, (uint16_t)r->d[0]);

    push_long(m, r, 0x0044C6u);             /* 0x0044C2 bsr $4590 */
    Ea_004590(m, r);
    /* 0x0044C6 cmp.w $c2(a4),d0 ; 0x0044CA bge */
    if ((int16_t)(uint16_t)r->d[0] < (int16_t)rd16(m, a4 + 0xC2u))
        wr16(m, a4 + 0xC2u, (uint16_t)r->d[0]);

    r->d[0] = rd32(m, r->a[7]);             /* 0x0044D0 movem.l (a7)+,d0 */
    r->a[7] += 4u;
    r->a[7] = sp + 4u;                      /* 0x0044D4 rts */
    return 0;
}

int Ea_0A805E(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t sp = r->a[7];
    const uint32_t a4 = r->a[4];
    uint8_t b;

    push_long(m, r, 0x0A8062u);             /* 0x0A805E jsr $4466.w */
    h_004466(m, r);

    wr16(m, a4 + 0xACu, 0u);                /* 0x0A8062 clr.w $ac(a4) */
    if (rd16(m, a4 + 0xC4u) != 0u) {        /* 0x0A8066 tst.w $c4(a4) ; beq */
        b = rd8(m, a4 + 0xADu);             /* 0x0A806C bchg.b #$0,$ad(a4) */
        wr8(m, a4 + 0xADu, (uint8_t)(b ^ 0x01u));
    }

    r->a[7] = sp + 4u;                      /* 0x0A8072 rts pops the caller PC */
    return 0;
}
