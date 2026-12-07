/* ROM 0x13729E: per-frame body of the attract/"image" text banner object.
 * First 0x137FCA advances the object's +0x0C scroll word (from its +0x10
 * velocity while it is negative, otherwise the fixed -0x40000 step), stores
 * the resulting row in A5-0x7F06 / A5+0x1C0C and, while the row has reached
 * +0x2E, blits the next strip of the pointer table at 0x138066 into gfx RAM
 * at 0x612000 (0x132902, XOR mask 0x00E80000).
 * Then the object either falls (+0x20 signed; velocity +0x1C added into
 * +0x14/+0x18, gravity 0x1000 and 0x1B10) or follows the sine table at 0x1B54
 * for +0x18 (index from +0x24 >> 8). Either way 0x137F66 queues two 0x12C348
 * glyph strings (the two "MISSION 1" / "RED AFTER IMAGE" banners), 0x13807A
 * pushes the sprite records, 0x13836A cycles +0x26 and 0x138176 queues the
 * table-driven overlay record at 0x1381C2.
 *
 *   13729E  bsr 137FCA ; tst.l $20(a4) ; bpl 1372E2
 *   1372AA  (falling) tst.l $1c(a4) ; bpl +6 ; d0 = $1c(a4) ; add.l d0,$14(a4)
 *           addi.l #$1000,$1c(a4)
 *   1372C0  d0 = $20(a4) ; add.l d0,$18(a4) ; addi.l #$1b10,$20(a4)
 *   1372D0  bsr 137F66 ; bsr 13807A ; bsr 13836A ; bsr 138176 ; rts
 *   1372E2  d0 = $24(a4) ; addi.w #$400,$24(a4) ; lsr.w #8 ; ext.w ; *4
 *           d0 = (0x1b54,d0.w) ; lsl.l #2 ; addi.l #$fe380000 ; $18(a4) = d0
 *   137308  bsr 137F66 ; bsr 13807A ; bsr 13836A ; bsr 138176 ; rts */
#include "ea_auto.h"

/* 0x132902: strip blit. src points at {width.w, height.w, longs...}; the
 * two words are used as counts-1. A5 bits select one of four step pairs at
 * 0x13295A; the XOR mask is (arg word 0xE8 << 16). D7 is deliberately left
 * modified by the ROM (the movem restore list omits it). */
static void Sub_132902(const f3mem_t *m, f3regs_t *r, uint32_t src,
                       uint32_t dst, uint16_t arg_off, uint16_t arg_mode,
                       uint32_t arg_mask)
{
    uint32_t a0 = src, a1 = dst;
    uint16_t d0, d1, d2, d3, d7;
    uint32_t d5 = arg_mask;
    uint32_t d4, a2;
    int rows, cols;

    d0 = rd16(m, a0);                             /* 0x13291A move.w (a0)+,d0 */
    a0 += 2u;
    d1 = rd16(m, a0);                             /* 0x13291C move.w (a0)+,d1 */
    a0 += 2u;
    d0 = (uint16_t)(d0 - 1u);                     /* 0x13291E subq.w */
    d1 = (uint16_t)(d1 - 1u);                     /* 0x132920 subq.w */

    d5 &= 0xFFFF0000u;                            /* 0x132922 clr.w d5 */
    d4 = (d5 >> 30) & 3u;                         /* 0x132924 bfextu {0:2} */
    a2 = rd32(m, 0x13295Au + 4u * d4);            /* 0x132928/0x13292C */
    switch (a2) {                                 /* 0x132930 jsr (a2) */
    case 0x132974u:                               /* 0x132974 */
        d2 = 0xFFFCu;
        d3 = 0x0100u;
        a1 = a1 + (uint32_t)((int32_t)(int16_t)d1 * 4);
        break;
    case 0x132982u:                               /* 0x132982 */
        d2 = 0x0004u;
        d3 = 0xFF00u;
        a1 = a1 + (uint32_t)(int32_t)(int16_t)(uint16_t)(d0 << 7);
        break;
    case 0x132992u:                               /* 0x132992 */
        d2 = 0xFFFCu;
        d3 = 0xFF00u;
        a1 = a1 + (uint32_t)((int32_t)(int16_t)d1 * 4);
        a1 = a1 + (uint32_t)(int32_t)(int16_t)(uint16_t)(d0 << 7);
        break;
    default:                                      /* 0x13296A */
        d2 = 0x0004u;
        d3 = 0x0100u;
        break;
    }

    d5 = (d5 & 0xFF00FFFFu)                       /* 0x132932 bfins d6,d5{7:9} */
         | ((uint32_t)(arg_mode & 0x01FFu) << 16);

    a2 = arg_off;                                 /* 0x132936 movea.w $10(a6),a2 */
    cols = (int16_t)d0;
    rows = (int16_t)d1;
    d7 = 0u;
    for (int i = 0; i <= cols; i++) {
        d7 = (uint16_t)a2;                        /* 0x13293A move.w a2,d7 */
        for (int j = 0; j <= rows; j++) {
            uint32_t v = rd32(m, a0);             /* 0x13293E move.l (a0)+,d6 */
            a0 += 4u;
            v ^= d5;                              /* 0x132940 eor.l d5,d6 */
            wr32(m, (uint32_t)((int32_t)a1 + (int32_t)(int16_t)d7), v); /* 0x132942 */
            d7 = (uint16_t)(d7 + d2);             /* 0x132946 add.w d2,d7 */
        }
        a2 = (uint16_t)(a2 + (uint16_t)(int32_t)(int16_t)d3); /* 0x13294C adda.w d3,a2 */
    }

    r->d[7] = d7;                                 /* D7 is not restored by the ROM */
}

/* One character record from the 0x12C4EE-style table is 16 bytes; this picks
 * the per-glyph x advance helpers of 0x12C4EE/0x12CAEE/0x12D0EE. */
static uint16_t glyph_adv(const f3mem_t *m, uint32_t par, uint8_t ch, uint32_t field)
{
    int16_t off = (int16_t)((int16_t)(int8_t)ch - 0x20);
    off = (int16_t)(off << 4);
    return rd16(m, par + field + (uint32_t)(int32_t)off);
}

/* 0x12C40A: emit one sprite-queue record per character of the NUL-terminated
 * string at A1, using the glyph table A0 and the crate at A6. */
static void Sub_12C40A(const f3mem_t *m, uint32_t a1, uint32_t a0,
                       uint16_t arg_c, uint16_t arg_e, uint16_t arg_10,
                       uint16_t arg_12, uint16_t arg_14, uint16_t arg_16)
{
    uint32_t a5 = 0x408000u;                      /* A5 = F3_A5 for this object */
    uint32_t d0 = arg_c, d1 = arg_e;
    uint16_t d2 = (uint16_t)(~(arg_12) & 0xFFu);
    uint32_t d4, d6, a2, a3;

    d2 = (uint16_t)(d2 + 1u);                     /* 0x12C420 addq.w #1,d2 */

    for (;;) {
        uint8_t ch = rd8(m, a1);                  /* 0x12C422 move.b (a1)+,d4 */
        a1 += 1u;
        if (ch == 0u)                             /* 0x12C424 beq $12C48A */
            return;

        d4 = (uint32_t)(int32_t)(int16_t)(int8_t)ch; /* 0x12C428 ext.w d4 */
        d4 = (uint16_t)(d4 - 0x20u);              /* 0x12C42A subi.w #$20 */
        d4 = (uint16_t)(d4 << 4);                 /* 0x12C42E lsl.w #4 */
        a2 = a0 + (uint32_t)(int32_t)(int16_t)(uint16_t)d4; /* 0x12C430 */

        d4 = rd16(m, a2 + 0x4u);                  /* 0x12C434 move.w $4(a2),d4 */
        d4 = (uint32_t)((int32_t)(int16_t)(uint16_t)d4
                        * (int32_t)(int16_t)d2);  /* 0x12C438 muls.w d2,d4 */
        d4 = (uint32_t)((int32_t)d4 >> 8);        /* 0x12C43A asr.l #8 */
        d4 = (uint16_t)(d4 + (uint16_t)d0);       /* 0x12C43C add.w d0,d4 */

        d6 = (uint32_t)(arg_16 & 7u);             /* 0x12C43E/0x12C442 */
        a3 = a5 + 0x1CF0u + (uint32_t)((int32_t)(int16_t)(uint16_t)d6 * 2);
        if (rd16(m, a3) != 0u) {                  /* 0x12C44E tst.w/beq */
            wr16(m, a3, (uint16_t)(rd16(m, a3) - 1u)); /* 0x12C452 subq.w */
            a3 = a5 + 0x1D00u + (uint32_t)((int32_t)(int16_t)(uint16_t)d6 * 4);
            d6 = a3;                              /* 0x12C45C move.l a3,d6 */
            a3 = rd32(m, a3);                     /* 0x12C45E movea.l (a3),a3 */
            a3 -= 2u; wr16(m, a3, 0u);            /* 0x12C460 clr.w -(a3) */
            a3 -= 2u; wr16(m, a3, 0u);            /* 0x12C462 */
            a3 -= 2u; wr16(m, a3, arg_10);        /* 0x12C464 */
            a3 -= 2u; wr16(m, a3, (uint16_t)d1);  /* 0x12C468 */
            a3 -= 2u; wr16(m, a3, (uint16_t)d4);  /* 0x12C46A */
            a3 -= 2u; wr16(m, a3, arg_12);        /* 0x12C46C */
            a3 -= 2u; wr16(m, a3, arg_14);        /* 0x12C470 */
            a3 -= 4u; wr32(m, a3, rd32(m, a2));   /* 0x12C474 move.l (a2),-(a3) */
            wr32(m, d6, a3);                      /* 0x12C476 move.l a3,(d6.l) */
        }

        d4 = rd16(m, a2 + 0x8u);                  /* 0x12C47A move.w $8(a2),d4 */
        d4 = (uint32_t)((int32_t)(int16_t)(uint16_t)d4
                        * (int32_t)(int16_t)d2);  /* 0x12C47E muls.w d2,d4 */
        d4 = d4 << 8;                             /* 0x12C480 asl.l #8 */

        /* 0x12C482..0x12C486: swap d0 ; add.l d4,d0 ; swap d0 -> the low word
         * advances and the high word takes the carry's low half. */
        {
            uint32_t t = (d0 << 16) | (d0 >> 16);
            t += d4;
            d0 = (t << 16) | (t >> 16);
        }
    }
}

/* 0x12C48C / 0x12C4BE: sum the string's +8 advance, scale it by the +0x12
 * blend word and subtract (half of) it from the +0x0C start column, then run
 * 0x12C40A. */
static void Sub_12C48C(const f3mem_t *m, uint32_t a1, uint32_t a0, int halve,
                       uint16_t arg_c, uint16_t arg_e, uint16_t arg_10,
                       uint16_t arg_12, uint16_t arg_14, uint16_t arg_16)
{
    uint32_t a2 = a1;
    uint16_t d0 = 0u;
    uint16_t d1;
    uint32_t t;

    for (;;) {
        uint8_t ch = rd8(m, a2);                  /* 0x12C490 move.b (a2)+,d1 */
        a2 += 1u;
        if (ch == 0u)                             /* 0x12C492 beq */
            break;
        d1 = (uint16_t)(int16_t)(int8_t)ch;       /* 0x12C496 ext.w */
        d1 = (uint16_t)(d1 - 0x20u);              /* 0x12C498 subi.w #$20 */
        d1 = (uint16_t)(d1 << 4);                 /* 0x12C49C lsl.w #4 */
        d0 = (uint16_t)(d0 + glyph_adv(m, a0, ch, 0x8u)); /* 0x12C49E add.w */
    }

    d1 = (uint16_t)(~(arg_12) & 0xFFu);           /* 0x12C4A4..0x12C4AE */
    d1 = (uint16_t)(d1 + 1u);
    t = (uint32_t)((int32_t)(int16_t)d0 * (int32_t)(int16_t)d1); /* 0x12C4B0 */
    t = (uint32_t)((int32_t)t >> 8);              /* 0x12C4B2 asr.l #8 */
    if (halve)
        t = (uint32_t)((int32_t)t >> 1);          /* 0x12C4B4 asr.l #1 */
    arg_c = (uint16_t)(arg_c - (uint16_t)t);      /* 0x12C4B6 sub.w d0,$c(a6) */

    Sub_12C40A(m, a1, a0, arg_c, arg_e, arg_10, arg_12, arg_14, arg_16);
}

/* 0x12C348: glyph-string queue dispatcher. Mode & 0xF picks a {routine, table}
 * pair from the 8-byte records at 0x12C38A (indices 9-15 are null). All of
 * D0-D7/A0-A3 are saved and restored, so only memory changes. */
static void Sub_12C348(const f3mem_t *m, uint32_t src, uint16_t arg_c,
                       uint16_t arg_e, uint16_t arg_10, uint16_t arg_12,
                       uint16_t arg_14, uint16_t arg_16, uint16_t mode)
{
    static const uint32_t code[16] = {
        0x12C40Au, 0x12C48Cu, 0x12C4BEu, 0x12C40Au, 0x12C48Cu, 0x12C4BEu,
        0x12C40Au, 0x12C48Cu, 0x12C4BEu, 0u, 0u, 0u, 0u, 0u, 0u, 0u
    };
    unsigned idx = (unsigned)(mode & 0xFu);
    uint32_t par = 0x12C4EEu + 0x600u * (uint32_t)(idx / 3u);

    if (src == 0u)                                /* 0x12C350 tst.l/beq */
        return;
    if (code[idx] == 0u)                          /* 0x12C364 tst.l/beq */
        return;

    if (code[idx] == 0x12C40Au)
        Sub_12C40A(m, src, par, arg_c, arg_e, arg_10, arg_12, arg_14, arg_16);
    else
        Sub_12C48C(m, src, par, code[idx] == 0x12C48Cu, arg_c, arg_e,
                   arg_10, arg_12, arg_14, arg_16);
}

/* 0x137F66: queue the two banner strings through the 0x12C348 dispatcher.
 * Bails out when the sprite queue lock A5+0x34FE is set. */
static void Sub_137F66(const f3mem_t *m)
{
    if (rd16(m, 0x408000u + 0x34FEu) != 0u)       /* 0x137F66 tst.w/beq */
        return;
    Sub_12C348(m, 0x00138890u, 0x00A0u, 0x0040u, 0x001Cu, 0x0000u,
               0x0080u, 0x0000u, 0x0001u);        /* 0x137F70..0x137F92 */
    Sub_12C348(m, 0x0013889Au, 0x00A0u, 0x0060u, 0x001Cu, 0x0000u,
               0x0000u, 0x0000u, 0x0001u);        /* 0x137F9C..0x137FBE */
}

/* 0x137FCA: scroll one row, then blit the next strip of the 0x138066 table. */
static void Sub_137FCA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t d0, d1;
    uint16_t w;
    uint32_t a0;

    if ((int16_t)rd16(m, a4 + 0x000Cu) > (int16_t)0xFF30) { /* 0x137FCA cmpi/bgt */
        r->d[0] = 0xFFFC0000u;                    /* 0x137FEC move.l #$fffc0000,d0 */
        wr32(m, a4 + 0x000Cu, rd32(m, a4 + 0x000Cu) + r->d[0]); /* 0x137FF2 */
    } else if ((int32_t)rd32(m, a4 + 0x0010u) < 0) { /* 0x137FD4 tst.l/bpl */
        r->d[0] = rd32(m, a4 + 0x0010u);          /* 0x137FDC */
        wr32(m, a4 + 0x0010u, rd32(m, a4 + 0x0010u) + 0x6F8u); /* 0x137FE0 */
        wr32(m, a4 + 0x000Cu, rd32(m, a4 + 0x000Cu) + r->d[0]); /* 0x137FF2 */
    }

    w = rd16(m, a4 + 0x000Cu);                    /* 0x137FF6 move.w $c(a4),d0 */
    r->d[0] = w;
    wr16(m, a5 - 0x7F06u, w);                     /* 0x137FFA */
    if ((int16_t)w <= 0) {                        /* 0x137FFE bgt */
        r->d[1] = (uint16_t)(w + 0x1C0u);         /* 0x138006 addi.w */
        wr16(m, a5 + 0x1C0Cu, (uint16_t)r->d[1]); /* 0x13800C */
    }

    if ((int16_t)w > (int16_t)rd16(m, a4 + 0x002Eu)) { /* 0x138010 cmp/bgt */
        r->d[0] = w;
        return;                                   /* 0x138064 rts */
    }

    d0 = rd16(m, a4 + 0x002Cu);                   /* 0x138018 move.w $2c(a4),d0 */
    r->d[0] = d0;
    a0 = rd32(m, 0x138066u + 4u * (uint32_t)(int32_t)(int16_t)(uint16_t)d0);
    if (a0 == 0u) {                               /* 0x13801C tst.l/beq */
        r->d[0] = d0;
        return;
    }
    r->a[0] = a0;

    d1 = (uint16_t)rd16(m, a0);                   /* 0x138030 move.w (a0),d0 */
    d1 = (uint16_t)(d1 << 4);                     /* 0x138032 lsl.w #4 */
    wr16(m, a4 + 0x002Eu,                         /* 0x138034 sub.w d0,$2e(a4) */
         (uint16_t)(rd16(m, a4 + 0x002Eu) - d1));
    d0 = (uint16_t)rd16(m, a4 + 0x002Eu);         /* 0x138038 move.w $2e(a4),d0 */
    d0 = (uint32_t)(int32_t)(int16_t)d0 >> 4;     /* 0x13803C asr.w #4 */
    d0 &= 0x1Fu;                                  /* 0x13803E andi.w #$1f */
    d0 = (uint16_t)(d0 << 8);                     /* 0x138042 lsl.w #8 */
    r->d[0] = d0;

    Sub_132902(m, r, a0, 0x00612000u, (uint16_t)d0, 0x00E8u, 0x02000000u);
    wr16(m, a4 + 0x002Cu,                         /* 0x138060 addq.w #1 */
         (uint16_t)(rd16(m, a4 + 0x002Cu) + 1u));
}

/* 0x138176: queue the overlay record picked by +0x28 from the table at
 * 0x1381C2, positioned at (0x48 - +0x8, 0xFE48 - +0xC). */
static void Sub_138176(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t a0, a1;
    uint16_t d0, d1;

    if (rd16(m, a5 + 0x34FEu) != 0u)              /* 0x138176 tst.w/beq */
        return;

    d0 = rd16(m, a4 + 0x0028u);                   /* 0x138180 move.w $28(a4),d0 */
    a0 = rd32(m, 0x1381C2u + 4u * (uint32_t)(int32_t)(int16_t)d0);
    d0 = 0x0048u;                                 /* 0x13818C move.w #$48,d0 */
    d1 = 0xFE48u;                                 /* 0x138190 move.w #$fe48,d1 */
    d0 = (uint16_t)(d0 - rd16(m, a4 + 0x0008u));  /* 0x138194 sub.w */
    d1 = (uint16_t)(d1 - rd16(m, a4 + 0x000Cu));  /* 0x138198 sub.w */
    /* The ROM's D0/D1 word writes leave the upper halves alone (verified by
     * the bit-exact 0x1373DE port of this same callee). */
    r->d[0] = set_word(r->d[0], d0);
    r->d[1] = set_word(r->d[1], d1);
    r->a[0] = a0;

    a1 = rd32(m, a5 + 0x1D10u);                   /* 0x1381A2 movea.l */
    r->a[1] = a1;
    if (rd16(m, a5 + 0x1CF8u) == 0u)              /* 0x13819C tst.w/beq */
        return;

    a1 -= 2u; wr16(m, a1, 0u);                    /* 0x1381A6 clr.w -(a1) */
    a1 -= 2u; wr16(m, a1, 0u);                    /* 0x1381A8 */
    a1 -= 2u; wr16(m, a1, 0x007Cu);               /* 0x1381AA */
    a1 -= 2u; wr16(m, a1, d1);                    /* 0x1381AE */
    a1 -= 2u; wr16(m, a1, d0);                    /* 0x1381B0 */
    a1 -= 2u; wr16(m, a1, 0u);                    /* 0x1381B2 */
    a1 -= 2u; wr16(m, a1, 0u);                    /* 0x1381B4 */
    a1 -= 4u; wr32(m, a1, a0);                    /* 0x1381B6 move.l a0,-(a1) */
    wr16(m, a5 + 0x1CF8u,                         /* 0x1381B8 subq.w #1 */
         (uint16_t)(rd16(m, a5 + 0x1CF8u) - 1u));
    wr32(m, a5 + 0x1D10u, a1);                    /* 0x1381BC */
    r->a[1] = a1;
}

/* 0x13836A: cycle the two-frame index +0x26. */
static void Sub_13836A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr16(m, a4 + 0x0026u, (uint16_t)(rd16(m, a4 + 0x0026u) + 1u)); /* 0x13836A */
    wr16(m, a4 + 0x0026u, (uint16_t)(rd16(m, a4 + 0x0026u) & 3u)); /* 0x13836E */
}

int Ea_13729E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0;

    Sub_137FCA(m, r);                             /* 0x13729E bsr.w */

    if ((int32_t)rd32(m, a4 + 0x0020u) < 0) {     /* 0x1372A2 tst.l/bpl */
        if ((int32_t)rd32(m, a4 + 0x001Cu) < 0) { /* 0x1372AA tst.l/bpl */
            d0 = rd32(m, a4 + 0x001Cu);           /* 0x1372B0 */
            wr32(m, a4 + 0x0014u, rd32(m, a4 + 0x0014u) + d0); /* 0x1372B4 */
            wr32(m, a4 + 0x001Cu, rd32(m, a4 + 0x001Cu) + 0x1000u); /* 0x1372B8 */
        }
        d0 = rd32(m, a4 + 0x0020u);               /* 0x1372C0 */
        wr32(m, a4 + 0x0018u, rd32(m, a4 + 0x0018u) + d0); /* 0x1372C4 */
        wr32(m, a4 + 0x0020u, rd32(m, a4 + 0x0020u) + 0x1B10u); /* 0x1372C8 */
        r->d[0] = d0;
    } else {
        d0 = rd16(m, a4 + 0x0024u);               /* 0x1372E2 move.w $24(a4),d0 */
        wr16(m, a4 + 0x0024u,                     /* 0x1372E6 addi.w #$400 */
             (uint16_t)(rd16(m, a4 + 0x0024u) + 0x400u));
        d0 = (d0 & 0xFFFFu) >> 8;                 /* 0x1372EC lsr.w #8 */
        d0 = (uint32_t)(int32_t)(int16_t)(int8_t)d0; /* 0x1372EE ext.w */
        d0 = (uint16_t)(d0 + d0);                 /* 0x1372F0 add.w */
        d0 = (uint16_t)(d0 + d0);                 /* 0x1372F2 add.w */
        r->a[0] = 0x00001B54u;                    /* 0x1372F4 lea $1b54.w,a0 */
        d0 = rd32(m, 0x1B54u + (uint32_t)(int32_t)(int16_t)(uint16_t)d0); /* 0x1372F8 */
        d0 = d0 << 2;                             /* 0x1372FC lsl.l #2 */
        d0 = d0 + 0xFE380000u;                    /* 0x1372FE addi.l */
        wr32(m, a4 + 0x0018u, d0);                /* 0x137304 */
        r->d[0] = d0;
    }

    Sub_137F66(m);                                /* 0x1372D0/0x137308 bsr.w */
    push_long(m, r, 0x1372D4u);                   /* 0x1372D4 bsr.w $13807A */
    Ea_13807A(m, r);
    Sub_13836A(m, r);                             /* 0x1372D8 bsr.w */
    Sub_138176(m, r);                             /* 0x1372DC bsr.w */

    r->a[7] += 4u;                                /* 0x1372E0/0x137318 rts */
    return 0;
}
