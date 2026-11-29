/* ROM 0x14397A: repaint four background tile rows of the current elevator
 * car (each an 0xE6+1-word run of one constant word, written upwards or
 * downwards depending on the word at A5-0x7EC2), hold seven kernel tasks
 * with TRAP #8 and seed the eight word counters at A5-0x7F12..A5-0x7EF6.
 *
 *   14397A  move.w d1,(a0)+ ; 14397C dbra d0,$14397A
 *           caller-relative run: the caller's D0.w+1 words of D1.w go from
 *           the caller's A0 (pair 0 enters with A0=0x12F5C, i.e. into ROM)
 *   143980  bra.w $143998        skips 0x143984 (A0=0x62B7D0, one word of
 *                                0x100C), reachable only by an outside jump
 *   143998 / 1439CC / 143A00 / 143A34   tst.w A5-0x7EC2 ; bne.w -> mirrored
 *           (downward) path
 *   143A68..143AAC  move.l #mask,-(a7) ; trap #8 ; addq.l #4,a7  (x7: masks
 *                   8, 0x10, 0x20, 0x40, 0x80, 0x100, 0x400)
 *   143AAE..143AD8  move.w #1/1/0/0/0/0/0/0, A5-0x7F12..A5-0x7EF6
 *   143ADE  rts
 *
 * The routine does not yield: the TRAP #8 vector (0xA0 -> 0x001606) only
 * blocks the tasks named in the pushed mask and ends with rte, so a call runs
 * from entry to rts in one segment.  The earlier whole-call capture only
 * showed a frame advance because the VBlank IRQ preempts the long fill loops;
 * capturing with SEG=1 and F3_NOIRQ=1 keeps the post state free of
 * frame-boundary writes:
 *
 *   env F3_GAME=elvactr F3_FRAMEVAR=400142 F3_GFX=1 F3_SPR=1 F3_DPRAM=1 \
 *       F3_EXITPC=1 F3_NOIRQ=1 F3_MAXFRAMES=1500 F3_INJECT=14397A \
 *       F3_INJECT_AT=0105B8 scripts/capture_fn.sh 14397A ret 20 \
 *       elvactr/work/ram/fn_14397A P_play3500
 *
 * Row fills, in this order (base when A5-0x7EC2 == 0 / != 0):
 *   row1  0x2C00, 0xE6+1 words  @ 0x620E32 (up)   / 0x620FCE (down)
 *   row2  0x0000, 1 word        @ 0x624430 (up)   / 0x6245D0 (down)
 *   row3  0x0000, 1 word        @ 0x624630 (up)   / 0x6247D0 (down)
 *   row4  0x1000, 0xE6+1 words  @ 0x620032 (up)   / 0x6201CE (down)
 *
 * Leaving D0.w = 0xFFFF (the last dbra), D1.w = 0x1000, A0 = 0x620200 on the
 * up path (0x620032 + 0xE7*2) and every other register as at entry; the rts
 * pops the return address, so A7 ends at entry SP + 4. */

#include "ea_auto.h"

/* TRAP #8 (vector 0xA0 -> ROM 0x001606), the kernel "hold": drop the caller's
 * own slot bit from the pushed mask and, for every other set bit n, OR
 * 0x40000000|(1<<slot) into the long at 0x400300+4n (task status: when bit 30
 * was clear it first keeps only bit 29) and into the word at 0x400380+2n
 * (pending mask).  Every register is saved and restored.
 *
 *   001606  ori.w #$700,SR         ; 00160A  movem.l {D0 D1 D2 A3 A4},-(SP)
 *   00160E  D2 = word A5-0x7D0E (the caller's slot)
 *   001612  cmpi.w #$F,D2 ; bhi -> 0x1656 (done)
 *   00161A  D0 = long 0x1C(A7) (the mask the caller pushed above the frame)
 *   00161E  bclr.b D2,D0           ; on a data register: bit D2&31, 32 bits
 *   001620  clr.l D1 ; bset.b D2,D1 ; bset.b #$1E,D1
 *   001628  A3 = A5-0x7C80 (0x400380), A4 = A5-0x7D00 (0x400300)
 *   001630  loop: lsr.l #1,D0 ; bcs body ; beq done ; bra advance
 *   001638  body: D2 = (A4) ; btst.b #$1E,D2 ; bne keep
 *   001640        andi.l #$20000000,D2 ; keep: D2 |= D1 ; (A4) = D2
 *   00164A        word(A3) |= D1.w
 *   001650  advance: A3 += 2 ; A4 += 4 ; bra loop
 *   001656  done: movem.l (SP)+,{D0 D1 D2 A3 A4} ; rte                        */
static void s_trap8_hold(const f3mem_t *m, uint32_t a5, uint32_t mask)
{
    uint32_t a3 = a5 - 0x7C80u, a4 = a5 - 0x7D00u;    /* 0x001628..0x00162C */
    uint32_t d0, d1;
    uint16_t slot = rd16(m, a5 - 0x7D0Eu);            /* 0x00160E */

    if (slot > 15u)                                   /* 0x001612..0x001616 bhi */
        return;
    d0 = mask & ~(1u << (slot & 31u));                /* 0x00161E bclr.b D2,D0 */
    d1 = (1u << (slot & 31u)) | 0x40000000u;          /* 0x001620..0x001624 */

    for (;;) {
        int carry = (d0 & 1u) != 0u;                  /* 0x001630 lsr.l #1,D0 */

        d0 >>= 1u;
        if (carry) {                                  /* 0x001632 bcs.b */
            uint32_t d2 = rd32(m, a4);                /* 0x001638 move.l (A4) */
            if ((d2 & 0x40000000u) == 0u)             /* 0x00163A btst.b #$1E */
                d2 &= 0x20000000u;                    /* 0x001640 andi.l */
            wr32(m, a4, d2 | d1);                     /* 0x001646..0x001648 */
            wr16(m, a3, (uint16_t)(rd16(m, a3) | (uint16_t)d1)); /* 0x00164A..0x00164E */
        } else if (d0 == 0u) {
            return;                                   /* 0x001634 beq.b */
        }
        a3 += 2u;                                     /* 0x001650 addq.w #2,A3 */
        a4 += 4u;                                     /* 0x001652 addq.l #4,A4 */
    }
}

/* One dbra run: move.w #n,D0 ; [move.w #v,D1] ; n+1 x move.w D1,(A0)+
 * (0x30C1, ascending) or move.w D1,-(A0) (0x3101, descending) @ start ; dbra.
 * Leaves D0.w = 0xFFFF and A0 one word past the last word written. */
static void s_fill(const f3mem_t *m, f3regs_t *r, uint32_t start, uint16_t n,
                   uint16_t v, int desc, int set_d1)
{
    uint32_t i;

    if (set_d1)
        r->d[1] = set_word(r->d[1], v);               /* move.w #v,D1 */
    for (i = 0; i <= (uint32_t)n; i++) {
        if (!desc)
            wr16(m, start + 2u * i, v);               /* move.w D1,(A0)+ */
        else
            wr16(m, start - 2u - 2u * i, v);          /* move.w D1,-(A0) */
    }
    r->a[0] = desc ? start - 2u * ((uint32_t)n + 1u)
                   : start + 2u * ((uint32_t)n + 1u);
    r->d[0] = set_word(r->d[0], 0xFFFFu);             /* 0x14397C dbra leaves -1 */
}

int Ea_14397A(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    /* 0x14397A move.w D1,(A0)+ ; 0x14397C dbra D0,$14397A.  Then 0x143980
     * bra.w $143998, so 0x143984 (lea 0x62B7D0 / one word of 0x100C) never
     * runs on this path.  Pair 0 enters with A0=0x12F5C, into ROM. */
    s_fill(m, r, r->a[0], (uint16_t)r->d[0], (uint16_t)r->d[1], 0, 0);

    /* Row 1, 0x2C00 (0x143998 tst.w A5-0x7EC2 ; 0x14399C bne.w $1439B8). */
    if (rd16(m, a5 - 0x7EC2u) == 0u)
        s_fill(m, r, 0x00620E32u, 0x00E6u, 0x2C00u, 0, 1); /* 0x1439A0..0x1439B4 */
    else
        s_fill(m, r, 0x00620FCEu, 0x00E6u, 0x2C00u, 1, 1); /* 0x1439B8..0x1439C8 */

    /* Row 2, one zero word (0x1439CC tst.w ; 0x1439D0 bne.w $1439EC). */
    if (rd16(m, a5 - 0x7EC2u) == 0u)
        s_fill(m, r, 0x00624430u, 0x0000u, 0x0000u, 0, 1); /* 0x1439D4..0x1439E8 */
    else
        s_fill(m, r, 0x006245D0u, 0x0000u, 0x0000u, 1, 1); /* 0x1439EC..0x1439FC */

    /* Row 3, one zero word (0x143A00 tst.w ; 0x143A04 bne.w $143A20). */
    if (rd16(m, a5 - 0x7EC2u) == 0u)
        s_fill(m, r, 0x00624630u, 0x0000u, 0x0000u, 0, 1); /* 0x143A08..0x143A1C */
    else
        s_fill(m, r, 0x006247D0u, 0x0000u, 0x0000u, 1, 1); /* 0x143A20..0x143A30 */

    /* Row 4, 0x1000 (0x143A34 tst.w ; 0x143A38 bne.w $143A54).  Ascending
     * leaves A0 = 0x620032 + 0xE7*2 = 0x620200. */
    if (rd16(m, a5 - 0x7EC2u) == 0u)
        s_fill(m, r, 0x00620032u, 0x00E6u, 0x1000u, 0, 1); /* 0x143A3C..0x143A50 */
    else
        s_fill(m, r, 0x006201CEu, 0x00E6u, 0x1000u, 1, 1); /* 0x143A54..0x143A64 */

    /* 0x143A68..0x143AAC: seven move.l #mask,-(A7) ; trap #8 ; addq.l #4,A7
     * groups.  The pushed mask stays at SP-4 as the ROM leaves it and SP is
     * back where it was after each addq. */
    push_long(m, r, 0x00000008u); s_trap8_hold(m, a5, 0x00000008u); r->a[7] += 4u;
    push_long(m, r, 0x00000010u); s_trap8_hold(m, a5, 0x00000010u); r->a[7] += 4u;
    push_long(m, r, 0x00000020u); s_trap8_hold(m, a5, 0x00000020u); r->a[7] += 4u;
    push_long(m, r, 0x00000040u); s_trap8_hold(m, a5, 0x00000040u); r->a[7] += 4u;
    push_long(m, r, 0x00000080u); s_trap8_hold(m, a5, 0x00000080u); r->a[7] += 4u;
    push_long(m, r, 0x00000100u); s_trap8_hold(m, a5, 0x00000100u); r->a[7] += 4u;
    push_long(m, r, 0x00000400u); s_trap8_hold(m, a5, 0x00000400u); r->a[7] += 4u;

    /* 0x143AAE..0x143AD8: seed the eight word counters. */
    wr16(m, a5 - 0x7F12u, 0x0001u);                   /* 0x143AAE */
    wr16(m, a5 - 0x7F0Eu, 0x0001u);                   /* 0x143AB4 */
    wr16(m, a5 - 0x7F0Au, 0x0000u);                   /* 0x143ABA */
    wr16(m, a5 - 0x7F06u, 0x0000u);                   /* 0x143AC0 */
    wr16(m, a5 - 0x7F02u, 0x0000u);                   /* 0x143AC6 */
    wr16(m, a5 - 0x7EFEu, 0x0000u);                   /* 0x143ACC */
    wr16(m, a5 - 0x7EFAu, 0x0000u);                   /* 0x143AD2 */
    wr16(m, a5 - 0x7EF6u, 0x0000u);                   /* 0x143AD8 */

    r->pc = rd32(m, r->a[7]);                         /* 0x143ADE rts */
    r->a[7] += 4u;
    return 0;
}
