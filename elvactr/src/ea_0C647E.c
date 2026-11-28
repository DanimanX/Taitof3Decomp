/* ROM 0x0C647E: decode one 22-tile horizontal strip of a layer's tilemap into
 * the ring at (A4+0x4). D0 = the tile counter, D1 = the row (bits 4..0) shifted
 * into the address; a stream word with bit 13 clear carries a whole tile,
 * otherwise its low byte is the run length and bits 9..8 pick one of the eight
 * delta/xor patterns in the ROM table at 0x0C642A. Same decoder as 0x0C63B4,
 * transposed: the variable counter lands in D0 and the tile step is 4. */
#include "ea_auto.h"

static uint32_t swap_words(uint32_t value)
{
    return (value << 16) | (value >> 16);
}

/* 0x0C6492 bfins d0,d1{24:6}: D1 bits 7..2 = D0 bits 5..0. */
static void s_ins_row(f3regs_t *r)
{
    r->d[1] = (r->d[1] & ~0x000000FCu) | ((r->d[0] & 0x3Fu) << 2);
}

int Ea_0C647E(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    uint16_t command, run;
    uint32_t pattern, value;
    int use_xor;

    push_movem(m, r, 0x0820u);                      /* 0x0C647E movem.l d5/a3,-(a7) */
    r->a[0] = rd32(m, a4 + 0x0004u);                /* 0x0C6482 movea.l $4(a4),a0 */
    r->a[2] = 0x0C642Au;                            /* 0x0C6486 lea.l $c642a(pc),a2 */

    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)(r->d[1] & 0x1Fu) << 8)); /* 0x0C648A/0x0C648E */
    r->d[2] = set_word(r->d[2], 0x15u);             /* 0x0C6490 moveq #$15,d2 */

    do {
        s_ins_row(r);                               /* 0x0C6492 bfins d0,d1{24:6} */

        /* 0x0C6496 move.w (a1)+,d3 ; 0x0C6498 btst.b #$d,d3 ; 0x0C649C bne.b $c64b2 */
        command = rd16(m, r->a[1]);
        r->a[1] += 2u;
        r->d[3] = set_word(r->d[3], command);
        if ((command & 0x2000u) == 0u) {
            /* 0x0C649E swap d3 ; 0x0C64A0 addq.w #$1,d0 ; 0x0C64A2 move.w (a1)+,d3 */
            r->d[3] = set_word(swap_words(r->d[3]), rd16(m, r->a[1]));
            r->a[1] += 2u;
            r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 1u));
            wr32(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[1], r->d[3]); /* 0x0C64A4 */
        } else {
            /* 0x0C64B2 move.w d3,d4 ; andi.w #$ff ; subq.w #$1 ; sub.w d3,d2 */
            run = (uint16_t)((command & 0xFFu) - 1u);
            r->d[3] = set_word(r->d[3], run);
            r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] - run)); /* 0x0C64BA */
            /* 0x0C64BC lsr.w #$8,d4 ; 0x0C64BE andi.w #$1c,d4 */
            r->d[4] = set_word(r->d[4], (uint16_t)((command >> 8) & 0x1Cu));
            pattern = rd32(m, r->a[2] + (uint32_t)(uint16_t)r->d[4]); /* 0x0C64C2 */
            r->a[3] = pattern;
            /* 0x0C64C6 pea.l $c64d6(pc) ; 0x0C64CA pea.l $c64e8(pc) ; 0x0C64CE jmp (a3) */
            push_long(m, r, 0x0C64D6u);
            push_long(m, r, 0x0C64E8u);

            switch (pattern) {
            case 0x0C644Au:                            /* moveq #0,d5 ; moveq #0,d4 */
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
            case 0x0C6472u:                            /* same, and route to the xor loop */
                r->d[4] = set_word(r->d[4], rd16(m, r->a[1]));
                r->a[1] += 2u;
                r->d[5] = rd32(m, r->a[1]);
                r->a[1] += 4u;
                break;
            default:
                break;
            }
            use_xor = (pattern == 0x0C6472u);
            if (use_xor)
                wr32(m, r->a[7] + 4u, 0x0C64E8u);      /* 0x0C6476 move.l (a7),$4(a7) */
            r->a[7] += 8u;

            /* 0x0C64D6 / 0x0C64E8: emit the seed tile then the delta-coded run */
            for (;;) {
                r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 1u)); /* 0x0C64D6 */
                wr32(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[1], r->d[5]); /* 0x0C64D8 */
                run = (uint16_t)(run - 1u);            /* 0x0C64DC dbra d3 */
                r->d[3] = set_word(r->d[3], run);
                if (run == 0xFFFFu)
                    break;
                /* 0x0C64D0 add.w d4,d5 / 0x0C64E2 eor.w d4,d5 */
                value = use_xor ? (r->d[5] ^ r->d[4]) : (r->d[5] + r->d[4]);
                r->d[5] = set_word(r->d[5], (uint16_t)value);
                s_ins_row(r);                          /* 0x0C64D2 bfins d0,d1{24:6} */
            }
        }
        /* 0x0C64A8 dbra d2,$c6492 */
        r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] - 1u));
    } while ((uint16_t)r->d[2] != 0xFFFFu);

    /* 0x0C64AC movem.l (a7)+,d5/a3 ; 0x0C64B0 rts */
    r->d[5] = rd32(m, r->a[7]);
    r->a[3] = rd32(m, r->a[7] + 4u);
    r->a[7] += 12u;
    return 0;
}
