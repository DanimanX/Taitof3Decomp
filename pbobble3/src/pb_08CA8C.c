/* ROM 0x08CA8C: render wave distortion to tilemap line scroll via $8C0A6, advance phase A4+0x18 by A4+0x1C, and transition callback (A4) to $8CAC6 when zero. */
#include "pb_auto.h"

/* Local helper for $08BA14 (already validated in pb_08C9F6.c). */
static int helper_08BA14(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w = (uint16_t)(r->d[0] & 3u);

    r->d[0] = rd32(m, 0x0008BA22u + (uint32_t)d0w * 4u);
    r->a[7] += 4u;
    return 0;
}

/* Local helper for $08BAEA (already validated in pb_08C9F6.c). */
static int helper_08BAEA(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w = (uint16_t)(r->d[0] & 3u);
    uint32_t a0 = rd32(m, 0x0008BB00u + (uint32_t)d0w * 4u);
    int16_t d1s = (int16_t)(uint16_t)r->d[1];

    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, r->a[5] - 0x0626u);
    a0 += (uint32_t)(int32_t)d1s;
    a0 += (uint32_t)(int32_t)d1s;

    r->d[0] = set_word(r->d[0], d0w);
    r->a[0] = a0;
    r->a[7] += 4u;
    return 0;
}

/* Local helper for $08C0A6 (already validated in pb_08C9F6.c). */
static int helper_08C0A6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a6;
    uint32_t save_sp;
    uint32_t inner_sp;
    uint16_t d0w, d1w, d3w, d4w, d6w, d7w;
    uint32_t d0, d1, d2, a0, a1;
    uint32_t bit_off;

    push_long(m, r, r->a[6]);
    a6 = r->a[7];
    r->a[6] = a6;

    save_sp = a6 - 40u;
    r->a[7] = save_sp;
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);
    wr32(m, save_sp + 16u, r->d[4]);
    wr32(m, save_sp + 20u, r->d[5]);
    wr32(m, save_sp + 24u, r->d[6]);
    wr32(m, save_sp + 28u, r->d[7]);
    wr32(m, save_sp + 32u, r->a[0]);
    wr32(m, save_sp + 36u, r->a[1]);

    r->d[0] = set_word(r->d[0], rd16(m, a6 + 8u));
    push_long(m, r, 0x0008C0B6u);
    helper_08BA14(m, r);

    inner_sp = r->a[7] - 12u;
    r->a[7] = inner_sp;
    wr32(m, inner_sp + 0u, r->d[0]);
    wr32(m, inner_sp + 4u, r->d[1]);
    wr32(m, inner_sp + 8u, r->a[0]);

    a0 = a5 + 0x2E18u;
    d0w = (uint16_t)r->d[0];
    push_word(m, r, d0w);
    d0w = rd16(m, r->a[7]);
    r->a[7] += 2u;
    d1w = (uint16_t)(d0w >> 3);
    a0 += (uint32_t)(int32_t)(int16_t)d1w;
    bit_off = (uint32_t)(d0w & 7u);
    wr8(m, a0, rd8(m, a0) | (uint8_t)(1u << bit_off));

    r->d[0] = rd32(m, inner_sp + 0u);
    r->d[1] = rd32(m, inner_sp + 4u);
    r->a[0] = rd32(m, inner_sp + 8u);
    r->a[7] = inner_sp + 12u;

    r->d[0] = set_word(r->d[0], rd16(m, a6 + 8u));
    r->d[1] = set_word(r->d[1], rd16(m, a6 + 10u));
    push_long(m, r, 0x0008C0DEu);
    helper_08BAEA(m, r);

    a0 = r->a[0];
    d7w = rd16(m, a6 + 12u);
    d6w = 2u;
    d7w = (uint16_t)(d7w - (uint16_t)r->d[1]);
    if ((int16_t)d7w < 0) {
        d7w = (uint16_t)(-(int16_t)d7w);
        d6w = (uint16_t)(-(int16_t)d6w);
    }

    d0 = rd32(m, a6 + 16u);
    d1 = rd32(m, a6 + 20u);
    d2 = rd32(m, a6 + 24u);
    d3w = rd16(m, a6 + 14u);
    a1 = 0x0000C9F6u;

    for (;;) {
        uint32_t d4;
        uint32_t sh;

        d4w = (uint16_t)((d0 >> 16) & 0x00FFu);
        d4 = (uint32_t)(int32_t)(int16_t)rd16(m, a1 + (uint32_t)d4w * 2u);
        sh = (uint32_t)(d3w & 63u);
        d4 = (sh >= 32u) ? 0u : (d4 << sh);
        d4 = ((d4 & 0x80000000u) != 0u) ? ~((~d4) >> 8) : (d4 >> 8);
        d4w = (uint16_t)((uint16_t)d4 ^ 0x003Fu);
        wr16(m, a0, d4w);
        d0 += d1;
        d1 += d2;
        a0 += (uint32_t)(int32_t)(int16_t)d6w;
        d7w--;
        if (d7w == 0xFFFFu) {
            break;
        }
    }

    r->d[0] = rd32(m, save_sp + 0u);
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->d[4] = rd32(m, save_sp + 16u);
    r->d[5] = rd32(m, save_sp + 20u);
    r->d[6] = rd32(m, save_sp + 24u);
    r->d[7] = rd32(m, save_sp + 28u);
    r->a[0] = rd32(m, save_sp + 32u);
    r->a[1] = rd32(m, save_sp + 36u);
    r->a[7] = a6;
    r->a[6] = rd32(m, a6);
    r->a[7] += 4u;
    r->a[7] += 4u;
    return 0;
}

int Pb_08CA8C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0, v;

    push_long(m, r, 0u);                            /* 0x08CA8C move.l #$0, -(a7) */
    push_long(m, r, rd32(m, a4 + 0x18u));           /* 0x08CA92 move.l $18(a4), -(a7) */
    push_long(m, r, rd32(m, a4 + 0x14u));           /* 0x08CA96 move.l $14(a4), -(a7) */
    push_word(m, r, rd16(m, a4 + 0x24u));           /* 0x08CA9A move.w $24(a4), -(a7) */
    push_word(m, r, rd16(m, a4 + 0x08u));           /* 0x08CA9E move.w $8(a4), -(a7) */
    push_word(m, r, rd16(m, a4 + 0x04u));           /* 0x08CAA2 move.w $4(a4), -(a7) */
    push_word(m, r, rd16(m, a4 + 0x2Cu));           /* 0x08CAA6 move.w $2c(a4), -(a7) */
    push_long(m, r, 0x0008CAB0u);                   /* 0x08CAAA jsr $8c0a6.l */
    helper_08C0A6(m, r);
    r->a[7] += 20u;                                 /* 0x08CAB0 lea.l $14(a7), a7 */

    d0 = rd32(m, a4 + 0x1Cu);                       /* 0x08CAB4 move.l $1c(a4), d0 */
    r->d[0] = d0;
    v = rd32(m, a4 + 0x18u) + d0;                   /* 0x08CAB8 add.l d0, $18(a4) */
    wr32(m, a4 + 0x18u, v);

    if (v != 0u) {                                  /* 0x08CABC bne.b $8ca84 */
        /* Tail at $8ca84: set callback (A4) to $8ca8c and return. */
        wr32(m, a4, 0x0008CA8Cu);
        r->a[7] += 4u;
        return 0;
    }

    wr32(m, a4, 0x0008CAC6u);                       /* 0x08CABE move.l #$8cac6, (a4) */
    r->a[7] += 4u;                                  /* 0x08CAC4 rts */
    return 0;
}
