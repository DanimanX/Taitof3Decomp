/* ROM 0x0C9D9A: reload the two 232-word 0x77FF/0x7008/0x700C fill columns in
 * gfx RAM (0x6262xx / 0x62B4xx / 0x62B6xx, shifted by 0x30 when the screen is
 * flipped), bump the A5+0x1C60 table index, run the 0x0CA0F0 pattern emitter
 * (which blits the table-selected 4-row pattern from ROM 0x074xxx into
 * 0x614000), clamp the A5+0x1BAC-derived ramp into A5+0x1BB0, and re-arm the
 * A5+0x1C42 continuation at 0x0C9DFC. */
#include "ea_auto.h"

/* 0x0C92A8: fill 0xE8 words with D0.w into 0x626230 (or 0x626200 on a flipped
 * screen); D1 ends at 0xFFFF, A0 at the byte after the fill. */
static void h_92A8(const f3mem_t *m, f3regs_t *r)
{
    uint16_t v = (uint16_t)r->d[0];
    uint32_t a0 = rd16(m, r->a[5] - 0x7EC2u) == 0u ? 0x00626230u : 0x00626200u;
    unsigned i;

    for (i = 0; i < 0xE8u; ++i) {
        wr16(m, a0, v);
        a0 += 2u;
    }
    r->d[1] = set_word(r->d[1], 0xFFFFu);          /* dbra d1 ran to -1 */
    r->a[0] = a0;
    r->a[7] += 4u;                                 /* 0x0C92C4 rts */
}

/* 0x0C9302: fill 0xE8 words with D0.w at A0 (plus 0x30 on an unflipped
 * screen); D1 ends at 0xFFFF, A0 at the byte after the fill. */
static void h_9302(const f3mem_t *m, f3regs_t *r, uint32_t a0)
{
    uint16_t v = (uint16_t)r->d[0];
    unsigned i;

    if (rd16(m, r->a[5] - 0x7EC2u) == 0u)          /* 0x0C9306 tst / bne */
        a0 += 0x30u;
    for (i = 0; i < 0xE8u; ++i) {
        wr16(m, a0, v);
        a0 += 2u;
    }
    r->d[1] = set_word(r->d[1], 0xFFFFu);
    r->a[0] = a0;
    r->a[7] += 4u;                                 /* 0x0C9316 rts */
}

/* 0x0C66BC: XOR-blit a small pattern.  Its stack args are the source header
 * (rows word, cols word, then rows*cols longs at src+4), the gfx destination
 * 0x614000, the column seed 0xFFB9, the row seed 4 and the 0x25C colour mask.
 * Each long is XORed with (0x25C & 0x3FF)<<16 and stored at
 * dst + ((row&0x1F)<<8) + (((seed+col)&0x3F)<<2).  D0-D6/A0-A1 are restored. */
static void h_C66BC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];                         /* return address here */
    uint32_t src = rd32(m, sp + 4u);
    uint32_t dst = rd32(m, sp + 8u);
    uint16_t cols = rd16(m, src + 2u);
    uint16_t rows = rd16(m, src);
    uint16_t rowseed = rd16(m, sp + 14u);
    uint16_t colseed = rd16(m, sp + 12u);
    uint32_t mask = (uint32_t)(rd16(m, sp + 16u) & 0x03FFu) << 16;
    uint32_t p = src + 4u;
    uint16_t row, col;

    for (row = 0; row < rows; ++row) {
        uint16_t d0 = colseed;
        uint16_t d1 = (uint16_t)(rowseed + row);
        for (col = 0; col < cols; ++col) {
            uint32_t d4 = ((uint32_t)(d1 & 0x1Fu) << 8)
                        | ((uint32_t)(d0 & 0x3Fu) << 2);
            uint32_t v = rd32(m, p);
            p += 4u;
            wr32(m, dst + (uint32_t)(int32_t)(int16_t)(uint16_t)d4, v ^ mask);
            d0 = (uint16_t)(d0 + 1u);
        }
    }
    r->a[7] = sp + 4u;                             /* 0x0C6710 rts */
}

/* 0x0CA0F0: load the long at 0xCA11C + A5+0x1C60*4 into D0; when positive,
 * emit its pattern through 0x0C66BC with the fixed 0x614000 destination. */
static void h_A0F0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x1C60u));               /* 0x0CA0F0 */
    r->a[0] = 0x0CA11Cu;                                              /* 0x0CA0F4 lea */
    r->d[0] = rd32(m, 0x0CA11Cu
                   + (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[0] * 4)); /* 0x0CA0F8 */
    if ((int32_t)r->d[0] > 0) {                                       /* 0x0CA0FC ble */
        push_word(m, r, 0x025Cu);
        push_word(m, r, 0x0004u);
        push_word(m, r, 0xFFB9u);
        push_long(m, r, 0x00614000u);
        push_long(m, r, r->d[0]);
        push_long(m, r, 0x0CA116u);
        h_C66BC(m, r);
        r->a[7] += 14u;                                               /* 0x0CA116 lea */
    }
    r->a[7] += 4u;                                                    /* 0x0CA11A rts */
}

int Ea_0C9D9A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0];
    uint16_t x;

    r->d[0] = set_word(d0, 0x77FFu);                                  /* 0x0C9D9A */
    push_long(m, r, 0x0C9DA2u);
    h_92A8(m, r);                                                     /* 0x0C9D9E bsr */

    r->d[0] = set_word(r->d[0], 0x7008u);                             /* 0x0C9DA2 */
    r->a[0] = 0x0062B400u;                                            /* 0x0C9DA6 lea */
    push_long(m, r, 0x0C9DB0u);
    h_9302(m, r, r->a[0]);                                            /* 0x0C9DAC bsr */

    r->d[0] = set_word(r->d[0], 0x700Cu);                             /* 0x0C9DB0 */
    r->a[0] = 0x0062B600u;                                            /* 0x0C9DB4 lea */
    push_long(m, r, 0x0C9DBEu);
    h_9302(m, r, r->a[0]);                                            /* 0x0C9DBA bsr */

    wr16(m, a5 + 0x1C60u, (uint16_t)(rd16(m, a5 + 0x1C60u) + 1u));    /* 0x0C9DBE */

    push_long(m, r, 0x0C9DC6u);
    h_A0F0(m, r);                                                     /* 0x0C9DC2 bsr */

    /* 0x0C9DC6 cmpi.w #$600,$1BAC(a5) ; 0x0C9DCC bge $0C9DEE */
    if ((int16_t)rd16(m, a5 + 0x1BACu) < 0x600) {
        x = (uint16_t)(0x0600u - rd16(m, a5 + 0x1BACu));              /* 0x0C9DCE/2 */
        r->d[0] = set_word(r->d[0], x);                              /* move.w #$600,d0; sub.w */
        r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                 /* 0x0C9DD6 swap */
        r->d[0] = set_word(r->d[0], 0u);                             /* 0x0C9DD8 clr.w */
        r->d[0] = (uint32_t)((int32_t)r->d[0] >> 3);                 /* 0x0C9DDA asr.l #3 */
        if ((int32_t)r->d[0] < 0x00010000)                           /* 0x0C9DDC cmpi.l */
            r->d[0] = 0x00010000u;                                   /* 0x0C9DE4 */
        wr32(m, a5 + 0x1BB0u, r->d[0]);                              /* 0x0C9DEA */
    }

    wr16(m, a5 + 0x1C46u, (uint16_t)(rd16(m, a5 + 0x1C46u) + 1u));    /* 0x0C9DEE */
    wr32(m, a5 + 0x1C42u, 0x000C9DFCu);                              /* 0x0C9DF2 */
    r->a[7] += 4u;                                                   /* 0x0C9DFA rts */
    return 0;
}
