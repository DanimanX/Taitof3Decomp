/* ROM 0x08D01A: per-frame background scroll/raster tick; when frame counter
 * A5-0x622 changes, run 0x08D05E if A5+0x2F99 is set and 0x08D198 if
 * A5+0x2F9A is set. */
#include "pb_auto.h"

/* ROM 0x08D05E: advance scrolling tilemap phase and draw next column strip. */
static int sub_08D05E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 16u;
    uint32_t step, accum;

    r->a[7] = save_sp;                              /* 0x08D05E movem.l d0-d2/a0,-(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->a[0]);

    step = rd32(m, a5 + 0x2F72u);                   /* 0x08D062 */
    wr32(m, a5 + 0x2F76u, rd32(m, a5 + 0x2F76u) + step); /* 0x08D066 */
    accum = rd32(m, a5 + 0x2F7Au) - step;           /* 0x08D06A */
    wr32(m, a5 + 0x2F7Au, accum);

    if ((int32_t)accum < 0) {                       /* 0x08D06E */
        uint16_t col, idx;
        uint32_t a0, dst;

        wr32(m, a5 + 0x2F7Au, accum + 0x00100000u); /* 0x08D072 */
        wr16(m, a5 + 0x2F84u, (uint16_t)(rd16(m, a5 + 0x2F84u) + 1u)); /* 0x08D07A */
        col = (uint16_t)(rd16(m, a5 + 0x2F84u) & 0x1Fu); /* 0x08D07E..0x08D082 */
        idx = rd16(m, a5 + 0x2F82u);                /* 0x08D088 */
        a0 = rd32(m, a5 + 0x2F7Eu);                 /* 0x08D08C */

        r->d[0] = set_word(step, col);
        r->d[1] = 0u;
        r->d[2] = set_word(r->d[2], idx);
        r->a[0] = a0;

        r->a[7] -= 8u;                              /* 0x08D090 */
        wr32(m, r->a[7] + 0u, r->d[0]);
        wr32(m, r->a[7] + 4u, r->d[1]);

        push_word(m, r, 0u);                        /* 0x08D094 */
        push_word(m, r, 0u);                        /* 0x08D096 */
        push_word(m, r, 0u);                        /* 0x08D098 */
        push_word(m, r, rd16(m, a5 + 0x2F86u));     /* 0x08D09A */

        dst = 0x00613000u + (uint32_t)(int32_t)(int16_t)((int16_t)col << 2);
        push_long(m, r, dst);                       /* 0x08D0AC */
        push_long(m, r, rd32(m, a0 + (uint32_t)((int32_t)(int16_t)idx * 4))); /* 0x08D0AE */

        r->d[0] = dst;
        push_long(m, r, 0x08D0B8u);                 /* 0x08D0B2 */
        if (Pb_0053A0(m, r) < 0) {
            return -1;
        }
        r->a[7] += 16u;                             /* 0x08D0B8 */

        r->d[0] = rd32(m, r->a[7] + 0u);            /* 0x08D0BC */
        r->d[1] = rd32(m, r->a[7] + 4u);
        r->a[7] += 8u;

        idx = (uint16_t)(idx + 1u);                 /* 0x08D0C0 */
        if ((int16_t)idx >= 0x15) {                 /* 0x08D0C2..0x08D0C6 */
            idx = 0u;                               /* 0x08D0C8 */
        }
        wr16(m, a5 + 0x2F82u, idx);                 /* 0x08D0CA */
    }

    wr32(m, a5 - 0x0640u, rd32(m, a5 + 0x2F76u));   /* 0x08D0CE */

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x08D0D4 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->a[0] = rd32(m, save_sp + 12u);
    r->a[7] = sp + 4u;                              /* 0x08D0D8 rts */
    return 0;
}

/* 0x08C0A6 (no capture reaches it yet, not counted) */
static int sub_08C0A6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a6_frame = sp - 4u;
    uint32_t save_sp = a6_frame - 40u;
    uint16_t arg0, d1_w, d7_w, d3_w, bit_idx;
    int16_t step;
    uint32_t a0, d0, d1, d2;

    wr32(m, a6_frame, r->a[6]);                     /* 0x08C0A6 link.w a6,#$0 */
    r->a[7] = save_sp;                              /* 0x08C0AA movem.l d0-d7/a0-a1,-(a7) */
    for (int i = 0; i < 8; i++) {
        wr32(m, save_sp + (uint32_t)(i * 4), r->d[i]);
    }
    wr32(m, save_sp + 32u, r->a[0]);
    wr32(m, save_sp + 36u, r->a[1]);

    arg0 = rd16(m, a6_frame + 8u);                  /* 0x08C0AE */
    push_long(m, r, 0x08C0B6u);                     /* 0x08C0B2 bsr.w $8ba14 */
    bit_idx = (uint16_t)rd32(m, 0x08BA22u + (uint32_t)(arg0 & 3u) * 4u);
    r->a[7] += 4u;

    r->a[7] -= 12u;                                 /* 0x08C0B6 movem.l d0-d1/a0,-(a7) */
    wr32(m, r->a[7] + 0u, bit_idx);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->a[0]);

    push_word(m, r, bit_idx);                       /* 0x08C0BE..0x08C0C0 */
    r->a[7] += 2u;
    {
        uint32_t dirty_p = (a5 + 0x2E18u) + (uint32_t)(int32_t)(int16_t)(bit_idx >> 3);
        uint8_t b = rd8(m, dirty_p);
        wr8(m, dirty_p, (uint8_t)(b | (uint8_t)(1u << (bit_idx & 7u)))); /* 0x08C0CC bset.b */
    }
    r->a[7] += 12u;                                 /* 0x08C0CE */

    d1_w = rd16(m, a6_frame + 10u);                 /* 0x08C0D6 */
    push_long(m, r, 0x08C0DEu);                     /* 0x08C0DA bsr.w $8baea */
    a0 = rd32(m, 0x08BB00u + (uint32_t)(arg0 & 3u) * 4u);
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x0626u);
    a0 += (uint32_t)(int32_t)(int16_t)d1_w * 2u;
    r->a[7] += 4u;

    d7_w = (uint16_t)(rd16(m, a6_frame + 12u) - d1_w); /* 0x08C0DE..0x08C0E4 */
    step = 2;                                       /* 0x08C0E2 moveq #$2,d6 */
    if ((int16_t)d7_w < 0) {                        /* 0x08C0E6 bpl.b $8c0ec */
        d7_w = (uint16_t)-(int16_t)d7_w;            /* 0x08C0E8 neg.w d7 */
        step = -2;                                  /* 0x08C0EA neg.w d6 */
    }

    d0 = rd32(m, a6_frame + 16u);                   /* 0x08C0EC */
    d1 = rd32(m, a6_frame + 20u);                   /* 0x08C0F0 */
    d2 = rd32(m, a6_frame + 24u);                   /* 0x08C0F4 */
    d3_w = rd16(m, a6_frame + 14u);                 /* 0x08C0F8 */

    for (;;) {
        uint8_t idx = (uint8_t)((d0 >> 16) & 0xFFu);
        int32_t val = (int16_t)rd16(m, 0x0000C9F6u + (uint32_t)idx * 2u); /* 0x08C10A..0x08C10E */
        val = (val << (d3_w & 63u)) >> 8;           /* 0x08C110..0x08C112 */
        wr16(m, a0, (uint16_t)((uint16_t)val ^ 0x003Fu)); /* 0x08C114..0x08C118 */
        d0 += d1;                                   /* 0x08C11A */
        d1 += d2;                                   /* 0x08C11C */
        a0 += (uint32_t)(int32_t)step;              /* 0x08C11E */
        if (d7_w == 0u) {                           /* 0x08C120 dbra d7 */
            break;
        }
        d7_w--;
    }

    for (int i = 0; i < 8; i++) {                   /* 0x08C124 */
        r->d[i] = rd32(m, save_sp + (uint32_t)(i * 4));
    }
    r->a[0] = rd32(m, save_sp + 32u);
    r->a[1] = rd32(m, save_sp + 36u);
    r->a[6] = rd32(m, a6_frame);                    /* 0x08C128 unlk a6 */
    r->a[7] = sp + 4u;                              /* 0x08C12A rts */
    return 0;
}

/* 0x08D198 (no capture reaches it yet, not counted) */
static int sub_08D198(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d0 = rd32(m, a5 + 0x2F92u);

    push_long(m, r, r->d[0]);                       /* 0x08D198 movem.l d0,-(a7) */
    wr32(m, a5 + 0x2F8Eu, rd32(m, a5 + 0x2F8Eu) + d0); /* 0x08D1A0 add.l d0,$2f8e(a5) */

    push_long(m, r, 0u);                            /* 0x08D1A4 */
    push_long(m, r, rd32(m, a5 + 0x2F92u));         /* 0x08D1AA */
    push_long(m, r, rd32(m, a5 + 0x2F8Eu));         /* 0x08D1AE */
    push_word(m, r, rd16(m, a5 + 0x2F88u));         /* 0x08D1B2 */
    push_word(m, r, 0x00E7u);                       /* 0x08D1B6 */
    push_word(m, r, 0u);                            /* 0x08D1BA */
    push_word(m, r, rd16(m, a5 + 0x2F96u));         /* 0x08D1BE */

    r->d[0] = d0;
    push_long(m, r, 0x08D1C8u);                     /* 0x08D1C2 jsr $8c0a6.l */
    sub_08C0A6(m, r);
    r->a[7] += 20u;                                 /* 0x08D1C8 lea.l $14(a7),a7 */

    r->d[0] = rd32(m, sp - 4u);                     /* 0x08D1CC movem.l (a7)+,d0 */
    r->a[7] = sp + 4u;                              /* 0x08D1D0 rts */
    return 0;
}

int Pb_08D01A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0 = rd16(m, a5 - 0x0622u);            /* 0x08D01A move.w -$622(a5),d0 */

    r->d[0] = set_word(r->d[0], d0);
    if (d0 != rd16(m, a5 + 0x2F70u)) {              /* 0x08D01E..0x08D022 */
        wr16(m, a5 + 0x2F70u, d0);                  /* 0x08D024 move.w d0,$2f70(a5) */
        if (rd8(m, a5 + 0x2F99u) != 0u) {           /* 0x08D028..0x08D02C */
            push_long(m, r, 0x08D032u);             /* 0x08D02E bsr.w $8d05e */
            if (sub_08D05E(m, r) < 0) {
                return -1;
            }
        }
        if (rd8(m, a5 + 0x2F9Au) != 0u) {           /* 0x08D032..0x08D036 */
            push_long(m, r, 0x08D03Cu);             /* 0x08D038 bsr.w $8d198 */
            sub_08D198(m, r);
        }
    }

    r->a[7] += 4u;                                  /* 0x08D03C rts */
    return 0;
}
