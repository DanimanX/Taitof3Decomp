/* ROM 0x0C64E8: body of the 22-row tile-row decoder of 0x0C647E, entered with
 * D3 = the run length-1, D4 = the delta, D5 = the current tile, D0.w = the tile
 * counter, D1.w = the destination step (bits 7..2 = the column, reloaded by the
 * `bfins d0,d1{24:6}` after every store), A0 = destination ring, A1 = the coded
 * stream, A2 = the decode table at 0x0C642A.
 *
 *   0C64E8  addq.w #1,d0 ; move.l d5,(a0,d1.w) ; dbra d3,0C64E2   (xor run)
 *   0C64E2  eor.w d4,d5 ; bfins d0,d1{24:6}
 *   0C64F2  bra 0C64A8                                           -> the row loop
 *   0C64A8  dbra d2,0C6492 ; 0C64AC movem.l (a7)+,d5/a3 ; 0C64B0 rts
 *   0C6492  bfins ; cmd=(a1)+ ; bit13 set -> the 0C64B2 run path,
 *           clear -> 0C649E swap/addq/(a1)+/store (one plain column)
 *   0C64B2  d4=cmd ; d3=(cmd&0xFF)-1 ; d2-=d3 ; d4=(cmd>>8)&0x1C ;
 *           a3=(a2,d4.w) ; pea 0C64D6 ; pea 0C64E8 ; jmp (a3)
 *
 * A3 is one of the table handlers 0x0C642A (644A, 6472, 6452, 6452, 645A, 6462,
 * 646A, 646A) reached with the two peas on the stack: each handler pops one with
 * `addq.w #4,a7` and returns through the other, so 0x0C644A/0C6452/0C645A/
 * 0C6462/0C646A land on 0x0C64D6 (the add-run loop) and 0x0C6472 rewrites the
 * surviving slot with `move.l (a7),4(a7)` to land on 0x0C64E8 (the xor-run loop,
 * which is where this entry starts).
 *
 *   0C64D0  add.w d4,d5 ; bfins d0,d1{24:6}
 *   0C64D6  addq.w #1,d0 ; move.l d5,(a0,d1.w) ; dbra d3,0C64D0
 *   0C64E0  bra 0C64A8
 *
 * The movem at 0x0C64AC + the rts pop 12 bytes: the 0x0C647E prologue's d5/a3
 * save is not repeated at this entry, so SP ends at entry SP + 12.
 */
#include "ea_auto.h"

/* 0C64E4 / 0C64D2 / 0x0C6492 bfins d0,d1{24:6}: D1 bits 7..2 = D0 bits 5..0. */
static uint32_t s_ins_row(uint32_t d0, uint32_t d1)
{
    return (d1 & ~0x000000FCu) | ((d0 & 0x3Fu) << 2);
}

/* (a0,d1.w): the low word of D1, sign extended. */
static uint32_t s_ring(uint32_t a0, uint32_t d1)
{
    return a0 + (uint32_t)(int32_t)(int16_t)(uint16_t)d1;
}

int Ea_0C64E8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];
    uint32_t d4 = r->d[4], d5 = r->d[5];
    uint32_t a0 = r->a[0], a1 = r->a[1], a2 = r->a[2], a3 = r->a[3];
    uint32_t sp = r->a[7];
    uint16_t cmd;
    int add_run = 0;                 /* 0 = the 0C64E8 xor loop, 1 = the 0C64D0 add loop */

    for (;;) {
        /* 0C64E8/0C64E2 and 0C64D6/0C64D0: one run of d3+1 columns. */
        for (;;) {
            d0 = set_word(d0, (uint16_t)((uint16_t)d0 + 1u));          /* addq.w #1,d0 */
            wr32(m, s_ring(a0, d1), d5);                               /* move.l d5,(a0,d1.w) */
            d3 = set_word(d3, (uint16_t)((uint16_t)d3 - 1u));          /* dbra d3 */
            if ((uint16_t)d3 == 0xFFFFu)
                break;
            if (add_run)                                               /* 0C64D0 add.w d4,d5 */
                d5 = set_word(d5, (uint16_t)((uint16_t)d5 + (uint16_t)d4));
            else                                                       /* 0C64E2 eor.w d4,d5 */
                d5 = set_word(d5, (uint16_t)((uint16_t)d5 ^ (uint16_t)d4));
            d1 = s_ins_row(d0, d1);                                    /* bfins d0,d1{24:6} */
        }

        /* 0C64F2 / 0C64E0 bra 0C64A8: the 22-row loop. */
        for (;;) {
            d2 = set_word(d2, (uint16_t)((uint16_t)d2 - 1u));           /* 0C64A8 dbra d2 */
            if ((uint16_t)d2 == 0xFFFFu)
                goto done;
            d1 = s_ins_row(d0, d1);                                    /* 0C6492 bfins */
            cmd = rd16(m, a1);                                         /* 0C6496 move.w (a1)+,d3 */
            a1 += 2u;
            d3 = set_word(d3, cmd);
            if ((cmd & 0x2000u) == 0u) {                               /* 0C6498 btst #13 */
                /* 0C649E..0C64A4 one plain column: the swap only survives in
                 * the high word, the move.w after it replaces the low one. */
                d3 = (d3 & 0x0000FFFFu) | (cmd << 16);
                d0 = set_word(d0, (uint16_t)((uint16_t)d0 + 1u));       /* 0C64A0 addq.w #1,d0 */
                cmd = rd16(m, a1);                                      /* 0C64A2 move.w (a1)+,d3 */
                a1 += 2u;
                d3 = set_word(d3, cmd);
                wr32(m, s_ring(a0, d1), d3);                            /* 0C64A4 move.l d3,(a0,d1.w) */
                continue;                                               /* 0C64A8 */
            }

            /* 0C64B2: run-length command. */
            d4 = set_word(d4, cmd);                                     /* move.w d3,d4 */
            d3 = set_word(d3, (uint16_t)((cmd & 0xFFu) - 1u));           /* andi.w #$ff / subq.w #1 */
            d2 = set_word(d2, (uint16_t)((uint16_t)d2 - (uint16_t)d3));  /* sub.w d3,d2 */
            d4 = set_word(d4, (uint16_t)(((cmd >> 8) & 0x1Cu)));         /* lsr.w #8 / andi.w #$1c */
            a3 = rd32(m, a2 + (uint32_t)(int32_t)(int16_t)(uint16_t)d4); /* movea.l (a2,d4.w),a3 */

            /* 0C64C6 pea 0C64D6 ; 0C64CA pea 0C64E8 ; 0C64CE jmp (a3): the
             * handler's addq.w #4,rts consumes the first slot (0C64D6), or for
             * 0C6472 its move.l (a7),4(a7) sends the rts to 0C64E8 instead. */
            add_run = 1;
            switch (a3) {
            case 0x0C644Au:                                             /* moveq #0,d5 ; moveq #0,d4 */
                d5 = 0u;
                d4 = 0u;
                break;
            case 0x0C6452u:                                             /* move.l (a1)+,d5 ; moveq #0,d4 */
                d5 = rd32(m, a1);
                a1 += 4u;
                d4 = 0u;
                break;
            case 0x0C645Au:                                             /* move.l (a1)+,d5 ; moveq #1,d4 */
                d5 = rd32(m, a1);
                a1 += 4u;
                d4 = 1u;
                break;
            case 0x0C6462u:                                             /* move.l (a1)+,d5 ; moveq #-1,d4 */
                d5 = rd32(m, a1);
                a1 += 4u;
                d4 = 0xFFFFFFFFu;
                break;
            case 0x0C646Au:                                             /* move.w (a1)+,d4 ; move.l (a1)+,d5 */
                d4 = set_word(d4, rd16(m, a1));
                a1 += 2u;
                d5 = rd32(m, a1);
                a1 += 4u;
                break;
            case 0x0C6472u:                                             /* same, then the xor loop */
                d4 = set_word(d4, rd16(m, a1));
                a1 += 2u;
                d5 = rd32(m, a1);
                a1 += 4u;
                add_run = 0;
                break;
            default:                                                    /* not a table entry */
                break;
            }
            break;                                                      /* back to the run loop */
        }
    }

done:
    /* 0x0C64AC movem.l (a7)+,d5/a3 ; 0x0C64B0 rts */
    d5 = rd32(m, sp);
    a3 = rd32(m, sp + 4u);
    sp += 12u;

    r->d[0] = d0; r->d[1] = d1; r->d[2] = d2; r->d[3] = d3;
    r->d[4] = d4; r->d[5] = d5;
    r->a[0] = a0; r->a[1] = a1; r->a[2] = a2; r->a[3] = a3;
    r->a[7] = sp;
    return 0;
}
