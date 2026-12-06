/* ROM 0x04A196: mid-function entry into 0x04A15C init (resolve first buffer
 * address via Line-A 0xA038, set up second buffer, and run 0x04A204 wave).
 * Fixed (r6): the 0xA038 frame SR word keeps the caller's live interrupt mask
 * (r->sr, supervisor S bit set) instead of a hard-coded 0x2000; the CCR is the
 * N/Z of the column word, as 0x04A196 move.w and the following move.w pushes set it. */
#include "bb_auto.h"

static int line_a_a038(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc, uint16_t col)
{
    uint32_t frame_a6;
    uint32_t sv_a0 = r->a[0], sv_a6 = r->a[6];

    r->a[7] -= 8u;
    /* SR at the trap: 0x04A196 move.w $64d4(d0.w*2),d0 set N/Z from the
     * column word (the pushes below are move.w to memory, which also set
     * N/Z from the source: 0x602 and the column again); the interrupt mask
     * is the live one, supervisor (S bit) set. */
    wr16(m, r->a[7] + 0u, (uint16_t)((r->sr & 0xFF00u) | 0x2000u |
                                     (col == 0u ? 0x04u : 0u) |
                                     ((col & 0x8000u) ? 0x08u : 0u)));
    wr32(m, r->a[7] + 2u, ret_pc);
    wr16(m, r->a[7] + 6u, 0x0028u);
    push_long(m, r, sv_a6);
    frame_a6 = r->a[7];
    r->a[6] = frame_a6;
    r->a[7] -= 8u;
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, sv_a0);
    r->d[0] = 0x00000038u;
    push_long(m, r, 0x000EA2DAu);
    if (Bb_0EE180(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, frame_a6 - 8u);
    r->a[0] = sv_a0;
    r->a[6] = rd32(m, frame_a6);
    r->a[7] = frame_a6 + 12u;
    return 0;
}

static void write_wave(const f3mem_t *m, f3regs_t *r, uint16_t count_m1, int backward)
{
    uint32_t a4 = r->a[4];
    uint16_t d0 = (uint16_t)r->d[0];
    uint32_t a0 = rd32(m, a4 + 0x12u);
    uint32_t d6 = rd32(m, a4 + 0x06u);
    uint16_t d7;

    for (d7 = count_m1; ; d7--) {
        uint32_t idx = d0 >> 8;
        int16_t wave = (int16_t)rd16(m, 0x00005D16u + idx * 2u);
        uint32_t amp = d6 >> 16;
        uint32_t prod = (uint32_t)((int32_t)(int16_t)amp * (int32_t)wave);
        uint32_t swapped = (prod << 16) | (prod >> 16);
        uint16_t out = (uint16_t)(swapped << 6);

        r->d[5] = amp;
        r->d[1] = (swapped & 0xFFFF0000u) | out;
        if (backward)
            a0 -= 2u;
        wr16(m, a0, out);
        if (!backward)
            a0 += 2u;
        d0 = (uint16_t)(d0 + rd16(m, a4 + 0x04u));
        d6 += rd32(m, a4 + 0x0Au);
        if (d7 == 0u)
            break;
    }
    r->d[0] = set_word(r->d[0], d0);
    r->d[6] = d6;
    r->d[7] = set_word(r->d[7], 0xFFFFu);
    r->a[0] = a0;
}

int Bb_04A196(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a4 = r->a[4];
    int16_t flip_idx = (int16_t)(uint16_t)r->d[0];
    uint16_t col, phase;

    col = rd16(m, (uint32_t)(0x000064D4 + (int32_t)flip_idx * 2)); /* 0x04A196 */
    r->d[0] = set_word(r->d[0], col);
    push_word(m, r, 0x0602u);                  /* 0x04A19E */
    push_word(m, r, col);                      /* 0x04A1A2 */
    if (line_a_a038(m, r, 0x0004A1A8u, col) < 0)  /* 0x04A1A4 dc.w $a038 */
        return -1;
    r->a[7] += 4u;                             /* 0x04A1A8 adda.w #4,a7 */
    r->d[0] += 0x0100u;                        /* 0x04A1AC addi.l #$100,d0 */
    wr32(m, a4 + 0x12u, r->d[0]);              /* 0x04A1B2 */

    a4 = a5 + 0x229Eu;                         /* 0x04A1B6 */
    r->a[4] = a4;
    wr16(m, a4 + 0x00u, 0u);                   /* 0x04A1BA */
    wr16(m, a4 + 0x02u, 0x0100u);              /* 0x04A1BE */
    wr16(m, a4 + 0x04u, 0x6C00u);              /* 0x04A1C4 */
    wr32(m, a4 + 0x06u, 0u);                   /* 0x04A1CA */
    wr32(m, a4 + 0x0Au, 0x0000A000u);          /* 0x04A1D2 */
    flip_idx = (int16_t)rd16(m, a5 - 0x8000u); /* 0x04A1DA */
    col = rd16(m, (uint32_t)(0x000064D4 + (int32_t)flip_idx * 2)); /* 0x04A1DE */
    r->d[0] = set_word(r->d[0], col);
    push_word(m, r, 0x0602u);                  /* 0x04A1E6 */
    push_word(m, r, col);                      /* 0x04A1EA */
    if (line_a_a038(m, r, 0x0004A1F0u, col) < 0)  /* 0x04A1EC dc.w $a038 */
        return -1;
    r->a[7] += 4u;                             /* 0x04A1F0 adda.w #4,a7 */
    r->d[0] += 0x0100u;                        /* 0x04A1F4 addi.l #$100,d0 */
    wr32(m, a4 + 0x12u, r->d[0]);              /* 0x04A1FA */
    wr16(m, a5 + 0x01A8u, 1u);                 /* 0x04A1FE */

    a4 = a5 + 0x2288u;                         /* 0x04A204 */
    r->a[4] = a4;
    phase = (uint16_t)(rd16(m, a4) + rd16(m, a4 + 2u)); /* 0x04A208-0x04A20A */
    r->d[0] = set_word(r->d[0], phase);
    wr16(m, a4, phase);                        /* 0x04A20E */
    write_wave(m, r, 0x007Fu, 1);              /* 0x04A210-0x04A23C */

    a4 = a5 + 0x229Eu;                         /* 0x04A240 */
    r->a[4] = a4;
    phase = (uint16_t)(rd16(m, a4) + rd16(m, a4 + 2u)); /* 0x04A244-0x04A246 */
    wr16(m, a4, phase);                        /* 0x04A24A */
    phase = (uint16_t)(rd16(m, a4) + rd16(m, a4 + 2u)); /* 0x04A24C-0x04A252 */
    r->d[0] = set_word(r->d[0], phase);
    wr16(m, a4, phase);                        /* 0x04A256 */
    write_wave(m, r, 0x005Fu, 0);              /* 0x04A258-0x04A284 */

    r->a[7] += 4u;                             /* 0x04A288 rts */
    return 0;
}
