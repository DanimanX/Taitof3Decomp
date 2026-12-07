/* ROM 0x0C6418: the XOR-run writer of the tile-stamp loop that starts at
 * 0x0C63B4. Entry here is at the loop tail:
 *
 *   0C6418  eor.w d4,d5 ; bfins d1,d0{19:5} ; addq.w #1,d1
 *           move.l d5,(a0,d0.w) ; dbra d3,0C6418
 *   0C6428  bra 0C63DE
 *
 * and 0C63DE is the shared cell counter of the 0C63B4 routine: dbra d2 over a
 * word stream at (A1)+ (flag bit 0x20 selects an op from the long table at
 * A2), then its movem.l (a7)+,d5/a3 / rts.  Each stored cell takes the next
 * D1.w index through bfins d1,d0{19:5} -- the bitfield offset counts from
 * bit 31, so the field is d0 bits 12..8, i.e. the byte offset of the cell
 * inside the 256-cell row the (A0,D0.W) cursor walks. */
#include "ea_auto.h"

/* bfins d1,d0{19:5}: insert D1.w[4..0] into D0 bits 12..8. */
static uint32_t bf_ins_d0(uint32_t d0, uint32_t d1)
{
    return (d0 & ~0x1F00u) | ((d1 & 0x1Fu) << 8);
}

/* (A0,D0.W) with the index sign-extended from the low word. */
static uint32_t cursor(uint32_t a0, uint32_t d0)
{
    return a0 + (uint32_t)(int32_t)(int16_t)(uint16_t)d0;
}

int Ea_0C6418(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];
    uint32_t d4 = r->d[4], d5 = r->d[5];
    uint32_t a0 = r->a[0], a1 = r->a[1], a2 = r->a[2];
    uint32_t a3;
    uint32_t sp = r->a[7];

    /* 0x0C6418..0x0C6426: xor-fill D3+1 cells with D5 (D5 ^= D4 each cell) */
    for (;;) {
        d5 = (d5 & 0xFFFF0000u) | ((d5 ^ d4) & 0xFFFFu);     /* 0C6418 eor.w d4,d5 */
        d0 = bf_ins_d0(d0, d1);                              /* 0C641A bfins d1,d0{19:5} */
        d1 = (d1 & 0xFFFF0000u) | ((d1 + 1u) & 0xFFFFu);     /* 0C641E addq.w #1,d1 */
        wr32(m, cursor(a0, d0), d5);                         /* 0C6420 move.l d5,(a0,d0.w) */
        d3 = (d3 & 0xFFFF0000u) | ((d3 - 1u) & 0xFFFFu);     /* 0C6424 dbra d3 */
        if ((d3 & 0xFFFFu) == 0xFFFFu)
            break;
    }

    /* 0x0C6428 bra 0x0C63DE: the routine's per-cell counter loop */
    for (;;) {
        d2 = (d2 & 0xFFFF0000u) | ((d2 - 1u) & 0xFFFFu);     /* 0C63DE dbra d2 */
        if ((d2 & 0xFFFFu) == 0xFFFFu)
            break;                                           /* 0C63E2 movem.l / rts */

        d0 = bf_ins_d0(d0, d1);                              /* 0C63C8 bfins */
        d3 = (d3 & 0xFFFF0000u) | rd16(m, a1);               /* 0C63CC move.w (a1)+,d3 */
        a1 += 2u;

        if (d3 & 0x2000u) {                                  /* 0C63CE btst.b #$d,d3 (Dn: bit 13 mod 32) */
            uint32_t a3v, cnt, back;

            /* 0C63E8: op byte of the data word -> handler in the A2 table */
            d4 = (d4 & 0xFFFF0000u) | (d3 & 0xFFFFu);        /* 0C63E8 move.w d3,d4 */
            cnt = ((d3 & 0xFFu) - 1u) & 0xFFFFu;             /* 0C63EA..0C63EE */
            d3 = (d3 & 0xFFFF0000u) | cnt;
            d2 = (d2 & 0xFFFF0000u) | ((d2 - cnt) & 0xFFFFu); /* 0C63F0 sub.w d3,d2 */
            d4 = (d4 & 0xFFFF0000u) | (((d4 >> 8) & 0x1Cu));  /* 0C63F2 lsr.w #8 ; andi.w #$1c */
            a3v = rd32(m, a2 + (d4 & 0xFFFFu));              /* 0C63F8 movea.l (a2,d4.w),a3 */
            /* 0C63FC pea $0c640c ; 0C6400 pea $0c641e */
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
                back = 0x0C641Eu;
                break;
            default:
                /* jmp (a3) leaves the translated table: not decompiled */
                r->a[7] = sp;
                return -1;
            }
            r->a[7] = sp;                                    /* addq.w #4,a7 ; rts */

            if (back == 0x0C640Cu) {
                /* 0C640C: first cell of the run, then 0C6406 add.w d4,d5 */
                d1 = (d1 & 0xFFFF0000u) | ((d1 + 1u) & 0xFFFFu);
                wr32(m, cursor(a0, d0), d5);
                for (;;) {
                    d3 = (d3 & 0xFFFF0000u) | ((d3 - 1u) & 0xFFFFu); /* 0C6412 dbra d3 */
                    if ((d3 & 0xFFFFu) == 0xFFFFu)
                        break;
                    d5 = (d5 & 0xFFFF0000u) | ((d5 + d4) & 0xFFFFu); /* 0C6406 */
                    d0 = bf_ins_d0(d0, d1);                      /* 0C6408 */
                    d1 = (d1 & 0xFFFF0000u) | ((d1 + 1u) & 0xFFFFu);
                    wr32(m, cursor(a0, d0), d5);                 /* 0C640E */
                }
            } else {
                /* 0C641E: first cell of the run, then 0C6418 eor.w d4,d5 */
                d1 = (d1 & 0xFFFF0000u) | ((d1 + 1u) & 0xFFFFu);
                wr32(m, cursor(a0, d0), d5);
                for (;;) {
                    d3 = (d3 & 0xFFFF0000u) | ((d3 - 1u) & 0xFFFFu); /* 0C6424 dbra d3 */
                    if ((d3 & 0xFFFFu) == 0xFFFFu)
                        break;
                    d5 = (d5 & 0xFFFF0000u) | ((d5 ^ d4) & 0xFFFFu); /* 0C6418 */
                    d0 = bf_ins_d0(d0, d1);                      /* 0C641A */
                    d1 = (d1 & 0xFFFF0000u) | ((d1 + 1u) & 0xFFFFu);
                    wr32(m, cursor(a0, d0), d5);                 /* 0C6420 */
                }
            }
            continue;                                        /* 0C6416/0C6428 bra 0x0C63DE */
        }

        /* 0C63D4: one cell straight from the stream (two words) */
        d3 = (d3 << 16) | (d3 >> 16);                        /* swap d3 */
        d1 = (d1 & 0xFFFF0000u) | ((d1 + 1u) & 0xFFFFu);     /* 0C63D6 addq.w #1,d1 */
        d3 = (d3 & 0xFFFF0000u) | rd16(m, a1);               /* 0C63D8 move.w (a1)+,d3 */
        a1 += 2u;
        wr32(m, cursor(a0, d0), d3);                         /* 0C63DA move.l d3,(a0,d0.w) */
    }

    /* 0C63E2 movem.l (a7)+,d5/a3 restores the 0C63B4 frame's saved pair; an
     * entry at 0C6418 never pushed it, so those two words come from the
     * caller's stack, then 0C63E6 rts pops the return address. */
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
    r->a[7] = sp + 12u;                                      /* 0C63E2 movem pops 8, 0C63E6 rts 4 */
    return 0;
}
