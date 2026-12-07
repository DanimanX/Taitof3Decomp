/* ROM 0x0C64F4: expand one 17-row tile column strip: (A6) points at a long
 * holding an array of 22 run-length coded block pointers; for each block it
 * sets D0 = 0x14 - row (row counts down 0x15..0x00) and D1 = -1 and calls
 * 0x0C63B4, which decodes the block into 17 tile words at
 * (A4+0x4) + (D1 low 5 bits)<<8 + row*4 -- D1 carries the column count that
 * 0x0C63B4 increments once per emitted tile, so each call writes one 4-byte
 * slot in every one of the 17 32-byte-wide rows. A5 is untouched. */
#include "ea_auto.h"

/* 0x0C642A table entry 0x0C6472 returns into the EOR loop instead: the helper
 * keeps that in a local, the rest is the add loop at 0x0C6406. */
static uint32_t swap_words(uint32_t value)
{
    return (value << 16) | (value >> 16);
}

/* 0x0C63B4: decode one run-length coded block (A1) into the tile ring at
 * (A4+0x4): a word with bit 13 clear carries two whole tiles (the preceding
 * word rides in the high half), otherwise the low byte is the run length
 * minus one and bits 12..10 pick one of the eight delta/xor handlers listed
 * in the ROM table at 0x0C642A. Each emitted tile lands at
 * a0 + (D1 bits 4..0)<<8 + (D0 low byte), and D1 advances per tile. */
static void s_col_strip(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    uint32_t cmd, pattern;
    uint16_t run;
    int use_xor;

    push_movem(m, r, 0x0820u);                     /* 0x0C63B4 movem.l d5/a3,-(a7) */
    r->a[0] = rd32(m, a4 + 0x0004u);               /* 0x0C63B8 movea.l $4(a4),a0 */
    r->a[2] = 0x0C642Au;                           /* 0x0C63BC lea.l $c642a(pc),a2 */
    r->d[0] = set_word(r->d[0], (uint16_t)(((uint16_t)r->d[0] & 0x3Fu) << 2)); /* 0x0C63C0 */
    r->d[2] = set_word(r->d[2], 16u);              /* 0x0C63C6 moveq #$10,d2 */

    for (;;) {
        /* 0x0C63C8 bfins d1,d0{19:5}: bits 12..8 of D0 take D1 bits 4..0 */
        r->d[0] = (r->d[0] & ~0x1F00u) | ((r->d[1] & 0x1Fu) << 8);
        cmd = rd16(m, r->a[1]);                    /* 0x0C63CC move.w (a1)+,d3 */
        r->a[1] += 2u;
        r->d[3] = set_word(r->d[3], (uint16_t)cmd);
        if ((cmd & 0x2000u) == 0u) {               /* 0x0C63CE btst.b #$d */
            /* 0x0C63D4 swap d3 -- the previous word moves to the high half */
            r->d[3] = set_word(swap_words(r->d[3]), rd16(m, r->a[1])); /* 0x0C63D8 */
            r->a[1] += 2u;
            r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 1u)); /* 0x0C63D6 */
            wr32(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[0], r->d[3]); /* 0x0C63DA */
        } else {
            run = (uint16_t)((uint16_t)(cmd & 0xFFu) - 1u); /* 0x0C63EA/0C63EE */
            r->d[3] = set_word(r->d[3], run);
            r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] - run)); /* 0x0C63F0 */
            r->d[4] = set_word(r->d[4], (uint16_t)((cmd >> 8) & 0x1Cu));      /* 0x0C63F2 */
            pattern = rd32(m, r->a[2] + (uint32_t)(uint16_t)r->d[4]); /* 0x0C63F8 */
            r->a[3] = pattern;
            /* 0x0C63FC pea.l $c640c(pc) ; 0x0C6400 pea.l $c641e(pc) ;
             * 0x0C6404 jmp (a3) -- each handler drops one pea and its rts
             * takes the other, so it resumes at the add or the eor loop. */
            push_long(m, r, 0x0C640Cu);
            push_long(m, r, 0x0C641Eu);

            /* pattern handlers 0x0C644A..0x0C647C */
            switch (pattern) {
            case 0x0C644Au:                        /* moveq #0,d5 ; moveq #0,d4 */
                r->d[5] = 0u;
                r->d[4] = 0u;
                break;
            case 0x0C6452u:                        /* move.l (a1)+,d5 ; moveq #0,d4 */
                r->d[5] = rd32(m, r->a[1]);
                r->a[1] += 4u;
                r->d[4] = 0u;
                break;
            case 0x0C645Au:                        /* move.l (a1)+,d5 ; moveq #1,d4 */
                r->d[5] = rd32(m, r->a[1]);
                r->a[1] += 4u;
                r->d[4] = 1u;
                break;
            case 0x0C6462u:                        /* move.l (a1)+,d5 ; moveq #$ff,d4 */
                r->d[5] = rd32(m, r->a[1]);
                r->a[1] += 4u;
                r->d[4] = 0xFFFFFFFFu;
                break;
            case 0x0C646Au:                        /* move.w (a1)+,d4 ; move.l (a1)+,d5 */
            case 0x0C6472u:                        /* same, then (a7)->$4(a7) */
                r->d[4] = set_word(r->d[4], rd16(m, r->a[1]));
                r->a[1] += 2u;
                r->d[5] = rd32(m, r->a[1]);
                r->a[1] += 4u;
                break;
            default:                               /* the table has no other entry */
                break;
            }
            use_xor = (pattern == 0x0C6472u);
            if (use_xor)
                wr32(m, r->a[7] + 4u, 0x0C641Eu);  /* 0x0C6476 move.l (a7),$4(a7) */
            r->a[7] += 8u;                         /* the handler pops one pea, its rts the other */

            /* 0x0C640C / 0x0C641E: emit the seed tile, then the run */
            for (;;) {
                r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 1u));
                wr32(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[0], r->d[5]);
                run = (uint16_t)(run - 1u);        /* 0x0C6412/0x0C6424 dbra d3 */
                r->d[3] = set_word(r->d[3], run);
                if (run == 0xFFFFu)
                    break;
                /* 0x0C6406 add.w d4,d5 / 0x0C6418 eor.w d4,d5 */
                if (use_xor)
                    r->d[5] = set_word(r->d[5], (uint16_t)(r->d[5] ^ r->d[4]));
                else
                    r->d[5] = set_word(r->d[5], (uint16_t)(r->d[5] + r->d[4]));
                r->d[0] = (r->d[0] & ~0x1F00u) | ((r->d[1] & 0x1Fu) << 8); /* 0x0C6408 */
            }
        }
        /* 0x0C63DE dbra d2,$c63c8 */
        r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] - 1u));
        if ((uint16_t)r->d[2] == 0xFFFFu)
            break;
    }

    r->d[5] = rd32(m, r->a[7]);                    /* 0x0C63E2 movem.l (a7)+,d5/a3 */
    r->a[3] = rd32(m, r->a[7] + 4u);
    r->a[7] += 12u;                                /* + rts at 0x0C63E6 */
}

int Ea_0C64F4(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = rd32(m, r->a[1]);                    /* 0x0C64F4 move.l (a1),d0 */
    r->d[0] = rd32(m, r->a[6]);                    /* 0x0C64F6 move.l (a6),d0 */
    push_movem(m, r, 0x08C0u);                     /* 0x0C64F8 movem.l d6-d7/a3,-(a7) */

    r->a[3] = r->d[0];                             /* 0x0C64FC movea.l d0,a3 */
    r->d[6] = 0x15u;                               /* 0x0C64FE moveq #$15,d6 */
    for (;;) {
        r->a[1] = rd32(m, r->a[3]);                /* 0x0C6500 movea.l (a3)+,a1 */
        r->a[3] += 4u;
        /* 0x0C6502 moveq #$14,d0 ; 0x0C6504 sub.w d6,d0 */
        r->d[0] = (uint32_t)(uint16_t)(0x14u - (uint16_t)r->d[6]);
        r->d[1] = 0xFFFFFFFFu;                     /* 0x0C6506 moveq #$ff,d1 */
        push_long(m, r, 0x0C650Cu);                /* 0x0C6508 bsr.w $c63b4 */
        s_col_strip(m, r);
        r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] - 1u)); /* 0x0C650C dbra */
        if ((uint16_t)r->d[6] == 0xFFFFu)
            break;
    }

    r->d[6] = rd32(m, r->a[7]);                    /* 0x0C6510 movem.l (a7)+,d6-d7/a3 */
    r->d[7] = rd32(m, r->a[7] + 4u);
    r->a[3] = rd32(m, r->a[7] + 8u);
    r->a[7] += 16u;                                /* + rts at 0x0C6514 */
    return 0;
}
