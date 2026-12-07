/* ROM 0x136698: the entry MAME reaches inside a table of 4-byte sprite
 * records. Those bytes decode as a chain of "ori.b #imm,D2 / ori.b #imm,D0"
 * instructions that OR 0xBE into D2.b and 0x70 into D0.b, and execution then
 * falls through into the box blitter at 0x1366E8.
 *
 * 0x1366E8 projects the two corners of a rotated box:
 *   - the frame index A5-0x6104 & 7 picks a 4-byte record through the table
 *     at 0x136354 (corner deltas at +6/+8) and an 8-byte row of 0x134F86
 *     (subtracted, plus 0xE on the second axis), then scales both axes by
 *     0x10 and by the zoom word A5+0x36DA, clamps each 16.16 result into the
 *     screen window and rounds it to integer pixels (six stack locals).
 *   - the X extent and the Y extent become the two strip counts.
 *   - the strips are emitted as command records into the four sprite rings
 *     A5+0x1CF8/0x1CFA/0x1CFC/0x1CFE (pointers A5+0x1D10/14/18/1C), 0x10
 *     pixels per record, with the per-frame command word at
 *     0x13690C + (frame & 7) * 2 and the run length from the 0x1368EA table. */
#include "ea_auto.h"

/* One 18-byte command record: the record is built downwards from the ring
 * pointer like every other queue in this bank. */
static void s_blk(const f3mem_t *m, f3regs_t *r, uint32_t a5, uint32_t cnt_off,
                  uint32_t ring_off, uint16_t cmd, uint16_t w1, uint16_t w2,
                  uint16_t w3, uint16_t w4, uint32_t sprite)
{
    uint16_t n = rd16(m, a5 + cnt_off);
    uint32_t p;

    if (n == 0u)                                   /* tst.w ; beq */
        return;
    p = rd32(m, a5 + ring_off);                    /* movea.l (a5),a2 */
    p -= 2u; wr16(m, p, 0u);                       /* clr.w -(a2) */
    p -= 2u; wr16(m, p, 0u);                       /* clr.w -(a2) */
    p -= 2u; wr16(m, p, cmd);
    p -= 2u; wr16(m, p, w1);
    p -= 2u; wr16(m, p, w2);
    p -= 2u; wr16(m, p, w3);
    p -= 2u; wr16(m, p, w4);
    p -= 4u; wr32(m, p, sprite);
    wr16(m, a5 + cnt_off, (uint16_t)(n - 1u));     /* subq.w #1 */
    wr32(m, a5 + ring_off, p);
    r->a[2] = p;                                   /* A2 keeps the last record */
}

int Ea_136698(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2];
    uint32_t d3, d4, d5;
    uint32_t a0, a1;
    uint16_t x1, x2, y1, y2, wcnt, hcnt, frame;

    /* 0x136698..0x1366E6: the record bytes, executed as code */
    d2 = set_word(d2, (uint16_t)((uint16_t)d2 | 0x001Au)); /* ori.b #$1a,d2 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 | 0x0000u)); /* ori.b #0,d0 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 | 0x0000u));
    d2 = set_word(d2, (uint16_t)((uint16_t)d2 | 0x009Au));
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 | 0x0070u)); /* 0x1366A8 */
    d2 = set_word(d2, (uint16_t)((uint16_t)d2 | 0x009Eu));
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 | 0x0000u));
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 | 0x0000u));
    d2 = set_word(d2, (uint16_t)((uint16_t)d2 | 0x0082u));
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 | 0x0000u));
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 | 0x0000u));
    d2 = set_word(d2, (uint16_t)((uint16_t)d2 | 0x00B2u));
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 | 0x0000u));
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 | 0x0000u));
    d2 = set_word(d2, (uint16_t)((uint16_t)d2 | 0x001Au));
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 | 0x0000u));
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 | 0x0000u));
    d2 = set_word(d2, (uint16_t)((uint16_t)d2 | 0x001Eu));
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 | 0x0000u));
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 | 0x0000u));

    /* 0x1366E8 lea -$c(a7),a7 */
    r->a[7] = sp - 12u;

    /* 0x1366EC..0x13671E: the two corner sources of this frame */
    frame = (uint16_t)(rd16(m, a5 - 0x6104u) & 0x0007u);
    a0 = rd32(m, 0x00136354u + (uint32_t)frame * 4u);   /* 0x1366F8 */
    d1 = set_word(d1, rd16(m, a0 + 0x6u));              /* 0x1366FC */
    d2 = set_word(d2, rd16(m, a0 + 0x8u));              /* 0x136700 */
    a0 = 0x00134F86u + (uint32_t)frame * 8u;            /* 0x136708 */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 - rd16(m, a0 + 0x4u))); /* 0x13670C */
    d2 = set_word(d2, (uint16_t)((uint16_t)d2 - rd16(m, a0 + 0x6u))); /* 0x136710 */
    d2 = set_word(d2, (uint16_t)((uint16_t)d2 + 0x000Eu));  /* 0x136714 */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 << 4));   /* 0x136718 lsl.w #4 */
    d2 = set_word(d2, (uint16_t)((uint16_t)d2 << 4));   /* 0x13671A */
    d3 = set_word(0u, d1);                              /* 0x13671C move.w d1,d3 */
    d4 = set_word(0u, d2);                              /* 0x13671E move.w d2,d4 */
    d0 = set_word(d0, rd16(m, a5 + 0x36DAu));           /* 0x136720 the zoom */

    /* 0x136724..0x136746: first axis, clamp to [0, 0x5B0] then scale */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 - 0x0408u));
    if ((int16_t)d1 < 0)                                /* 0x136728 bge */
        d1 = set_word(d1, 0u);
    if ((int16_t)d1 > 0x05B0)                           /* 0x136734 ble */
        d1 = set_word(d1, 0x05B0u);
    d1 = (uint32_t)(int32_t)(int16_t)d1 * (int32_t)(int16_t)d0; /* 0x13673C muls.w */
    d1 = (uint32_t)((int32_t)d1 >> 7);                  /* 0x13673E asr.l #7 */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 + 0x0130u)); /* 0x136740 */
    d1 = set_word(d1, (uint16_t)((int16_t)d1 >> 4));    /* 0x136744 asr.w #4 */
    x1 = (uint16_t)d1;                                  /* 0x136746 move.w d1,(a7) */
    wr16(m, sp - 12u, x1);

    /* 0x136748..0x13676A: second axis, clamp to [0, -0x5B0] then scale */
    d3 = set_word(d3, (uint16_t)((uint16_t)d3 - 0x09A8u));
    if ((int16_t)d3 > 0)                                /* 0x13674C ble */
        d3 = set_word(d3, 0u);
    if ((int16_t)d3 < (int16_t)0xFA50u)                 /* 0x136758 bge */
        d3 = set_word(d3, 0xFA50u);
    d3 = (uint32_t)(int32_t)(int16_t)d3 * (int32_t)(int16_t)d0;
    d3 = (uint32_t)((int32_t)d3 >> 7);
    d3 = set_word(d3, (uint16_t)((uint16_t)d3 + 0x0C80u));
    d3 = set_word(d3, (uint16_t)((int16_t)d3 >> 4));
    x2 = (uint16_t)d3;                                  /* 0x13676A move.w d3,2(a7) */
    wr16(m, sp - 10u, x2);

    /* 0x13676E..0x136790: third axis, clamp to [0, 0x458] */
    d2 = set_word(d2, (uint16_t)((uint16_t)d2 - 0x045Cu));
    if ((int16_t)d2 < 0)                                /* 0x136772 bge */
        d2 = set_word(d2, 0u);
    if ((int16_t)d2 > 0x0458)                           /* 0x13677E ble */
        d2 = set_word(d2, 0x0458u);
    d2 = (uint32_t)(int32_t)(int16_t)d2 * (int32_t)(int16_t)d0;
    d2 = (uint32_t)((int32_t)d2 >> 7);
    d2 = set_word(d2, (uint16_t)((uint16_t)d2 + 0x0230u));
    d2 = set_word(d2, (uint16_t)((int16_t)d2 >> 4));
    y1 = (uint16_t)d2;                                  /* 0x136790 move.w d2,4(a7) */
    wr16(m, sp - 8u, y1);

    /* 0x136794..0x1367B6: fourth axis, clamp to [0, -0x458] */
    d4 = set_word(d4, (uint16_t)((uint16_t)d4 - 0x08A4u));
    if ((int16_t)d4 > 0)                                /* 0x136798 ble */
        d4 = set_word(d4, 0u);
    if ((int16_t)d4 < (int16_t)0xFBA8u)                 /* 0x1367A4 bge */
        d4 = set_word(d4, 0xFBA8u);
    d4 = (uint32_t)(int32_t)(int16_t)d4 * (int32_t)(int16_t)d0;
    d4 = (uint32_t)((int32_t)d4 >> 7);
    d4 = set_word(d4, (uint16_t)((uint16_t)d4 + 0x0AD0u));
    d4 = set_word(d4, (uint16_t)((int16_t)d4 >> 4));
    y2 = (uint16_t)d4;                                  /* 0x1367B6 move.w d4,6(a7) */
    wr16(m, sp - 6u, y2);

    /* 0x1367BA..0x1367D0: the two strip counts */
    d0 = set_word(d0, (uint16_t)(x2 - x1 + 1u));        /* 0x1367BA..0x1367C2 */
    wcnt = (uint16_t)d0;
    wr16(m, sp - 4u, wcnt);
    d0 = set_word(d0, (uint16_t)(y2 - y1 + 1u));        /* 0x1367C6..0x1367D0 */
    hcnt = (uint16_t)d0;
    wr16(m, sp - 2u, hcnt);

    /* 0x1367D4..0x1367E4: the run table and the per-frame command word */
    a0 = 0x001368EAu;
    a1 = 0x0013690Cu + (uint32_t)frame * 2u;

    /* 0x1367E8..0x136854: horizontal strips of command (a1) */
    d0 = set_word(d0, x1);
    d1 = set_word(d1, y1);
    d2 = set_word(d2, y2);
    d3 = set_word(d3, wcnt);
    for (;;) {
        d4 = 0x10u;                                     /* 0x1367F6 moveq #$10 */
        if ((uint16_t)d3 < (uint16_t)d4)                /* 0x1367F8 bcc */
            d4 = set_word(d4, (uint16_t)d3);
        d5 = set_word(0u, rd16(m, a0 + (uint16_t)d4 * 2u)); /* 0x136800 */
        s_blk(m, r, a5, 0x1CF8u, 0x1D10u, rd16(m, a1), /* 0x136804..0x136826 */
              (uint16_t)d1, (uint16_t)d0, (uint16_t)d5, 0u, 0x001368CAu);
        s_blk(m, r, a5, 0x1CFAu, 0x1D14u, rd16(m, a1), /* 0x13682A..0x13684C */
              (uint16_t)d2, (uint16_t)d0, (uint16_t)d5, 0u, 0x001368D2u);
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 + (uint16_t)d4)); /* 0x136850 */
        d3 = set_word(d3, (uint16_t)((uint16_t)d3 - (uint16_t)d4)); /* 0x136852 */
        if ((int16_t)d3 <= 0)                           /* 0x136854 bgt */
            break;
    }

    /* 0x136856..0x1368C2: vertical strips of the same command */
    d0 = set_word(d0, x1);
    d1 = set_word(d1, x2);
    d2 = set_word(d2, y1);
    d3 = set_word(d3, hcnt);
    for (;;) {
        d4 = 0x10u;                                     /* 0x136864 moveq #$10 */
        if ((uint16_t)d3 < (uint16_t)d4)                /* 0x136866 bcc */
            d4 = set_word(d4, (uint16_t)d3);
        d5 = set_word(0u, rd16(m, a0 + (uint16_t)d4 * 2u)); /* 0x13686E */
        s_blk(m, r, a5, 0x1CFCu, 0x1D18u, rd16(m, a1), /* 0x136872..0x136894 */
              (uint16_t)d2, (uint16_t)d0, 0u, (uint16_t)d5, 0x001368DAu);
        s_blk(m, r, a5, 0x1CFEu, 0x1D1Cu, rd16(m, a1), /* 0x136898..0x1368BA */
              (uint16_t)d2, (uint16_t)d1, 0u, (uint16_t)d5, 0x001368E2u);
        d2 = set_word(d2, (uint16_t)((uint16_t)d2 + (uint16_t)d4)); /* 0x1368BE */
        d3 = set_word(d3, (uint16_t)((uint16_t)d3 - (uint16_t)d4)); /* 0x1368C0 */
        if ((int16_t)d3 <= 0)                           /* 0x1368C2 bgt */
            break;
    }

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = d4;
    r->d[5] = d5;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] = sp + 4u;                                  /* 0x1368C8 rts */
    return 0;
}
