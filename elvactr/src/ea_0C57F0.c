/* ROM 0x0C57F0: stage sprite/playfield reset. Clears the 0x998-word block at
 * A5+0x984 (the four 0x3C-byte slot records at A5+0x9AC included) plus the
 * eight camera words at A5-0x7F12..A5-0x7EF6, picks the stage record from the
 * ROM pointer table at 0x0C5926 (index from A5-0x6104), copies its header into
 * the A5+0x984.. scalars, then fills the four slots: per slot five ROM longs
 * and a flag word, and when the flag is non-zero unpacks 17 sprite longs into
 * *(A4+4) with the RLE decoder at 0x0C63B4 and copies the A4+0x1C/0x1E pair to
 * the A5+0x1CA0 table. Ends by seeding A5+0x1C04/0x1C16/0x1C18/0x1C1A/0x1C1C
 * and A5+0x1C28 (byte-table lookup on A5-0x6104). */
#include "ea_auto.h"

/* 0x0C5796: clear the scroll/camera bookkeeping words and longs. */
static void ea_reset_scroll(const f3mem_t *m, uint32_t a5)
{
    wr16(m, a5 + 0x0008u, 0u);                     /* 0x0C5796 */
    wr16(m, a5 + 0x08E4u, 0u);
    wr16(m, a5 - 0x0790u, 0u);
    wr16(m, a5 + 0x014Cu, 0u);
    wr16(m, a5 - 0x078Eu, 0u);
    wr16(m, a5 + 0x014Eu, 0u);
    wr32(m, a5 - 0x07E0u, 0u);
    wr32(m, a5 + 0x00FCu, 0u);
    wr32(m, a5 - 0x0800u, 0u);
    wr32(m, a5 + 0x00DCu, 0u);
    wr32(m, a5 - 0x0804u, 0u);
    wr32(m, a5 + 0x00D8u, 0u);
    wr16(m, a5 - 0x07FCu, 0u);
    wr16(m, a5 + 0x00E0u, 0u);
    wr16(m, a5 - 0x0788u, 0u);
    wr16(m, a5 + 0x0154u, 0u);
    wr16(m, a5 + 0x0016u, 0u);
    wr16(m, a5 + 0x08F2u, 0u);
    wr32(m, a5 - 0x07E8u, 0u);
    wr32(m, a5 + 0x00F4u, 0u);
    wr16(m, a5 - 0x001Au, 0u);
    wr16(m, a5 + 0x08C2u, 0u);                     /* 0x0C57EE */
}

/* 0x0C5778: range-check the stage id at A5-0x6104 against the signed bounds
 * {0xFFFF, 0x0000} at 0x0C5772 (cmp2.w, bcc = in range -> id unchanged);
 * otherwise clamp it to 0 (id <= 0) or to the word at 0x0C5776 (id > 0). */
static uint16_t ea_record_index(const f3mem_t *m, uint32_t a5)
{
    int16_t d0 = (int16_t)rd16(m, a5 - 0x6104u);
    int16_t lo = (int16_t)rd16(m, 0x000C5774u);    /* the pair sits at 0xC5774/0xC5776 */
    int16_t hi = (int16_t)rd16(m, 0x000C5776u);

    if (d0 >= lo && d0 <= hi)                      /* 0x0C577C cmp2.w ; bcc */
        return (uint16_t)d0;                       /* 0x0C5794 rts */
    return d0 > lo ? (uint16_t)hi : (uint16_t)lo;
}

/* 0x0C63B4: expand one sprite block. Writes 17 longs to *(A4+4) + (d0.w), where
 * d0.w = (d0.w & 0x3F) << 2 (bits 19..23 of d0 get the d1 low bits but the EA
 * only reads d0.w); each source word with bit 13 set is an RLE command: the
 * low byte is the run length (its count-1 is charged to the d2 budget), bits
 * 11..8 select one of the eight patterns in the table at 0x0C642A which load
 * the start value (d5, plus d4 as a constant xor/add or a 16-bit delta). */
static void ea_spr_unpack(const f3mem_t *m, f3regs_t *r, uint32_t a4, uint32_t *pa1)
{
    uint32_t a0 = rd32(m, a4 + 4u);                /* 0x0C63B8 */
    uint32_t a1 = *pa1;
    uint32_t d5 = 0;
    uint16_t d2 = 0x0010u;                         /* 0x0C63C6 */

    r->a[0] = a0;                                  /* A0 is not saved either */
    r->a[2] = 0x000C642Au;                         /* 0x0C63BC lea 0xC642A(pc) */
    r->d[0] = set_word(r->d[0], (uint16_t)((r->d[0] & 0x3Fu) << 2)); /* 0C63C0/C4 */
    r->d[2] = d2;                                  /* 0x0C63C6 moveq: whole long */

    for (;;) {
        /* 0x0C63C8 bfins d1,d0{19:5}: offset counted from bit 31, so the
         * field is bits 12..8 of d0 (the low word: 0x100 step per d1). */
        r->d[0] = (r->d[0] & ~(0x1Fu << 8)) | ((r->d[1] & 0x1Fu) << 8);
        r->d[3] = set_word(r->d[3], rd16(m, a1));  /* 0x0C63CC move.w (a1)+,d3 */
        a1 += 2u;

        if ((r->d[3] & 0x2000u) == 0u) {           /* 0x0C63CE btst #13 ; bne */
            /* 0x0C63D4: swap, next word into the low half, store as a long. */
            r->d[3] = (r->d[3] << 16) | (r->d[3] >> 16);
            r->d[1] = set_word(r->d[1], (uint16_t)((r->d[1] & 0xFFFFu) + 1u));
            r->d[3] = set_word(r->d[3], rd16(m, a1));
            a1 += 2u;
            wr32(m, a0 + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0], r->d[3]);
        } else {
            /* 0x0C63E8: RLE command. */
            uint16_t cmd = (uint16_t)r->d[3];
            uint16_t run = (uint16_t)((cmd & 0x00FFu) - 1u);   /* andi + subq */
            uint16_t pat = (uint16_t)((cmd >> 8) & 0x001Cu);    /* lsr #8 + andi */
            int eor;

            r->d[3] = set_word(r->d[3], run);
            d2 = (uint16_t)(d2 - run);                 /* 0x0C63F0 sub.w d3,d2 */
            switch (pat >> 2) {                        /* 0x0C63F8 a3 = table[pat] */
            case 0:                                    /* 0x0C644A */
                d5 = 0u;
                r->d[4] = 0u;                          /* moveq #0,d4 */
                eor = 0;
                break;
            case 1:                                    /* 0x0C6472 (eor path) */
                r->d[4] = set_word(r->d[4], rd16(m, a1));
                a1 += 2u;
                d5 = rd32(m, a1);
                a1 += 4u;
                eor = 1;
                break;
            case 2:                                    /* 0x0C6452 */
            case 3:
                d5 = rd32(m, a1);
                a1 += 4u;
                r->d[4] = 0u;                          /* moveq #0,d4 */
                eor = 0;
                break;
            case 4:                                    /* 0x0C645A */
                d5 = rd32(m, a1);
                a1 += 4u;
                r->d[4] = 1u;                          /* moveq #1,d4 */
                eor = 0;
                break;
            case 5:                                    /* 0x0C6462 */
                d5 = rd32(m, a1);
                a1 += 4u;
                r->d[4] = 0xFFFFFFFFu;                 /* moveq #-1,d4 */
                eor = 0;
                break;
            default:                                   /* 0x0C646A (6/7) */
                r->d[4] = set_word(r->d[4], rd16(m, a1));
                a1 += 2u;
                d5 = rd32(m, a1);
                a1 += 4u;
                eor = 0;
                break;
            }

            for (;;) {
                /* 0x0C640C/0x0C641E: count d1 up, store the long. */
                r->d[1] = set_word(r->d[1], (uint16_t)((r->d[1] & 0xFFFFu) + 1u));
                wr32(m, a0 + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0], d5);
                run = (uint16_t)(run - 1u);            /* dbra d3 */
                if (run == 0xFFFFu)
                    break;
                /* 0x0C6406 add.w d4,d5 / 0x0C6418 eor.w d4,d5 */
                r->d[4] = set_word(r->d[4], (uint16_t)r->d[4]);
                if (eor)
                    d5 = set_word(d5, (uint16_t)((d5 ^ r->d[4]) & 0xFFFFu));
                else
                    d5 = set_word(d5, (uint16_t)((d5 + r->d[4]) & 0xFFFFu));
                r->d[0] = (r->d[0] & ~(0x1Fu << 8)) | ((r->d[1] & 0x1Fu) << 8);
            }
            r->d[3] = set_word(r->d[3], run);
            r->d[4] = set_word(r->d[4], (uint16_t)r->d[4]);
        }

        d2 = (uint16_t)(d2 - 1u);                      /* 0x0C63DE dbra d2 */
        if (d2 == 0xFFFFu)
            break;
    }
    r->d[2] = set_word(r->d[2], d2);
    *pa1 = a1;
}

/* 0x0C64F8: 22 sprite blocks from the long pointer list at D0. Saves
 * D6/D7/A3 (all restored), leaks D0-D4/A0-A2/A1 as the ROM does. */
static void ea_spr_blocks(const f3mem_t *m, f3regs_t *r, uint32_t a4, uint32_t a3)
{
    uint16_t d6 = 0x0015u;
    uint32_t a1 = 0u;

    for (;;) {
        a1 = rd32(m, a3);                          /* 0x0C6500 movea.l (a3)+,a1 */
        a3 += 4u;
        r->d[0] = (uint16_t)(0x0014u - d6);        /* 0x0C6502/04 moveq #0x14,d0
                                                    * (sign-extended: clears the
                                                    * high word) ; sub.w d6,d0 */
        r->d[1] = 0xFFFFFFFFu;                     /* 0x0C6506 moveq #0xff,d1 */
        ea_spr_unpack(m, r, a4, &a1);              /* 0x0C6508 bsr 0x0C63B4 */
        d6 = (uint16_t)(d6 - 1u);                  /* 0x0C650C dbra d6 */
        if (d6 == 0xFFFFu)
            break;
    }
    r->a[1] = a1;                                  /* A1 is not saved */
}

/* 0x0C6516: mirror the A5+0x1CA0 slot coordinate words into the camera words
 * for the slots whose A5+0x9AC+n*0x3C flag word is non-zero. */
static void ea_carry_slots(const f3mem_t *m, uint32_t a5)
{
    if (rd16(m, a5 + 0x0A60u) != 0u)
        wr16(m, a5 - 0x7F12u, rd16(m, a5 + 0x1CA0u));
    if (rd16(m, a5 + 0x0A24u) != 0u)
        wr16(m, a5 - 0x7F0Au, rd16(m, a5 + 0x1CA2u));
    if (rd16(m, a5 + 0x09E8u) != 0u)
        wr16(m, a5 - 0x7F02u, rd16(m, a5 + 0x1CA4u));
    if (rd16(m, a5 + 0x09ACu) != 0u)
        wr16(m, a5 - 0x7EFAu, rd16(m, a5 + 0x1CA6u));
}

/* 0x0C6548: mulu.w #0xE,D7 ; jmp 0x0C6552(pc,d0.w) - copy the slot's
 * A4+0x1C/0x1E pair into the d7-indexed A5+0x1CA0 / camera pair. */
static void ea_slot_pair(const f3mem_t *m, f3regs_t *r, uint32_t a5, uint32_t a4,
                         uint32_t d7)
{
    uint16_t off = (uint16_t)(((d7 & 0xFFFFu) * 0x000Eu) & 0xFFFFu);

    r->d[0] = (d7 & 0xFFFFu) * 0x000Eu;            /* 0x0C654A mulu.w: whole long */

    switch (off) {
    case 0x0000u:                                  /* 0x0C6552 */
        wr16(m, a5 + 0x1CA0u, rd16(m, a4 + 0x1Cu));
        wr16(m, a5 - 0x7F0Eu, rd16(m, a4 + 0x1Eu));
        break;
    case 0x000Eu:                                  /* 0x0C6560 */
        wr16(m, a5 + 0x1CA2u, rd16(m, a4 + 0x1Cu));
        wr16(m, a5 - 0x7F06u, rd16(m, a4 + 0x1Eu));
        break;
    case 0x001Cu:                                  /* 0x0C656E */
        wr16(m, a5 + 0x1CA4u, rd16(m, a4 + 0x1Cu));
        wr16(m, a5 - 0x7EFEu, rd16(m, a4 + 0x1Eu));
        break;
    case 0x002Au:                                  /* 0x0C657C */
        wr16(m, a5 + 0x1CA6u, rd16(m, a4 + 0x1Cu));
        wr16(m, a5 - 0x7EF6u, rd16(m, a4 + 0x1Eu));
        break;
    default:                                       /* D7 only ever reaches 0..3 */
        break;
    }
}

int Ea_0C57F0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a0, a3, a4;
    uint32_t d6;
    uint16_t d7;
    uint32_t n;
    uint16_t w;

    ea_reset_scroll(m, a5);                        /* 0x0C57F0 bsr 0x0C5796 */

    a0 = a5 + 0x0984u;                             /* 0x0C57F2 lea 0x984(a5),a0 */
    r->d[0] = set_word(r->d[0], 0x0997u);          /* 0x0C57F6 */
    for (n = 0x0998u; n > 0u; --n) {               /* 0x0C57FA clr.w (a0)+ ; dbra */
        wr16(m, a0, 0u);
        a0 += 2u;
    }

    wr32(m, a5 - 0x7F12u, 0u);                     /* 0x0C5800 .. 0x0C581C */
    wr32(m, a5 - 0x7F0Eu, 0u);
    wr32(m, a5 - 0x7F0Au, 0u);
    wr32(m, a5 - 0x7F06u, 0u);
    wr32(m, a5 - 0x7F02u, 0u);
    wr32(m, a5 - 0x7EFEu, 0u);
    wr32(m, a5 - 0x7EFAu, 0u);
    wr32(m, a5 - 0x7EF6u, 0u);

    /* 0x0C5820: set A5+0x1C38 unless one of the two status bytes has bit 4
     * set, or both have bit 7 set. */
    if ((rd8(m, a5 - 0x7F48u) & 0x10u) == 0u
        && (rd8(m, a5 - 0x7F44u) & 0x10u) == 0u) {
        if ((rd8(m, a5 - 0x7F48u) & 0x80u) == 0u
            || (rd8(m, a5 - 0x7F44u) & 0x80u) == 0u)
            wr8(m, a5 + 0x1C38u, 0xFFu);           /* 0x0C5840 st.b */
    }

    a4 = a5 + 0x09ACu;                             /* 0x0C5844 */
    r->d[0] = set_word(r->d[0], ea_record_index(m, a5)); /* 0x0C5848 bsr 0x0C5778 */
    /* 0x0C584C: a3 = pointer table at 0x0C5926 [d0.w * 4] */
    a3 = rd32(m, 0x000C5926u
                 + (uint32_t)(int32_t)(int16_t)(uint16_t)(r->d[0] * 4u));

    wr32(m, a5 + 0x1BB8u, rd32(m, a3));            /* 0x0C5854 */
    a3 += 4u;
    wr16(m, a5 + 0x1C00u, rd16(m, a3));            /* 0x0C5858 */
    a3 += 2u;
    wr32(m, a5 + 0x0984u, rd32(m, a3));            /* 0x0C585C */
    a3 += 4u;
    wr32(m, a5 + 0x0988u, rd32(m, a3));            /* 0x0C5860 */
    a3 += 4u;
    wr32(m, a5 + 0x098Cu, rd32(m, a3));            /* 0x0C5864 */
    a3 += 4u;
    wr32(m, a5 + 0x0990u, rd32(m, a3));            /* 0x0C5868 */
    a3 += 4u;
    wr16(m, a5 + 0x0998u, rd16(m, a3));            /* 0x0C586C */
    a3 += 2u;
    wr16(m, a5 + 0x099Au, rd16(m, a3));            /* 0x0C5870 */
    a3 += 2u;
    wr16(m, a5 + 0x099Cu, rd16(m, a3));            /* 0x0C5874 */
    a3 += 2u;
    wr16(m, a5 + 0x099Eu, rd16(m, a3));            /* 0x0C5878 */
    a3 += 2u;
    wr32(m, a5 + 0x0994u, rd32(m, a3));            /* 0x0C587C */
    a3 += 4u;
    wr16(m, a5 + 0x09A4u, rd16(m, a3));            /* 0x0C5880 */
    a3 += 2u;
    wr16(m, a5 + 0x09A6u, rd16(m, a3));            /* 0x0C5884 */
    a3 += 2u;
    wr16(m, a5 + 0x09A8u, rd16(m, a3));            /* 0x0C5888 */
    a3 += 2u;
    wr16(m, a5 + 0x09AAu, rd16(m, a3));            /* 0x0C588C */
    a3 += 2u;
    wr32(m, a5 + 0x09A0u, rd32(m, a3));            /* 0x0C5890 */
    a3 += 4u;
    a0 = rd32(m, a3);                              /* 0x0C5894 movea.l (a3)+,a0 */
    a3 += 4u;
    wr32(m, a5 + 0x1C06u, rd32(m, a0));           /* 0x0C5896 move.l (a0)+,.. */
    a0 += 4u;
    r->a[0] = a0;
    wr32(m, a5 + 0x1BB4u, a0);                    /* 0x0C589A */
    wr16(m, a5 + 0x1C0Au, rd16(m, a3));            /* 0x0C589E */
    a3 += 2u;
    wr16(m, a5 + 0x1C0Cu, rd16(m, a3));            /* 0x0C58A2 */
    a3 += 2u;

    d6 = 0x00616000u;                              /* 0x0C58A6 */
    d7 = 0x0003u;                                  /* 0x0C58AC moveq #3,d7 */
    for (;;) {
        wr32(m, a4 + 0x08u, rd32(m, a3));          /* 0x0C58AE */
        a3 += 4u;
        wr32(m, a4 + 0x0Cu, rd32(m, a3));          /* 0x0C58B2 */
        a3 += 4u;
        wr32(m, a4 + 0x2Cu, rd32(m, a3));          /* 0x0C58B6 */
        a3 += 4u;
        wr32(m, a4 + 0x34u, rd32(m, a3));          /* 0x0C58BA */
        a3 += 4u;
        r->d[0] = rd32(m, a3);                     /* 0x0C58BE move.l (a3)+,d0 */
        a3 += 4u;
        wr32(m, a4 + 0x04u, d6);                   /* 0x0C58C0 move.l d6,4(a4) */
        w = rd16(m, a3);                           /* 0x0C58C4 move.w (a3)+,(a4) */
        a3 += 2u;
        wr16(m, a4, w);
        if (w != 0u) {                             /* 0x0C58C6 beq 0x0C58DC */
            ea_spr_blocks(m, r, a4, r->d[0]);      /* 0x0C58C8 bsr 0x0C64F8 */
            wr16(m, a4 + 0x1Cu, rd16(m, a5 + 0x1C0Au)); /* 0x0C58CC */
            wr16(m, a4 + 0x1Eu, rd16(m, a5 + 0x1C0Cu)); /* 0x0C58D2 */
            ea_slot_pair(m, r, a5, a4, d7);         /* 0x0C58D8 bsr 0x0C6548 */
        }
        d6 -= 0x00002000u;                         /* 0x0C58DC subi.l #0x2000,d6 */
        a4 += 0x3Cu;                               /* 0x0C58E2 lea 0x3C(a4),a4 */
        d7 = (uint16_t)(d7 - 1u);                  /* 0x0C58E6 dbra d7 */
        if (d7 == 0xFFFFu)
            break;
    }

    wr16(m, a5 + 0x1C04u, 0xFFFFu);                /* 0x0C58EA */
    ea_carry_slots(m, a5);                         /* 0x0C58F0 bsr 0x0C6516 */
    wr16(m, a5 + 0x1C16u, 0x0707u);                /* 0x0C58F4 */
    wr16(m, a5 + 0x1C18u, 0xFFFFu);                /* 0x0C58FA */
    wr16(m, a5 + 0x1C1Au, 0xFFFFu);                /* 0x0C5900 */
    wr32(m, a5 + 0x1C1Cu, 0u);                     /* 0x0C5906 */
    r->d[0] = set_word(r->d[0], rd16(m, a5 - 0x6104u)); /* 0x0C590A */
    /* 0x0C590E: move.w (0x0C591A,PC,D0.w) -> A5+0x1C28 (byte-offset word table) */
    wr16(m, a5 + 0x1C28u,
         rd16(m, 0x000C591Au
                   + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0]));

    r->a[3] = a3;
    r->a[4] = a4;
    r->d[6] = d6;
    r->d[7] = d7;                                  /* moveq #3 cleared the high word */
    r->a[7] = sp + 4u;                             /* 0x0C5918 rts */
    return 0;
}
