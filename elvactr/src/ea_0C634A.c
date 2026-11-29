/* ROM 0x0C634A: advance one row of a layer's tile strip at A4 -- reload the
 * stream pointer from A4+0x34 when the direction byte at A4+0x3 changes, step
 * the two ring cursors at A4+0x38 by +4 or -4 depending on the sign of the
 * counter at A4+0x28, then fall through into the 0x0C647E tile decoder that
 * emits the 22 tiles of the strip:
 *
 *   0C634A  D0 = word A4+0x20 ; D1 = word A4+0x22
 *   0C6352  D2.b = tst.w(A4+0x28) negative ? 0xFF : 0x01   (smi/add/addq)
 *   0C635C  if D2.b != byte A4+0x3: store it, A4+0x38 = *(A4+0x34)++, i.e.
 *           reload the code stream from the new pattern table
 *   0C6372  sign of word A4+0x28 picks the descending (bmi) or ascending path;
 *           both end in a tail `bra.w $c647e`
 *
 * The tail at 0x0C647E is a separate ROM function (its own movem/rts) that this
 * routine reaches with a branch, so it is reproduced here as a static helper. */
#include "ea_auto.h"

static uint32_t swap_words(uint32_t value)
{
    return (value << 16) | (value >> 16);
}

/* 0x0C6492 / 0x0C64D2 bfins d0,d1{24:6}: D1 bits 7..2 = D0 bits 5..0. */
static void s_ins_row(f3regs_t *r)
{
    r->d[1] = (r->d[1] & ~0x000000FCu) | ((r->d[0] & 0x3Fu) << 2);
}

/* 0x0C647E..0x0C64F2: decode one 22-tile horizontal strip of the tilemap ring
 * at A4+0x4. D0 = the tile counter, D1 = the row (bits 4..0) shifted into the
 * address; a stream word with bit 13 clear carries a whole tile, otherwise its
 * low byte is the run length and bits 12..8 pick one of the eight delta/xor
 * patterns in the ROM table at 0x0C642A. Entered with A7 at this routine's
 * return address; leaves it popped (A7 = entry + 4). */
static void s_strip_tail(const f3mem_t *m, f3regs_t *r)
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
}

int Ea_0C634A(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    uint32_t a0, a1;
    uint16_t d2b;

    /* 0x0C634A move.w $20(a4),d0 ; 0x0C634E move.w $22(a4),d1 */
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x0020u));
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x0022u));

    /* 0x0C6352 tst.w $28(a4) ; 0x0C6356 smi.b d2 ; 0x0C6358 add.b d2,d2 ;
     * 0x0C635A addq.b #$1,d2  ->  0xFF going up, 0x01 going down */
    d2b = (rd16(m, a4 + 0x0028u) & 0x8000u) ? 0xFFu : 0x00u;
    d2b = (uint8_t)(d2b + d2b);
    d2b = (uint8_t)(d2b + 1u);
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | d2b;

    /* 0x0C635C cmp.b $3(a4),d2 ; 0x0C6360 beq.b $c6372 -- on a direction change
     * restart the tile stream from the table pointer at A4+0x34 */
    if (rd8(m, a4 + 0x0003u) != (uint8_t)r->d[2]) {
        /* 0x0C6362 move.b d2,$3(a4) */
        wr8(m, a4 + 0x0003u, (uint8_t)r->d[2]);
        /* 0x0C6366 movea.l $34(a4),a0 ; 0x0C636A move.l (a0)+,$38(a4) ;
         * 0x0C636E move.l a0,$34(a4) */
        a0 = rd32(m, a4 + 0x0034u);
        wr32(m, a4 + 0x0038u, rd32(m, a0));
        wr32(m, a4 + 0x0034u, a0 + 4u);
    }

    /* 0x0C6372 tst.w $28(a4) ; 0x0C6376 bmi.w $c6398 */
    if ((int16_t)rd16(m, a4 + 0x0028u) >= 0) {
        /* 0x0C637A movea.l $38(a4),a0 ; 0x0C637E movea.l (a0)+,a1 ;
         * 0x0C6380 move.l a0,$38(a4) */
        a0 = rd32(m, a4 + 0x0038u);
        a1 = rd32(m, a0);
        wr32(m, a4 + 0x0038u, a0 + 4u);
        /* 0x0C6384 subq.w #$1,d0 ; 0x0C6386 addi.w #$10,d1 ;
         * 0x0C638A addq.w #$1,$22(a4) ; 0x0C638E subi.w #$10,$28(a4) */
        r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 1u));
        r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 0x10u));
        wr16(m, a4 + 0x0022u, (uint16_t)(rd16(m, a4 + 0x0022u) + 1u));
        wr16(m, a4 + 0x0028u, (uint16_t)(rd16(m, a4 + 0x0028u) - 0x10u));
    } else {
        /* 0x0C6398 movea.l $38(a4),a0 ; 0x0C639C movea.l -(a0),a1 ;
         * 0x0C639E move.l a0,$38(a4) */
        a0 = rd32(m, a4 + 0x0038u) - 4u;
        a1 = rd32(m, a0);
        wr32(m, a4 + 0x0038u, a0);
        /* 0x0C63A2 subq.w #$1,d0 ; 0x0C63A4 subq.w #$2,d1 ;
         * 0x0C63A6 subq.w #$1,$22(a4) ; 0x0C63AA addi.w #$10,$28(a4) */
        r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 1u));
        r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - 2u));
        wr16(m, a4 + 0x0022u, (uint16_t)(rd16(m, a4 + 0x0022u) - 1u));
        wr16(m, a4 + 0x0028u, (uint16_t)(rd16(m, a4 + 0x0028u) + 0x10u));
    }
    r->a[1] = a1;                                   /* the tile stream cursor */

    /* 0x0C6394 / 0x0C63B0 bra.w $c647e -- shared tail, which ends in its rts */
    s_strip_tail(m, r);
    return 0;
}
