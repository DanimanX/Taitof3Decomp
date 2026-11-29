/* ROM 0x0B004C: floor-check for an object -- probe the map at
 * (word +0x46, word +0x4A - 8) with 0x0BD9F2 (helper 0x004466), save the
 * record's four words at +0xC0..+0xC6 and nudge the object's +0x4A long by one
 * floor step, refresh the +0xC0/+0xC2 extents through 0x00456E/0x004590, then
 * clear +0xAC and toggle bit 0 of +0xAD when the probe found a solid cell:
 *
 *   0B004C  jsr $4466.w
 *   0B0050  clr.w $AC(a4)
 *   0B0054  tst.w $C4(a4)
 *   0B0058  beq.b $B0060
 *   0B005A  bchg.b #0,$AD(a4)
 *   0B0060  rts
 *
 * Helper 0x004466:
 *   004466  move.w $46(a4),d0 ; move.w $4A(a4),d1 ; addi.w #0,d0 ; addi.w #-8,d1
 *   004476  jsr $0BD9F2
 *   00447C  move.w d0,$BE(a4) ; (a0)->$C0 ; 2(a0)->$C2 ; 4(a0)->$C4 ; 6(a0)->$C6
 *   004496  cmp.w $4A(a4),d0 ; beq $44B0 ; blt $44A8
 *   00449E  addi.l #$18000,$4A(a4) ; bra $44B0
 *   0044A8  subi.l #$10000,$4A(a4)
 *   0044B0  movem.l d0,-(a7) ; bsr $456E
 *   0044B8  cmp.w $C0(a4),d0 ; ble $44C2 ; move.w d0,$C0(a4)
 *   0044C2  bsr $4590 ; cmp.w $C2(a4),d0 ; bge $44D0 ; move.w d0,$C2(a4)
 *   0044D0  movem.l (a7)+,d0 ; rts */
#include "ea_auto.h"

/* 0x004466: map probe + floor step for the object at A4. */
static void h_004466(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x46u));   /* 0x004466 */
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x4Au));   /* 0x00446A */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0u));       /* 0x00446E */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 8u));       /* 0x004472 */

    push_long(m, r, 0x00447Cu);                         /* 0x004476 jsr $0BD9F2 */
    Ea_0BD9F2(m, r);

    wr16(m, a4 + 0xBEu, (uint16_t)r->d[0]);             /* 0x00447C */
    wr16(m, a4 + 0xC0u, rd16(m, r->a[0]));              /* 0x004480 */
    wr16(m, a4 + 0xC2u, rd16(m, r->a[0] + 2u));         /* 0x004484 */
    wr16(m, a4 + 0xC4u, rd16(m, r->a[0] + 4u));         /* 0x004488 */
    wr16(m, a4 + 0xC6u, rd16(m, r->a[0] + 6u));         /* 0x004490 */

    if ((uint16_t)r->d[0] == rd16(m, a4 + 0x4Au)) {     /* 0x004496 cmp.w / beq */
        /* 0x0044B0 */
    } else if ((int16_t)r->d[0] < (int16_t)rd16(m, a4 + 0x4Au)) {   /* 0x00449C blt */
        wr32(m, a4 + 0x4Au, rd32(m, a4 + 0x4Au) - 0x00010000u);     /* 0x0044A8 */
    } else {
        wr32(m, a4 + 0x4Au, rd32(m, a4 + 0x4Au) + 0x00018000u);     /* 0x00449E */
    }

    /* 0x0044B0 movem.l d0,-(a7): D0 is saved and restored at 0x0044D0. */
    {
        uint32_t saved = r->d[0];
        uint32_t sp = r->a[7] - 4u;

        r->a[7] = sp;
        wr32(m, sp, saved);
        push_long(m, r, 0x0044B8u);                     /* 0x0044B4 bsr $456E */
        Ea_00456E(m, r);
        if ((int16_t)r->d[0] > (int16_t)rd16(m, a4 + 0xC0u))        /* 0x0044B8 ble */
            wr16(m, a4 + 0xC0u, (uint16_t)r->d[0]);                 /* 0x0044BE */

        push_long(m, r, 0x0044C2u);                     /* 0x0044C2 bsr $4590 */
        Ea_004590(m, r);
        if ((int16_t)r->d[0] < (int16_t)rd16(m, a4 + 0xC2u))        /* 0x0044C6 bge */
            wr16(m, a4 + 0xC2u, (uint16_t)r->d[0]);                 /* 0x0044CC */

        r->d[0] = rd32(m, r->a[7]);                     /* 0x0044D0 movem.l (a7)+,d0 */
        r->a[7] += 4u;
    }
    r->a[7] += 4u;                                      /* 0x0044D4 rts */
}

int Ea_0B004C(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0B0050u);                         /* 0x0B004C jsr $4466.w */
    h_004466(m, r);

    wr16(m, r->a[4] + 0xACu, 0u);                       /* 0x0B0050 clr.w $AC(a4) */
    if (rd16(m, r->a[4] + 0xC4u) != 0u)                 /* 0x0B0054 tst.w / beq */
        wr8(m, r->a[4] + 0xADu, rd8(m, r->a[4] + 0xADu) ^ 0x01u);  /* 0x0B005A bchg.b */

    r->a[7] += 4u;                                      /* 0x0B0060 rts */
    return 0;
}
