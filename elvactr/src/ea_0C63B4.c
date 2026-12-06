/* ROM 0x0C63B4: decode one 16-tile column strip of a layer's tilemap into the
 * ring at (A4+0x4): D0 = the run-length coded stream at A1, 16 tile slots, a
 * word with bit 13 (BTST.B #13 = bit 5 of the low byte) clear carries a whole
 * tile, otherwise the low byte is the run length and bits 9..8 pick one of the
 * eight delta/xor patterns in the ROM table at 0x0C642A. */
#include "ea_auto.h"

static uint32_t swap_words(uint32_t value)
{
    return (value << 16) | (value >> 16);
}

/* 0x0C63C8: insert the 5-bit column counter D1 into bits 12..8 of the tile
 * address D0. */
static void s_ins_col(f3regs_t *r)
{
    r->d[0] = (r->d[0] & ~0x1F00u) | ((r->d[1] & 0x1Fu) << 8);
}

int Ea_0C63B4(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    uint16_t command, run;
    uint32_t pattern, value;
    int use_xor;

    push_movem(m, r, 0x0820u);                      /* 0x0C63B4 movem.l d5/a3,-(a7) */
    r->a[0] = rd32(m, a4 + 0x0004u);                /* 0x0C63B8 movea.l $4(a4),a0 */
    r->a[2] = 0x0C642Au;                            /* 0x0C63BC lea.l $c642a(pc),a2 */

    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)(r->d[0] & 0x3Fu) << 2)); /* 0x0C63C0 */
    r->d[2] = 16u;                                  /* 0x0C63C6 moveq #$10,d2 */

    do {
        /* 0x0C63C8 bfins d1,d0{19:5} -- D0 bits 12..8 = D1 bits 4..0 */
        s_ins_col(r);

        /* 0x0C63CC move.w (a1)+,d3 ; 0x0C63CE btst.b #$d,d3 ; 0x0C63D2 bne.b $c63e8 */
        command = rd16(m, r->a[1]);
        r->a[1] += 2u;
        r->d[3] = set_word(r->d[3], command);
        if ((command & 0x2000u) == 0u) {
            /* 0x0C63D4 swap d3 ; 0x0C63D8 move.w (a1)+,d3 */
            r->d[3] = set_word(swap_words(r->d[3]), rd16(m, r->a[1]));
            r->a[1] += 2u;
            r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 1u)); /* 0x0C63D6 */
            wr32(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[0], r->d[3]); /* 0x0C63DA */
        } else {
            /* 0x0C63E8 move.w d3,d4 ; 0x0C63EA andi.w #$ff,d3 ; 0x0C63EE subq.w #$1,d3 */
            run = (uint16_t)((command & 0xFFu) - 1u);
            r->d[3] = set_word(r->d[3], run);
            r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] - run)); /* 0x0C63F0 */
            /* 0x0C63F2 lsr.w #$8,d4 ; 0x0C63F4 andi.w #$1c,d4 */
            r->d[4] = set_word(r->d[4], (uint16_t)((command >> 8) & 0x1Cu));
            pattern = rd32(m, r->a[2] + (uint32_t)(uint16_t)r->d[4]); /* 0x0C63F8 */
            r->a[3] = pattern;
            /* 0x0C63FC pea.l $c640c(pc) ; 0x0C6400 pea.l $c641e(pc) ;
             * 0x0C6404 jmp (a3) -- the handler below pops the one it wants. */
            push_long(m, r, 0x0C640Cu);
            push_long(m, r, 0x0C641Eu);

            /* pattern handlers 0x0C644A..0x0C647C, read from the ROM table */
            switch (pattern) {
            case 0x0C644Au:                            /* movem? no: moveq #0,d5 ; moveq #0,d4 */
                r->d[5] = 0u;
                r->d[4] = 0u;
                break;
            case 0x0C6452u:                            /* move.l (a1)+,d5 ; moveq #0,d4 */
                r->d[5] = rd32(m, r->a[1]);
                r->a[1] += 4u;
                r->d[4] = 0u;
                break;
            case 0x0C645Au:                            /* move.l (a1)+,d5 ; moveq #1,d4 */
                r->d[5] = rd32(m, r->a[1]);
                r->a[1] += 4u;
                r->d[4] = 1u;
                break;
            case 0x0C6462u:                            /* move.l (a1)+,d5 ; moveq #$ff,d4 */
                r->d[5] = rd32(m, r->a[1]);
                r->a[1] += 4u;
                r->d[4] = 0xFFFFFFFFu;
                break;
            case 0x0C646Au:                            /* move.w (a1)+,d4 ; move.l (a1)+,d5 */
                r->d[4] = set_word(r->d[4], rd16(m, r->a[1]));
                r->a[1] += 2u;
                r->d[5] = rd32(m, r->a[1]);
                r->a[1] += 4u;
                break;
            case 0x0C6472u:                            /* same, and swap the xor return in */
                r->d[4] = set_word(r->d[4], rd16(m, r->a[1]));
                r->a[1] += 2u;
                r->d[5] = rd32(m, r->a[1]);
                r->a[1] += 4u;
                break;
            default:                                   /* table has no other entry */
                break;
            }
            use_xor = (pattern == 0x0C6472u);
            if (use_xor)
                wr32(m, r->a[7] + 4u, 0x0C641Eu);      /* 0x0C6476 move.l (a7),$4(a7) */
            r->a[7] += 8u;                             /* the handler pops one pea, its rts the other */

            /* 0x0C640C / 0x0C641E: emit the seed tile then the delta-coded run */
            for (;;) {
                r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 1u)); /* 0x0C640C/0x0C641E */
                wr32(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[0], r->d[5]); /* 0x0C640E/0x0C6420 */
                run = (uint16_t)(run - 1u);            /* 0x0C6412/0x0C6424 dbra d3 */
                r->d[3] = set_word(r->d[3], run);
                if (run == 0xFFFFu)
                    break;
                /* 0x0C6406 add.w d4,d5 / 0x0C6418 eor.w d4,d5 */
                value = use_xor ? (r->d[5] ^ r->d[4]) : (r->d[5] + r->d[4]);
                r->d[5] = set_word(r->d[5], (uint16_t)value);
                s_ins_col(r);                          /* 0x0C6408 bfins d1,d0{19:5} */
            }
        }
        /* 0x0C63DE dbra d2,$c63c8 */
        r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] - 1u));
    } while ((uint16_t)r->d[2] != 0xFFFFu);

    /* 0x0C63E2 movem.l (a7)+,d5/a3 */
    r->d[5] = rd32(m, r->a[7]);
    r->a[3] = rd32(m, r->a[7] + 4u);
    r->a[7] += 12u;                                    /* + rts at 0x0C63E6 */
    return 0;
}
