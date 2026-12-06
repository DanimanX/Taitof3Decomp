/* ROM 0x00606A: score/number display dispatcher. The word at SP+4 selects a
 * Fixed (stack pass 2): d0=selector and d1=value kept live for the 0x0062D4 movem save; frame popped on rts.
 * case (jump table 0x006078); every case renders numbers as digit records
 * through 0x0062D4. d0-d1/a0 are saved and restored.
 *   0-4  0x0060A4: player score (long SP+6) -> record table 0x0060CA[sel]
 *   5-6  0x0060DE: 2-digit counter (SP+8) with colour word SP+6 written
 *                  into four records of 0x006120[sel]
 *   7    0x006128: two 2-digit counters with colour words
 *   8-10 0x00618E / 0x0061B8 / 0x0061E2: one 2-digit counter
 * Offsets below are from A7 after the movem (12 bytes): selector at +0x10,
 * arguments from +0x12.
 * Exercised by the capture (bit-exact): ROM 0x0060A4, 0x0062D4. The cases
 * 5-10 are translated but no capture reaches them yet (not counted). */
#include "bb_auto.h"

/* ROM 0x0062D4: write <ndigits> digit records (10 bytes apart) for the long
 * value at SP+6 into the records at SP+0x10, using the glyph table at SP+0xC
 * (one long per digit 0-9) and the powers of ten ending at 0x006362; leading
 * zeroes get the blank glyph 0x065860 (the last digit always shows), a
 * non-zero attribute byte SP+4 is stored at record+9. Every register is
 * saved and restored. */
void Bb_0062D4_draw(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7] - 32u;                /* 0x0062D4 movem.l d0-d4/a3-a4/a6,-(a7) */
    uint32_t sv[8] = { r->d[0], r->d[1], r->d[2], r->d[3], r->d[4], r->a[3], r->a[4], r->a[6] };
    uint32_t a6, a3, a4, d1;
    uint16_t d0, d4;
    uint8_t d2, d3;
    int i;

    for (i = 0; i < 8; i++)
        wr32(m, sp + 4u * (uint32_t)i, sv[i]);
    a6 = rd32(m, sp + 0x2Cu);                   /* 0x0062D8 */
    d1 = rd32(m, sp + 0x26u);                   /* 0x0062DC */
    a3 = rd32(m, sp + 0x30u);                   /* 0x0062E0 */
    d0 = (uint16_t)(1u - rd16(m, sp + 0x2Au));  /* 0x0062E4 moveq #1 ; sub.w $2a(a7),d0 */
    a4 = 0x00006362u + (uint32_t)((int32_t)(int16_t)d0 * 4); /* 0x0062EA lea $6362(pc,d0.w*4),a4 */
    d4 = rd16(m, sp + 0x24u);                   /* 0x0062F0 */
    d3 = 0u;                                    /* 0x0062F4 moveq #0,d3 */
    do {
        d2 = 0u;                                /* 0x0062F6 moveq #0,d2 */
        while (((d1 - rd32(m, a4)) & 0x80000000u) == 0u) { /* 0x0062F8 cmp.l (a4),d1 ; bmi */
            d1 -= rd32(m, a4);                  /* 0x0062FC sub.l (a4),d1 */
            d2 = (uint8_t)(d2 + 4u);            /* 0x0062FE addq.l #4,d2 */
        }
        if (d2 != 0u) {                         /* 0x006302 tst.b d2 ; beq */
            wr32(m, a3, rd32(m, a6 + d2));      /* 0x006306 move.l (a6,d2.w),(a3) */
            d3 = 1u;                            /* 0x00630A */
        } else if (d3 != 0u) {                  /* 0x00630E tst.b d3 ; beq */
            wr32(m, a3, rd32(m, a6));           /* 0x006312 */
        } else {
            wr32(m, a3, 0x00065860u);           /* 0x006316 blank glyph */
        }
        if ((uint8_t)d4 != 0u)                  /* 0x00631C tst.b d4 ; beq */
            wr8(m, a3 + 9u, (uint8_t)d4);       /* 0x006320 */
        a3 += 10u;                              /* 0x006324 */
        a4 += 4u;                               /* 0x006328 */
    } while (rd32(m, a4) != 0u);                /* 0x00632C tst.l (a4) ; bne */
    if (d3 == 0u)                               /* 0x006330 tst.b d3 ; bne */
        wr32(m, a3 - 10u, rd32(m, a6));         /* 0x006334 last digit shows 0 */
    r->a[7] += 4u;                              /* 0x006338 movem restores ; 0x00633C rts */
}

/* push the 16 bytes of arguments 0x0062D4 reads, call it, drop them */
static void digits(const f3mem_t *m, f3regs_t *r, uint32_t dest, uint32_t glyphs,
                   uint16_t n, uint32_t val, uint32_t ret)
{
    r->a[7] -= 4u; wr32(m, r->a[7], dest);      /* move.l #dest,-(a7) / pea (a0) */
    r->a[7] -= 4u; wr32(m, r->a[7], glyphs);    /* move.l #glyphs,-(a7) */
    r->a[7] -= 2u; wr16(m, r->a[7], n);         /* move.w #n,-(a7) */
    r->a[7] -= 4u; wr32(m, r->a[7], val);       /* move.l d1,-(a7) */
    r->a[7] -= 2u; wr16(m, r->a[7], 0u);        /* move.w #0,-(a7) */
    r->d[1] = val;                              /* 0x0060B6 move.l d1,-(a7) */
    push_long(m, r, ret);                       /* bsr.w 0x0062D4 */
    Bb_0062D4_draw(m, r);
    r->a[7] += 16u;                             /* adda.w #$10,a7 */
}

int Bb_00606A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7] - 12u;
    uint32_t a0;
    uint16_t sel;

    /* Whalefix: the dispatcher's d0=selector (0x00606E) and d1=value
     * (0x0060A4/0x0060F6/...) stay live in the movem frame that 0062D4
     * saves, so model them in r->d[]; the pop at 0x0060C4 restores them. */
    wr32(m, sp, r->d[0]);                       /* 0x00606A movem.l d0-d1/a0,-(a7) */
    wr32(m, sp + 4u, r->d[1]);
    wr32(m, sp + 8u, r->a[0]);
    r->a[7] = sp;
    sel = rd16(m, sp + 0x10u);                  /* 0x00606E move.w $10(a7),d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | sel;
    switch (sel) {                              /* 0x006072 jmp ([$6078,pc,d0.w*4]) */
    case 0: case 1: case 2: case 3: case 4:     /* 0x0060A4 */
        digits(m, r, rd32(m, 0x000060CAu + 4u * sel), 0x0000620Cu, 0x000Au,
               rd32(m, sp + 0x12u), 0x000060C0u);
        break;
    case 5: case 6:                             /* 0x0060DE */
        a0 = rd32(m, 0x0000610Cu + 4u * sel);
        wr16(m, a0 - 0x0Cu, rd16(m, sp + 0x12u));
        wr16(m, a0 - 0x02u, rd16(m, sp + 0x12u));
        wr16(m, a0 + 0x08u, rd16(m, sp + 0x12u));
        wr16(m, a0 + 0x12u, rd16(m, sp + 0x12u));
        digits(m, r, a0, 0x00006234u, 2u, rd16(m, sp + 0x14u), 0x00006116u); /* 0x0060FA-0x006116 */
        break;
    case 7:                                     /* 0x006128 */
        wr16(m, a5 - 0x2D6Cu, rd16(m, sp + 0x16u));
        wr16(m, a5 - 0x2D62u, rd16(m, sp + 0x16u));
        digits(m, r, 0x0040528Cu, 0x0000625Cu, 2u, rd16(m, sp + 0x18u), 0x00006154u);
        wr16(m, a5 - 0x2D58u, rd16(m, sp + 0x12u)); /* 0x006158 */
        wr16(m, a5 - 0x2D4Eu, rd16(m, sp + 0x12u));
        digits(m, r, 0x004052A0u, 0x0000625Cu, 2u, rd16(m, sp + 0x14u), 0x00006184u);
        break;
    case 8:                                     /* 0x00618E */
        digits(m, r, 0x004052E8u, 0x0000620Cu, 2u, rd16(m, sp + 0x12u), 0x000061AEu);
        break;
    case 9:                                     /* 0x0061B8 */
        digits(m, r, 0x004052FEu, 0x00006284u, 2u, rd16(m, sp + 0x12u), 0x000061D8u);
        break;
    case 10:                                    /* 0x0061E2 */
        digits(m, r, 0x00405A38u, 0x0000625Cu, 2u, rd16(m, sp + 0x12u), 0x00006202u);
        break;
    default:
        return -1;                              /* past the 11-entry table */
    }
    r->d[0] = rd32(m, sp);                      /* 0x0060C4 movem.l (a7)+,d0-d1/a0 */
    r->d[1] = rd32(m, sp + 4u);
    r->a[0] = rd32(m, sp + 8u);
    r->a[7] = sp + 12u + 4u;                    /* movem.l (a7)+,d0-d1/a0 ; rts */
    return 0;
}
