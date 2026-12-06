/* ROM 0x0CBFE6: boss wall-crawl phase: step along current edge (+0x62 = 0..3),
 * update facing, spawn trail effect every 3rd tick via 0x042694(0x1A), and
 * ramp +0x10/+0x11 up to 0xF0F0 before advancing +0x67.
 * Stack fix: 0x0CBB64's jsr pushes 0x0CBB70; 0x042694 leaves d3=count-1, d4=0x12+2*count. */
#include "bb_auto.h"

/* ROM 0x0CBA64: edge 0 wall-follow step. */
static void h_0CBA64(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6], d5 = r->d[5];
    uint8_t f1 = rd8(m, a6 + 1u), f2 = rd8(m, a6 + 2u);

    if (f1 & 4u) {
        if (f2 & 1u) {
            wr32(m, a6 + 6u, rd32(m, a6 + 6u) - d5);
            wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) + d5);
            wr8(m, a6 + 0x62u, 2u);
        } else {
            wr32(m, a6 + 6u, rd32(m, a6 + 6u) - d5);
            wr8(m, a6 + 0x62u, 1u);
        }
    } else if (f2 & 1u) {
        wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) + d5);
        wr8(m, a6 + 0x62u, 3u);
    }
    r->a[7] += 4u;
}

static void h_0CBAA4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6], d5 = r->d[5];
    uint8_t f1 = rd8(m, a6 + 1u), f2 = rd8(m, a6 + 2u);

    if (f1 & 8u) {                             /* 0x0CBAA4 */
        if (f2 & 1u) {                         /* 0x0CBAAC */
            wr32(m, a6 + 6u, rd32(m, a6 + 6u) + d5);
            wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) + d5);
            wr8(m, a6 + 0x62u, 3u);
        } else {
            wr32(m, a6 + 6u, rd32(m, a6 + 6u) + d5);
            wr8(m, a6 + 0x62u, 0u);
        }
    } else if (f2 & 1u) {                      /* 0x0CBAC4 */
        wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) + d5);
        wr8(m, a6 + 0x62u, 2u);
    }
    r->a[7] += 4u;                             /* 0x0CBAE2 rts */
}

static void h_0CBAE4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6], d5 = r->d[5];
    uint8_t f1 = rd8(m, a6 + 1u), f2 = rd8(m, a6 + 2u);

    if (f1 & 8u) {                             /* 0x0CBAE4 */
        if (f2 & 2u) {                         /* 0x0CBAEC */
            wr32(m, a6 + 6u, rd32(m, a6 + 6u) + d5);
            wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) - d5);
            wr8(m, a6 + 0x62u, 0u);
        } else {
            wr32(m, a6 + 6u, rd32(m, a6 + 6u) + d5);
            wr8(m, a6 + 0x62u, 3u);
        }
    } else if (f2 & 2u) {                      /* 0x0CBB04 */
        wr32(m, a6 + 6u, rd32(m, a6 + 6u) - d5);
        wr8(m, a6 + 0x62u, 1u);
    }
    r->a[7] += 4u;                             /* 0x0CBB22 rts */
}

static void h_0CBB24(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6], d5 = r->d[5];
    uint8_t f1 = rd8(m, a6 + 1u), f2 = rd8(m, a6 + 2u);

    if (f1 & 4u) {                             /* 0x0CBB24 */
        if (f2 & 2u) {                         /* 0x0CBB2C */
            wr32(m, a6 + 6u, rd32(m, a6 + 6u) - d5);
            wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) - d5);
            wr8(m, a6 + 0x62u, 1u);
        } else {
            wr32(m, a6 + 6u, rd32(m, a6 + 6u) - d5);
            wr8(m, a6 + 0x62u, 2u);
        }
    } else if (f2 & 2u) {                      /* 0x0CBB44 */
        wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) - d5);
        wr8(m, a6 + 0x62u, 0u);
    }
    r->a[7] += 4u;                             /* 0x0CBB62 rts */
}

/* ROM 0x0CBB64: diagonal nudge and facing bit +0x3(bit 0) by edge +0x62. */
static void h_0CBB64(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6], d5 = r->d[5];
    uint8_t edge = rd8(m, a6 + 0x62u);

    r->d[0] = (uint32_t)edge;                  /* 0x0CBB64-0x0CBB66 */
    push_long(m, r, 0x000CBB70u);              /* 0x0CBB6A jsr ([$cbb74,pc,d0.w*4]) */
    switch (edge) {
    case 0:
        wr32(m, a6 + 6u, rd32(m, a6 + 6u) + d5); /* 0x0CBB84 */
        wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) - d5); /* 0x0CBB88 */
        wr8(m, a6 + 3u, (uint8_t)(rd8(m, a6 + 3u) & ~1u)); /* 0x0CBB8C */
        break;
    case 1:
        wr32(m, a6 + 6u, rd32(m, a6 + 6u) - d5); /* 0x0CBB94 */
        wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) - d5); /* 0x0CBB98 */
        wr8(m, a6 + 3u, (uint8_t)(rd8(m, a6 + 3u) | 1u)); /* 0x0CBB9C */
        break;
    case 2:
        wr32(m, a6 + 6u, rd32(m, a6 + 6u) - d5); /* 0x0CBBA4 */
        wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) + d5); /* 0x0CBBA8 */
        wr8(m, a6 + 3u, (uint8_t)(rd8(m, a6 + 3u) | 1u)); /* 0x0CBBAC */
        break;
    case 3:
        wr32(m, a6 + 6u, rd32(m, a6 + 6u) + d5); /* 0x0CBBB4 */
        wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) + d5); /* 0x0CBBB8 */
        wr8(m, a6 + 3u, (uint8_t)(rd8(m, a6 + 3u) & ~1u)); /* 0x0CBBBC */
        break;
    }
    r->a[7] += 4u;                             /* 0x0CBB70 handler rts */
    r->a[7] += 4u;                             /* 0x0CBB72 rts */
}

/* ROM 0x042694: effect spawner trampoline via table 0x0426DE[d0]. */
static int h_042694(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t sv_d[5] = { r->d[0], r->d[1], r->d[2], r->d[3], r->d[4] };
    uint32_t sv_a[4] = { r->a[0], r->a[1], r->a[2], r->a[6] };
    uint16_t d0 = rd16(m, sp + 4u), d3;
    uint32_t a6 = rd32(m, sp + 6u);
    uint32_t d2 = rd32(m, sp + 0x0Au);
    uint32_t d1 = rd32(m, sp + 0x0Eu);
    uint32_t a0 = 0x000426DEu + (uint32_t)d0 * 8u;
    uint32_t a1 = rd32(m, a0);
    uint32_t target = rd32(m, a0 + 4u);
    uint32_t extra_a2 = sp + 0x12u;
    uint16_t d4 = 0x0012u;
    int i;

    r->a[7] -= 36u;                            /* 0x042694 movem.l d0-d4/a0-a2/a6,-(a7) */
    for (i = 0; i < 5; i++)
        wr32(m, r->a[7] + (uint32_t)i * 4u, sv_d[i]);
    for (i = 0; i < 4; i++)
        wr32(m, r->a[7] + 20u + (uint32_t)i * 4u, sv_a[i]);

    d3 = rd16(m, extra_a2);                    /* 0x0426B6 move.w (a2)+,d3 */
    extra_a2 += 2u;
    if (d3 > 0u) {                             /* 0x0426B8-0x0426BA subq #1,d3 ; bcs */
        uint16_t cnt = (uint16_t)(d3 - 1u);
        uint32_t src = extra_a2 + (uint32_t)cnt * 2u + 2u;
        for (;;) {
            src -= 2u;
            r->a[7] -= 2u; wr16(m, r->a[7], rd16(m, src)); /* 0x0426C0 */
            d4 = (uint16_t)(d4 + 2u);          /* 0x0426C2 */
            if (cnt-- == 0u)
                break;
        }
    }
    r->a[6] = a6;
    r->a[0] = a0 + 4u;
    r->a[1] = a1;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)(d3 - 1u); /* 0x0426B6-0x0426BA */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | d4;    /* 0x0426B2-0x0426C2 */
    r->a[7] -= 4u; wr32(m, r->a[7], a6);       /* 0x0426C8 pea (a6) */
    r->a[7] -= 4u; wr32(m, r->a[7], a1);       /* 0x0426CA pea (a1) */
    r->a[7] -= 4u; wr32(m, r->a[7], d1);       /* 0x0426CC move.l d1,-(a7) */
    r->a[7] -= 4u; wr32(m, r->a[7], d2);       /* 0x0426CE move.l d2,-(a7) */
    r->a[7] -= 2u; wr16(m, r->a[7], d0);       /* 0x0426D0 move.w d0,-(a7) */
    push_long(m, r, 0x000426D6u);              /* 0x0426D2 jsr ([a0]) */
    if (target == 0x000C43E6u) {
        if (Bb_0C43E6(m, r) < 0)
            return -1;
    } else {
        return -1;
    }
    r->a[7] += (uint32_t)d4;                   /* 0x0426D6 adda.w d4,a7 */
    for (i = 0; i < 5; i++)                    /* 0x0426D8 movem.l (a7)+ */
        r->d[i] = sv_d[i];
    r->a[0] = sv_a[0];
    r->a[1] = sv_a[1];
    r->a[2] = sv_a[2];
    r->a[6] = sv_a[3];
    r->a[7] += 36u;
    r->a[7] += 4u;                             /* 0x0426DC rts */
    return 0;
}

int Bb_0CBFE6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint8_t edge = rd8(m, a6 + 0x62u);

    r->d[0] = (uint32_t)edge;                  /* 0x0CBFE6-0x0CBFE8 */
    push_long(m, r, 0x000CBFF2u);              /* 0x0CBFEC jsr ([$cb9a2,pc,d0.w*4]) */
    switch (edge) {
    case 0: h_0CBA64(m, r); break;
    case 1: h_0CBAA4(m, r); break;
    case 2: h_0CBAE4(m, r); break;
    case 3: h_0CBB24(m, r); break;
    default: return -1;
    }
    push_long(m, r, 0x000CBFF6u);              /* 0x0CBFF2 bsr.w 0x0CBB64 */
    h_0CBB64(m, r);

    wr8(m, a6 + 0x66u, (uint8_t)(rd8(m, a6 + 0x66u) + 1u)); /* 0x0CBFF6 */
    if (rd8(m, a6 + 0x66u) == 3u) {            /* 0x0CBFFA-0x0CC000 */
        wr8(m, a6 + 0x66u, 0u);                /* 0x0CC002 */
        r->a[7] -= 2u; wr16(m, r->a[7], 0u);   /* 0x0CC006 */
        r->a[7] -= 4u; wr32(m, r->a[7], rd32(m, a6 + 6u)); /* 0x0CC00A */
        r->a[7] -= 4u; wr32(m, r->a[7], rd32(m, a6 + 0x0Au)); /* 0x0CC00E */
        r->a[7] -= 4u; wr32(m, r->a[7], a6);   /* 0x0CC012 */
        r->a[7] -= 2u; wr16(m, r->a[7], 0x001Au); /* 0x0CC014 */
        push_long(m, r, 0x000CC01Eu);          /* 0x0CC018 jsr 0x042694 */
        if (h_042694(m, r) < 0)
            return -1;
        r->a[7] += 0x10u;                      /* 0x0CC01E lea $10(a7),a7 */

        if (rd8(m, a6 + 0x11u) != 0xF0u)       /* 0x0CC022-0x0CC028 */
            wr8(m, a6 + 0x11u, (uint8_t)(rd8(m, a6 + 0x11u) + 2u)); /* 0x0CC02A */
        if (rd8(m, a6 + 0x10u) != 0xF0u)       /* 0x0CC02E-0x0CC034 */
            wr8(m, a6 + 0x10u, (uint8_t)(rd8(m, a6 + 0x10u) + 2u)); /* 0x0CC036 */
        if (rd16(m, a6 + 0x10u) == 0xF0F0u) {  /* 0x0CC03A-0x0CC040 */
            wr8(m, a6 + 0x67u, (uint8_t)(rd8(m, a6 + 0x67u) + 1u)); /* 0x0CC042 */
            wr16(m, a6 + 0x10u, 0u);           /* 0x0CC046 */
            wr32(m, a6 + 0x26u, 0x000CB238u);  /* 0x0CC04A */
            wr32(m, a6 + 0x2Au, 0x000CB238u);  /* 0x0CC052 */
            wr16(m, a6 + 0x2Eu, 0u);           /* 0x0CC05A */
            wr8(m, a6 + 0x0Eu, 0xAAu);         /* 0x0CC05E */
        }
    }
    r->a[7] += 4u;                             /* 0x0CC064 rts */
    return 0;
}
