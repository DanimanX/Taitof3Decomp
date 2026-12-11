/* ROM 0x04D330: initialize randomized angle +0x38 and radial distance +0x74, step velocity/position, and draw via 0x04D54C. */
#include "gl_auto.h"

/* ROM 0x009E5E: D0.l = (int16)0x9F76[(uint8)D0] (cosine table), A0 = 0x9F76. */
static void sub_9E5E(const f3mem_t *m, f3regs_t *r)
{
    uint16_t idx = (uint16_t)(r->d[0] & 0xFFu);                        /* 0x009E62 andi.w #$ff, d0 */

    r->a[0] = 0x00009F76u;                                             /* 0x009E5E lea.l $9f76(pc), a0 */
    r->d[0] = set_word(r->d[0], rd16(m, 0x00009F76u + (uint32_t)idx * 2u)); /* 0x009E66 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)r->d[0];                     /* 0x009E6A ext.l d0 */
    r->a[7] += 4u;                                                     /* 0x009E6C rts */
}

/* ROM 0x009E4E: D0.l = (int16)0x9EF6[(uint8)D0] (sine table), A0 = 0x9EF6. */
static void sub_9E4E(const f3mem_t *m, f3regs_t *r)
{
    uint16_t idx = (uint16_t)(r->d[0] & 0xFFu);                        /* 0x009E52 andi.w #$ff, d0 */

    r->a[0] = 0x00009EF6u;                                             /* 0x009E4E lea.l $9ef6(pc), a0 */
    r->d[0] = set_word(r->d[0], rd16(m, 0x00009EF6u + (uint32_t)idx * 2u)); /* 0x009E56 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)r->d[0];                     /* 0x009E5A ext.l d0 */
    r->a[7] += 4u;                                                     /* 0x009E5C rts */
}

/* ROM 0x04D54C: draw and bounds-check the 0x4D330..0x4D428 sprite. */
static int tail_4D54C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w;

    r->a[0] = 0x000C2364u;                                             /* 0x04D54C */
    r->d[0] = rd32(m, a4 + 0x08u);                                     /* 0x04D552 movem.l $8(a4), d0-d2 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);
    r->d[3] = set_word(r->d[3], 2u);                                   /* 0x04D558 */
    r->d[4] = set_word(r->d[4], rd16(m, a4 + 0x78u));                  /* 0x04D55C */
    push_long(m, r, r->d[4]);                                          /* 0x04D560 movem.l d0-d4, -(a7) */
    push_long(m, r, r->d[3]);
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);
    if (rd16(m, a4 + 0x62u) == 0u)                                     /* 0x04D564..0x04D568 */
        r->d[1] -= 0x00000400u;                                        /* 0x04D56A */
    push_long(m, r, 0x0004D576u);                                      /* 0x04D570 jsr $2da44.l */
    if (Gl_02DA44(m, r) < 0)
        return -1;
    r->a[0] = 0x000C2358u;                                             /* 0x04D576 */
    r->d[0] = rd32(m, r->a[7] + 0u);                                   /* 0x04D57C movem.l (a7)+, d0-d4 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->d[4] = rd32(m, r->a[7] + 16u);
    r->a[7] += 20u;
    push_long(m, r, 0x0004D586u);                                      /* 0x04D580 jsr $2d984.l */
    if (Gl_02D984(m, r) < 0)
        return -1;
    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);                            /* 0x04D586 */
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);                            /* 0x04D58A */

    w = (uint16_t)((uint16_t)r->d[0] + 0x00D8u);                       /* 0x04D58E */
    r->d[0] = set_word(r->d[0], w);
    if (w > 0x01B0u) {                                                 /* 0x04D592..0x04D596 */
        wr16(m, a4, 0u);                                               /* 0x04D548 clr.w (a4) */
        r->a[7] += 4u;                                                 /* 0x04D54A rts */
        return 0;
    }
    w = (uint16_t)((uint16_t)r->d[1] + 0x0120u);                       /* 0x04D598 */
    r->d[1] = set_word(r->d[1], w);
    if (w > 0x0240u) {                                                 /* 0x04D59C..0x04D5A0 */
        wr16(m, a4, 0u);                                               /* 0x04D548 clr.w (a4) */
        r->a[7] += 4u;                                                 /* 0x04D54A rts */
        return 0;
    }
    r->a[7] += 4u;                                                     /* 0x04D5A2 rts */
    return 0;
}

static uint32_t ror32(uint32_t v, uint32_t cnt)
{
    cnt &= 31u;
    return (cnt == 0u) ? v : ((v >> cnt) | (v << (32u - cnt)));
}

int Gl_04D330(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t cnt;

    wr32(m, a4 + 0x18u, 0u);                                           /* 0x04D330 */
    wr32(m, a4 + 0x1Cu, 0u);                                           /* 0x04D334 */
    wr32(m, a4 + 0x20u, 0u);                                           /* 0x04D338 */
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x02u));                  /* 0x04D33C move.w $2(a4), d0 */
    r->d[1] = rd32(m, r->a[5] - 0x7F0Au);                              /* 0x04D340 move.l -$7f0a(a5), d1 */
    cnt = r->d[0] & 63u;
    r->d[1] = ror32(r->d[1], cnt);                                     /* 0x04D344 ror.l d0, d1 */
    r->d[2] = r->d[1];                                                 /* 0x04D346 move.l d1, d2 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)(((uint8_t)r->d[1] & 0x3Fu) + 0x20u); /* 0x04D348..0x04D34C */
    wr8(m, a4 + 0x38u, (uint8_t)r->d[1]);                              /* 0x04D350 */
    r->d[2] = ror32(r->d[2], cnt) & 0x000003FFu;                       /* 0x04D354..0x04D356 */
    wr32(m, a4 + 0x74u, r->d[2]);                                      /* 0x04D35C */
    wr16(m, a4 + 0x78u, 0xE000u);                                      /* 0x04D360 */
    wr32(m, a4 + 0x04u, 0x0004D36Eu);                                  /* 0x04D366 */

    /* 0x04D36E */
    r->d[0] = 0x00000400u - rd32(m, a4 + 0x74u);                       /* 0x04D36E..0x04D372 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 1);                       /* 0x04D376 asr.l #$1, d0 */
    if (r->d[0] != 0u) {                                               /* 0x04D378 beq.b $4d3be */
        wr32(m, a4 + 0x74u, rd32(m, a4 + 0x74u) + r->d[0]);            /* 0x04D37A */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, a4 + 0x38u);        /* 0x04D37E */
        r->d[2] = rd32(m, a4 + 0x74u);                                 /* 0x04D382 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)r->d[1];          /* 0x04D386 */
        push_long(m, r, 0x0004D38Eu);                                  /* 0x04D388 jsr $9e5e.l */
        sub_9E5E(m, r);
        r->d[0] = (uint32_t)(((int32_t)(int16_t)r->d[0] * (int32_t)(int16_t)r->d[2]) >> 14); /* 0x04D38E..0x04D392 */
        wr32(m, a4 + 0x18u, r->d[0]);                                  /* 0x04D394 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)r->d[1];          /* 0x04D398 */
        push_long(m, r, 0x0004D3A0u);                                  /* 0x04D39A jsr $9e4e.l */
        sub_9E4E(m, r);
        r->d[0] = (uint32_t)(((int32_t)(int16_t)r->d[0] * (int32_t)(int16_t)r->d[2]) >> 14); /* 0x04D3A0..0x04D3A4 */
        wr32(m, a4 + 0x1Cu, r->d[0]);                                  /* 0x04D3A6 */
        r->d[0] = rd32(m, a4 + 0x18u);                                 /* 0x04D3AA */
        wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + r->d[0]);            /* 0x04D3AE */
        r->d[0] = rd32(m, a4 + 0x1Cu);                                 /* 0x04D3B2 */
        wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + r->d[0]);            /* 0x04D3B6 */
        return tail_4D54C(m, r);                                       /* 0x04D3BA */
    }

    /* 0x04D3BE (no capture reaches it yet, not counted) */
    return -1;
}
