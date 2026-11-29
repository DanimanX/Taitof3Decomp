/* ROM 0x0A8A08: one tick of the "elevator panel watched by the player" script.
 * It probes the actor's own position through 0x0045B2 (a solidity test at
 * (A4+0x46, A4+0x4A+1) via 0x0BD546/0x0BD516), and while that probe does not
 * report a negative result it lets the actor ride: the long velocity at
 * A4+0x68 is added to the actor's Y A4+0x4A and the velocity itself grows by
 * 0x800.  The negative-probe arm installs the fall/settle script 0x0A9486 at
 * A4+0x1C with the A4+0x34 block in A4+0x20 and clears A4+0x44: 0x0045B2
 * reports a negative word when the tile probe found a solid cell (the flag is
 * the N bit 0x0BD516's ext.w leaves, not the restored D0).  Both arms end in
 * the shared tail jump 0x003FDE = jmp ([$14,A4]). */
#include "ea_auto.h"

/* .w op on a data register: only the low word changes. */
static uint32_t setw(uint32_t reg, uint16_t v)
{
    return (reg & 0xFFFF0000u) | v;
}

/* ext.w / a word MOVEM load on the 68020: the word sign-extends to 32 bits. */
static uint32_t sext16(uint32_t v)
{
    return (uint32_t)(int32_t)(int16_t)(uint16_t)v;
}

/* cmp2.w: the value must sit inside the signed word pair (lo at addr, hi at
 * addr+2), both ends inclusive; carry is set when it is outside. */
static int cmp2_in(const f3mem_t *m, uint32_t addr, uint16_t v)
{
    return (int16_t)v >= (int16_t)rd16(m, addr)
        && (int16_t)v <= (int16_t)rd16(m, addr + 2u);
}

/* 0x0BD546 (with 0x0BD516 inlined): solidity probe for the point (D0.w,D1.w).
 * 0x0BD516 reads the map cell bit (bit 7 of the byte the row offset points at)
 * and leaves Z set when the cell is free.  0x0BD546 saves D0/D1 as words and a
 * word MOVEM load sign-extends them, so on return both hold the sign-extended
 * *input* words whatever the callee did.  A0 is left at the map cell when the
 * cell is solid or the point is outside the grid, and at the last object-list
 * record (or untouched when the count is negative) on the free path.
 * D0.w = 0 free, 1 body box, 2 extra box. */
static void h_BD546(const f3mem_t *m, uint32_t *d0p, uint32_t *d1p, uint32_t *a0p,
                    int *solidp)
{
    uint16_t x = (uint16_t)*d0p, y = (uint16_t)*d1p;
    int solid = 0;

    /* 0x0BD516 sub.w $998(a5),d0 ; asr.w #2 ; cmp.w $99c(a5),d0 ; bcc free */
    {
        int16_t sx = (int16_t)(uint16_t)(x - rd16(m, F3_A5 + 0x0998u));

        sx = (int16_t)(sx >> 2);
        if ((uint16_t)sx < rd16(m, F3_A5 + 0x099Cu)) {
            int16_t sy = (int16_t)(uint16_t)(y - rd16(m, F3_A5 + 0x099Au));

            sy = (int16_t)(sy >> 1);
            if ((uint16_t)sy < rd16(m, F3_A5 + 0x099Eu)) {
                uint32_t a0 = rd32(m, F3_A5 + 0x0994u);
                uint32_t bit = (uint32_t)(int32_t)sx;       /* 0x0BD52E ext.l d0 */

                /* 0x0BD534 adda.w (a0,d1.w*2),a0 : row bitmap */
                a0 = a0 + (uint32_t)(int32_t)(int16_t)rd16(m, a0 + (uint32_t)(int32_t)sy * 2u);
                *a0p = a0;                                  /* 0x0BD530/0x0BD534 */
                /* 0x0BD538 bftst (a0){D0:1}: bit `x cell` of the row bitmap,
                 * counted from the MSB of the addressed byte */
                solid = (rd8(m, a0 + (bit >> 3)) & (0x80u >> (bit & 7u))) != 0u;
            }
        }
    }
    /* 0x0BD54C movem.w (a7)+,d0-d1: both restore the sign-extended inputs.
     * MOVEM leaves CCR alone, so the N flag 0x0BD53E's ext.w set from the
     * 0xFFFF "solid" byte survives to the caller. */
    *d0p = sext16(x);
    *d1p = sext16(y);
    *solidp = solid;
    if (solid)
        return;                                             /* 0x0BD550 bne */

    /* 0x0BD552 tst.w $41b818 ; bmi -> moveq #0,d0, A0 untouched */
    {
        int16_t n = (int16_t)rd16(m, 0x41B818u);
        uint16_t d2;
        uint32_t a1 = 0x41B81Cu;

        if (n < 0) {
            *d0p = 0u;
            return;
        }
        d2 = (uint16_t)n;
        for (;;) {
            uint32_t rec = rd32(m, a1);                    /* 0x0BD56A movea.l (a1)+,a0 */

            a1 += 4u;
            *a0p = rec;
            /* 0x0BD56C/0x0BD574: body box */
            if (cmp2_in(m, rec + 0x34u, x) && cmp2_in(m, rec + 0x3Cu, y)) {
                *d0p = 1u;                                  /* 0x0BD5A6 moveq #1 */
                return;
            }
            /* 0x0BD57C tst.l $24(a0) ; 0x0BD582/0x0BD58A: extra box */
            if (rd32(m, rec + 0x24u) != 0u
                && cmp2_in(m, rec + 0x24u, x) && cmp2_in(m, rec + 0x2Cu, y)) {
                *d0p = 2u;                                  /* 0x0BD59E moveq #2 */
                return;
            }
            if (d2 == 0u)                                   /* 0x0BD592 dbra d2 */
                break;
            d2--;
        }
        *d0p = 0u;                                          /* 0x0BD59A moveq #0 */
    }
}

/* 0x0045B2: probe (A4+0x46, A4+0x4A+1) and fold the result to the 0/1/2 word
 * 0x0BD546 returned, or 0xFFFF when the point stands on a solid cell. */
static void h_45B2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0, d1;
    uint32_t a0 = r->a[0];
    int solid;

    /* 0x0045B2 move.w $46(a4),d0 ; 0x0045B6 move.w $4a(a4),d1 ;
     * 0x0045BA addq.w #1,d1 */
    d0 = setw(r->d[0], rd16(m, a4 + 0x46u));
    d1 = setw(r->d[1], (uint16_t)(rd16(m, a4 + 0x4Au) + 1u));
    /* 0x0045BC jsr $0bd546.l */
    h_BD546(m, &d0, &d1, &a0, &solid);
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;
    /* 0x0045C2 blt.w $45d6 -> move.w #$ffff,d0.  The branch tests the N flag
     * 0x0BD516 left behind (solid cell -> ext.w of 0xFFFF), not the restored
     * D0, so a solid tile reaches this arm even though D0 holds the point. */
    if (solid) {
        r->d[0] = setw(r->d[0], 0xFFFFu);
        return;
    }
    /* 0x0045C6 beq.w $45dc -> move.w #0,d0 */
    if ((uint16_t)r->d[0] == 0u) {
        r->d[0] = setw(r->d[0], 0u);
        return;
    }
    /* 0x0045CA cmpi.w #$2,d0 ; beq $45d4 ; bra $45e0: both keep D0 */
}

int Ea_0A8A08(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    /* 0x0A8A08 jsr $45b2.w */
    push_long(m, r, 0x0A8A0Cu);
    h_45B2(m, r);
    r->a[7] += 4u;                                     /* 0x0A8A0C: the rts popped it */
    /* 0x0A8A0C tst.w d0 ; 0x0A8A0E blt.b $a8a24 */
    if ((int16_t)(uint16_t)r->d[0] < 0) {
        /* 0x0A8A24 move.l #$a9486,$1c(a4) ; 0x0A8A2C lea.l $34(a4),a0 ;
         * 0x0A8A30 move.l a0,$20(a4) ; 0x0A8A34 clr.w $44(a4) */
        wr32(m, a4 + 0x1Cu, 0x000A9486u);
        r->a[0] = a4 + 0x34u;
        wr32(m, a4 + 0x20u, r->a[0]);
        wr16(m, a4 + 0x44u, 0u);
    } else {
        /* 0x0A8A10 move.l $68(a4),d0 ; 0x0A8A14 add.l d0,$4a(a4) ;
         * 0x0A8A18 addi.l #$800,$68(a4) */
        r->d[0] = rd32(m, a4 + 0x68u);
        wr32(m, a4 + 0x4Au, rd32(m, a4 + 0x4Au) + r->d[0]);
        wr32(m, a4 + 0x68u, rd32(m, a4 + 0x68u) + 0x00000800u);
    }
    /* 0x0A8A20 / 0x0A8A38 jmp $3fde.w (the cap stops at the dispatch) */
    return 0;
}
