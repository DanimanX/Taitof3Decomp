/* ROM 0x0C6406: the ADD-run writer of the tile-stamp decoder that starts at
 * 0x0C63B4 -- the loop body the run-length path jumps into (its 0x0C6412
 * `dbra d3,$c6406` re-enters here), entered with D5 = the current tile,
 * D4 = the delta, D3 = remaining run cells, D1 = the column counter and
 * D0 = the tile cursor whose bits 12..8 hold D1's low 5 bits.  It stores one
 * long per cell at (A0,D0.W), then returns to the shared cell counter 0x0C63DE:
 *
 *   0C6406  add.w d4,d5 ; bfins d1,d0{19:5}
 *   0C640C  addq.w #1,d1 ; move.l d5,(a0,d0.w) ; dbra d3,$c6406
 *   0C6416  bra $c63de -> 0C63DE dbra d2,$c63c8 (the per-cell loop of 0x0C63B4)
 *   0C63C8  bfins d1,d0{19:5} ; move.w (a1)+,d3 ; btst.b #$d,d3
 *   0C63D2  bne $c63e8 -> run path: word bits 12..10 pick a handler in the ROM
 *           table at 0x0C642A, the low byte is the run length; handlers
 *           0x0C644A..0x0C647C, the pattern-1 handler (0x0C6472) rewrites its
 *           return slot so the run continues in the XOR loop at 0x0C6418
 *   0C63D4..0C63DA  whole-tile path: swap d3, D1++, next word, one store
 *   dbra d2 -> 0C63E2 movem.l (a7)+,d5/a3 ; 0C63E6 rts
 *
 * An entry at 0x0C6406 never ran 0x0C63B4's prologue, so that movem reloads
 * D5/A3 from the caller's stack and the rts pops the return address. */
#include "ea_auto.h"

/* bfins d1,d0{19:5}: insert D1.w[4..0] into D0 bits 12..8 (offset from bit 31). */
static uint32_t bf_ins_d0(uint32_t d0, uint32_t d1)
{
    return (d0 & ~0x1F00u) | ((d1 & 0x1Fu) << 8);
}

/* (A0,D0.W) with the index sign-extended from the low word. */
static uint32_t cursor(uint32_t a0, uint32_t d0)
{
    return a0 + (uint32_t)(int32_t)(int16_t)(uint16_t)d0;
}

int Ea_0C6406(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];
    uint32_t d4 = r->d[4], d5 = r->d[5];
    uint32_t a0 = r->a[0], a1 = r->a[1], a2 = r->a[2];
    uint32_t a3;
    uint32_t sp = r->a[7];
    uint32_t cnt, a3v, back;

    /* 0x0C6406..0x0C6412: D3+1 cells, D5 += D4 between cells */
    for (;;) {
        d5 = (d5 & 0xFFFF0000u) | ((d5 + d4) & 0xFFFFu);     /* 0C6406 add.w d4,d5 */
        d0 = bf_ins_d0(d0, d1);                              /* 0C6408 bfins d1,d0{19:5} */
        d1 = (d1 & 0xFFFF0000u) | ((d1 + 1u) & 0xFFFFu);     /* 0C640C addq.w #1,d1 */
        wr32(m, cursor(a0, d0), d5);                         /* 0C640E move.l d5,(a0,d0.w) */
        d3 = (d3 & 0xFFFF0000u) | ((d3 - 1u) & 0xFFFFu);     /* 0C6412 dbra d3,$c6406 */
        if ((d3 & 0xFFFFu) == 0xFFFFu)
            break;
    }

    /* 0x0C6416 bra 0x0C63DE: the per-cell counter loop of 0x0C63B4 */
    for (;;) {
        d2 = (d2 & 0xFFFF0000u) | ((d2 - 1u) & 0xFFFFu);     /* 0C63DE dbra d2,$c63c8 */
        if ((d2 & 0xFFFFu) == 0xFFFFu)
            break;                                           /* 0C63E2 movem.l / rts */

        d0 = bf_ins_d0(d0, d1);                              /* 0C63C8 bfins */
        d3 = (d3 & 0xFFFF0000u) | rd16(m, a1);               /* 0C63CC move.w (a1)+,d3 */
        a1 += 2u;

        if ((d3 & 0x2000u) != 0u) {                          /* 0C63CE btst.b #$d,d3 */
            /* 0C63E8 move.w d3,d4 ; andi.w #$ff,d3 ; subq.w #1,d3 ; sub.w d3,d2 */
            cnt = ((d3 & 0xFFu) - 1u) & 0xFFFFu;
            d4 = (d4 & 0xFFFF0000u) | (d3 & 0xFFFFu);
            d3 = (d3 & 0xFFFF0000u) | cnt;
            d2 = (d2 & 0xFFFF0000u) | ((d2 - cnt) & 0xFFFFu);
            /* 0C63F2 lsr.w #$8,d4 ; andi.w #$1c,d4 ; 0C63F8 movea.l (a2,d4.w),a3 */
            d4 = (d4 & 0xFFFF0000u) | ((d4 >> 8) & 0x1Cu);
            a3v = rd32(m, a2 + (uint32_t)(int32_t)(int16_t)(uint16_t)d4);
            a3 = a3v;
            /* 0C63FC pea.l $c640c(pc) ; 0C6400 pea.l $c641e(pc) ; 0C6404 jmp (a3) */
            push_long(m, r, 0x0C640Cu);
            push_long(m, r, 0x0C641Eu);

            switch (a3v) {
            case 0x0C644Au:                                  /* 0C644A moveq #0,d5 ; moveq #0,d4 */
                d5 = 0u;
                d4 = 0u;
                back = 0x0C640Cu;
                break;
            case 0x0C6452u:                                  /* 0C6452 move.l (a1)+,d5 ; moveq #0,d4 */
                d5 = rd32(m, a1);
                a1 += 4u;
                d4 = 0u;
                back = 0x0C640Cu;
                break;
            case 0x0C645Au:                                  /* 0C645A move.l (a1)+,d5 ; moveq #1,d4 */
                d5 = rd32(m, a1);
                a1 += 4u;
                d4 = 1u;
                back = 0x0C640Cu;
                break;
            case 0x0C6462u:                                  /* 0C6462 move.l (a1)+,d5 ; moveq #-1,d4 */
                d5 = rd32(m, a1);
                a1 += 4u;
                d4 = 0xFFFFFFFFu;
                back = 0x0C640Cu;
                break;
            case 0x0C646Au:                                  /* 0C646A move.w (a1)+,d4 ; move.l (a1)+,d5 */
                d4 = (d4 & 0xFFFF0000u) | rd16(m, a1);
                a1 += 2u;
                d5 = rd32(m, a1);
                a1 += 4u;
                back = 0x0C640Cu;
                break;
            case 0x0C6472u:                                  /* 0C6472 .. ; 0C6476 move.l (a7),$4(a7) */
                d4 = (d4 & 0xFFFF0000u) | rd16(m, a1);
                a1 += 2u;
                d5 = rd32(m, a1);
                a1 += 4u;
                wr32(m, r->a[7] + 4u, 0x0C641Eu);            /* 0C6476 move.l (a7),$4(a7) */
                back = 0x0C641Eu;
                break;
            default:
                /* jmp (a3) leaves the translated table: not decompiled */
                r->a[7] = sp;
                return -1;
            }
            r->a[7] += 8u;                                   /* addq.w #4,a7 ; rts pops the other */

            /* 0C640C: first cell of the run, then 0C6406 / 0C6418 at the top */
            d1 = (d1 & 0xFFFF0000u) | ((d1 + 1u) & 0xFFFFu);
            wr32(m, cursor(a0, d0), d5);
            for (;;) {
                d3 = (d3 & 0xFFFF0000u) | ((d3 - 1u) & 0xFFFFu); /* 0C6412/0C6424 dbra d3 */
                if ((d3 & 0xFFFFu) == 0xFFFFu)
                    break;
                if (back == 0x0C640Cu)
                    d5 = (d5 & 0xFFFF0000u) | ((d5 + d4) & 0xFFFFu); /* 0C6406 add.w d4,d5 */
                else
                    d5 = (d5 & 0xFFFF0000u) | ((d5 ^ d4) & 0xFFFFu); /* 0C6418 eor.w d4,d5 */
                d0 = bf_ins_d0(d0, d1);                      /* 0C6408/0C641A bfins d1,d0{19:5} */
                d1 = (d1 & 0xFFFF0000u) | ((d1 + 1u) & 0xFFFFu); /* 0C640C/0C641E addq.w #1,d1 */
                wr32(m, cursor(a0, d0), d5);                 /* 0C640E/0C6420 move.l d5,(a0,d0.w) */
            }
            continue;                                        /* 0C6416/0C6428 bra 0x0C63DE */
        }

        /* 0C63D4..0C63DA: one whole tile straight from the stream */
        d3 = (d3 << 16) | (d3 >> 16);                        /* swap d3 */
        d1 = (d1 & 0xFFFF0000u) | ((d1 + 1u) & 0xFFFFu);     /* 0C63D6 addq.w #1,d1 */
        d3 = (d3 & 0xFFFF0000u) | rd16(m, a1);               /* 0C63D8 move.w (a1)+,d3 */
        a1 += 2u;
        wr32(m, cursor(a0, d0), d3);                         /* 0C63DA move.l d3,(a0,d0.w) */
    }

    /* 0C63E2 movem.l (a7)+,d5/a3 reloads the pair 0x0C63B4 saved; an entry at
     * 0C6406 never pushed it, so those two words come from the caller's stack
     * and 0C63E6 rts pops the return address. */
    d5 = rd32(m, sp);
    a3 = rd32(m, sp + 4u);

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = d4;
    r->d[5] = d5;
    r->a[1] = a1;
    r->a[3] = a3;
    r->a[7] = sp + 4u;
    return 0;
}
