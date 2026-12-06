/* ROM 0x0ACE70: item state 0x0C: apply gravity and X clamping to item A4,
 * animate via 0x0431AE when bit 3 of +0x25 is set, switch to state 5 or 7 when
 * bit 1 of +2 is set (checking 0x0AAA60[+0x22].w+6 == 0x22), and collect via
 * 0x0AC830 when bit 0 of +0x25 is set and +0x28 > 1.
 * Fixed round 2: 0x0AC830's jsr ([$ac892,pc,d3.w*4]) dispatch and its
 * handlers' jsr 0x0B05E2 return addresses are now pushed (the table picks the
 * per-category counter offset and the handler's return PC). */
#include "bb_auto.h"

/* ROM 0x005FE6: add score SP+4 to player SP+8 when in game mode (A5-0x326B == 2). */
static void h_005FE6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp = r->a[7];
    uint32_t sv0 = r->d[0], sv1 = r->d[1];

    wr32(m, sp - 8u, sv0); wr32(m, sp - 4u, sv1);       /* 0x005FE6 movem.l d0-d1,-(a7) */
    r->a[7] = sp - 8u;
    if (rd8(m, a5 - 0x326Bu) == 2u) {                    /* 0x005FEA */
        uint16_t p = rd16(m, r->a[7] + 0x10u);           /* 0x005FF2 */
        int32_t d1 = (int32_t)rd32(m, a5 + 0x0230u + (uint32_t)(int16_t)p * 4u); /* 0x005FF6 */

        d1 += (int32_t)rd32(m, r->a[7] + 0x0Cu);         /* 0x005FFC */
        if (d1 >= 0x05F5E0FF)                            /* 0x006000 bmi */
            d1 = 0x05F5E0FF;                             /* 0x006008 */
        wr32(m, a5 + 0x0230u + (uint32_t)(int16_t)p * 4u, (uint32_t)d1); /* 0x00600E */
        if (d1 >= (int32_t)rd32(m, a5 + 0x0220u)) {      /* 0x006014 bmi */
            int take = (d1 != (int32_t)rd32(m, a5 + 0x0220u)); /* 0x00601A bne */

            if (!take) {
                uint16_t w2 = rd16(m, a5 + 0x0242u + (uint32_t)(int16_t)p * 2u); /* 0x00601C */
                uint16_t w0 = rd16(m, a5 + 0x0240u);     /* 0x006022 */
                r->d[2] = set_word(r->d[2], w2);
                take = ((int16_t)(w2 - w0) >= 0);        /* 0x006026 bmi */
            }
            if (take) {
                wr32(m, a5 + 0x0220u, (uint32_t)d1);     /* 0x006028 */
                wr16(m, a5 + 0x0240u, rd16(m, a5 + 0x0242u + (uint32_t)(int16_t)p * 2u)); /* 0x00602C */
            }
        }
    }
    r->d[0] = sv0; r->d[1] = sv1;                        /* 0x006034 movem.l (a7)+ */
    r->a[7] = sp + 4u;                                   /* 0x006038 rts */
}

/* ROM 0x0A9E44: spawn score popup sparkle via 0x0AFC24. */
static int h_0A9E44(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint16_t d3 = (uint16_t)r->d[3], d2 = (uint16_t)r->d[2], d1 = (uint16_t)r->d[1];
    uint16_t d5 = rd16(m, 0x000A9EB4u + (uint32_t)(int16_t)d3 * 2u); /* 0x0A9E44 */

    r->d[5] = set_word(r->d[5], d5);
    push_word(m, r, d5);                                 /* 0x0A9E4A */
    push_word(m, r, rd16(m, a4 + 6u));                   /* 0x0A9E4C */
    push_word(m, r, rd16(m, a4 + 0x0Au));                /* 0x0A9E50 */
    push_long(m, r, 0x000A9E5Au);                        /* 0x0A9E54 jsr 0x0AFC24 */
    if (Bb_0AFC24(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                       /* 0x0A9E5A */
    if ((r->sr & 1u) == 0u) {                            /* 0x0A9E5E bcs */
        uint32_t a3 = r->a[3], a1;
        uint32_t idx;

        wr16(m, a3 + 4u, rd16(m, r->a[2] + (uint32_t)(int16_t)d2 * 4u)); /* 0x0A9E60 */
        a1 = a5 - 0x36B8u + ((uint32_t)d1 << 7);         /* 0x0A9E66..0x0A9E70 */
        r->a[1] = a1;
        idx = (uint16_t)(rd16(m, a1 + 0x6Eu) + rd16(m, a1 + 0x66u)); /* 0x0A9E72..0x0A9E76 */
        r->d[5] = (uint32_t)idx;
        wr8(m, a3 + 0x0Eu, rd8(m, 0x000A9EA4u + (uint32_t)(int16_t)idx)); /* 0x0A9E7A */
    }
    r->a[7] += 4u;                                       /* 0x0A9E80 rts */
    return 0;
}

/* ROM 0x0A9E82: award score (table 0x0AA348[d2*4+2]) and spawn popup when d3 != 4. */
static int h_0A9E82(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = 0x000AA348u;
    uint16_t d3 = (uint16_t)r->d[3], d2 = (uint16_t)r->d[2], d1 = (uint16_t)r->d[1];
    uint32_t d5;

    r->a[2] = a2;                                        /* 0x0A9E82 */
    if (d3 != 4u) {                                      /* 0x0A9E86 */
        push_long(m, r, 0x000A9E8Eu);                    /* 0x0A9E8C bsr 0x0A9E44 */
        if (h_0A9E44(m, r) < 0)
            return -1;
    }
    d5 = rd16(m, a2 + (uint32_t)(int16_t)d2 * 4u + 2u);  /* 0x0A9E8E..0x0A9E90 */
    r->d[5] = d5;
    push_word(m, r, d1);                                 /* 0x0A9E94 */
    push_long(m, r, d5);                                 /* 0x0A9E96 */
    push_long(m, r, 0x000A9E9Eu);                        /* 0x0A9E98 jsr 0x005FE6 */
    h_005FE6(m, r);
    r->a[7] += 6u;                                       /* 0x0A9E9E */
    r->a[7] += 4u;                                       /* 0x0A9EA2 rts */
    return 0;
}

/* ROM 0x0AE492: item pickup scoring, sound and cleanup dispatch. */
static int h_0AE492(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5], a3 = 0x000AAA60u;
    uint32_t d1, d0, d2, d3, d5;

    wr8(m, a4 + 1u, (uint8_t)(rd8(m, a4 + 1u) | 0x80u)); /* 0x0AE492 */
    r->a[3] = a3;                                        /* 0x0AE498 */
    d1 = (r->d[1] & 0xFFFFFF00u) | rd8(m, a4 + 0x25u);   /* 0x0AE49C */
    d1 = (uint32_t)((int32_t)d1 >> 1);                   /* 0x0AE4A0 asr.l #1 */
    d1 = set_word(d1, (uint16_t)(d1 & 3u));              /* 0x0AE4A2 */
    r->d[1] = d1;
    wr8(m, a4 + 0x29u, (uint8_t)d1);                     /* 0x0AE4A6 */
    d0 = set_word(r->d[0], rd16(m, a4 + 0x22u));         /* 0x0AE4AA */
    r->d[0] = d0;
    d2 = set_word(r->d[2], rd16(m, a3 + (uint32_t)(int16_t)(d0 & 0xFFFFu) * 8 + 2u)); /* 0x0AE4AE */
    d3 = set_word(r->d[3], rd16(m, a3 + (uint32_t)(int16_t)(d0 & 0xFFFFu) * 8 + 6u)); /* 0x0AE4B2 */
    r->d[2] = d2; r->d[3] = d3;
    push_long(m, r, 0x000AE4BCu);                        /* 0x0AE4B6 jsr 0x0A9E82 */
    if (h_0A9E82(m, r) < 0)
        return -1;
    d5 = (uint16_t)((((uint16_t)d3) * 2u) + (uint16_t)d1); /* 0x0AE4BC..0x0AE4C0 */
    d5 = set_word(r->d[5], (uint16_t)rd8(m, 0x000AE69Au + (uint32_t)(int16_t)d5)); /* 0x0AE4C2..0x0AE4CA */
    r->d[5] = d5;
    if (rd8(m, a5 - 0x7E62u) != 0u || rd8(m, a5 + 0x21Cu) == 0u ||
        rd8(m, a5 - 0x326Bu) == 2u || (d5 & 0xFFFFu) == 0x8Bu) { /* 0x0AE4CE..0x0AE4EC */
        wr16(m, a5 - 0x32B4u, (uint16_t)d5);             /* 0x0AE4EE */
        push_word(m, r, (uint16_t)d5);                   /* 0x0AE4F2 */
        push_long(m, r, 0x000AE4FAu);                    /* 0x0AE4F4 jsr 0x0F42E6 */
        if (Bb_0F42E6(m, r) < 0)
            return -1;
        r->a[7] += 2u;                                   /* 0x0AE4FA */
    }
    push_long(m, r, d3);                                 /* 0x0AE4FC */
    push_long(m, r, 0x000AE504u);                        /* 0x0AE4FE jsr ([0x0AE51A,pc,d3.w*4]) */
    {
        uint32_t target = rd32(m, 0x000AE51Au + (uint32_t)(int16_t)(d3 & 0xFFFFu) * 4);
        if (target == 0x000AE516u) {
            wr32(m, a4, 0u);                             /* 0x0AE516 clr.l (a4) */
            r->a[7] += 4u;
        } else if (target == 0x000AE508u) {
            uint8_t c = (uint8_t)(rd8(m, a5 + 0x6D0Bu) - 1u);
            wr8(m, a5 + 0x6D0Bu, c);                     /* 0x0AE508 */
            if (c == 0u) {
                wr8(m, a5 + 0x6CEEu, 0xFFu);
                wr8(m, a5 + 0x6CEFu, 0xFFu);
            }
            wr32(m, a4, 0u);
            r->a[7] += 4u;
        } else {
            return -1;                                   /* 0x0AE75C (no capture reaches it yet, not counted) */
        }
    }
    r->d[3] = rd32(m, r->a[7]);                          /* 0x0AE504 move.l (a7)+,d3 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                       /* 0x0AE506 rts */
    return 0;
}

/* ROM 0x0AC830: item pickup: 0x0AE492 (score/sound/cleanup), then dispatch
 * on D3 through the 7-entry table 0x0AC892. Each handler loads A0 with a
 * per-category counter at A5+0x6Axx and calls 0x0B05E2 (increment it, saturate
 * at 0xFF, only in game mode A5-0x326B == 2). */
static void bump_counter(const f3mem_t *m, f3regs_t *r, uint16_t off, uint32_t ret_pc)
{
    r->a[0] = r->a[5] + off;                             /* lea off(a5),a0 */
    push_long(m, r, ret_pc);                             /* jsr 0x0B05E2 */
    if (rd8(m, r->a[5] - 0x326Bu) == 2u) {               /* 0x0B05E2 */
        uint8_t v = (uint8_t)(rd8(m, r->a[0]) + 1u);     /* 0x0B05EA addq.b #1,(a0) */
        if (v == 0u)
            v = 0xFFu;                                   /* 0x0B05EC bcc ; 0x0B05EE st.b */
        wr8(m, r->a[0], v);
    }
    r->a[7] += 4u;                                       /* 0x0B05F0 rts */
}

static int h_0AC830(const f3mem_t *m, f3regs_t *r)
{
    uint32_t target;
    uint16_t d3;

    push_long(m, r, 0x000AC834u);                        /* 0x0AC830 bsr.w 0x0AE492 */
    if (h_0AE492(m, r) < 0)
        return -1;
    d3 = (uint16_t)r->d[3];
    target = rd32(m, 0x000AC892u + (uint32_t)(int16_t)d3 * 4u); /* 0x0AC834 jsr ([$ac892,pc,d3.w*4]) */
    push_long(m, r, 0x000AC83Au);
    switch (target) {
    case 0x000AC83Cu: bump_counter(m, r, 0x6A88u, 0x000AC846u); break;
    case 0x000AC848u: bump_counter(m, r, 0x6A8Bu, 0x000AC852u); break;
    case 0x000AC854u: bump_counter(m, r, 0x6A87u, 0x000AC85Eu); break;
    case 0x000AC860u: bump_counter(m, r, 0x6A86u, 0x000AC86Au); break;
    case 0x000AC86Cu: bump_counter(m, r, 0x6A85u, 0x000AC876u); break;
    case 0x000AC878u: bump_counter(m, r, 0x6A89u, 0x000AC882u); break;
    case 0x000AC884u: bump_counter(m, r, 0x6A84u, 0x000AC88Eu); break;
    case 0x000AC876u: break;                             /* shared bare rts */
    default: return -1;
    }
    r->a[7] += 4u;                                       /* handler rts pops the 0x0AC83A jsr return */
    r->a[7] += 4u;                                       /* 0x0AC83A rts (pops the caller's return) */
    return 0;
}

int Bb_0ACE70(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0;

    if ((int16_t)rd16(m, a4 + 0x28u) > 1) {              /* 0x0ACE70 cmpi.w #1,$28(a4) ; ble */
        if ((rd8(m, a4 + 0x25u) & 0x10u) == 0u) {        /* 0x0ACE78 */
            wr8(m, a4 + 0x25u, (uint8_t)(rd8(m, a4 + 0x25u) | 0x10u)); /* 0x0ACE80 */
            wr16(m, a4 + 0x12u, (uint16_t)(rd16(m, a4 + 0x12u) - 0x0600u)); /* 0x0ACE86 */
        }
        wr8(m, a4 + 2u, (uint8_t)(rd8(m, a4 + 2u) & ~0x40u)); /* 0x0ACE8C */
        if (rd8(m, a4 + 2u) & 2u) {                      /* 0x0ACE92 */
            uint16_t idx = rd16(m, a4 + 0x22u);

            r->a[1] = 0x000AAA60u;                       /* 0x0ACF06 */
            r->d[0] = set_word(r->d[0], idx);            /* 0x0ACF0A */
            if (rd16(m, 0x000AAA60u + (uint32_t)((int32_t)(int16_t)idx * 8) + 6u) == 0x22u) /* 0x0ACF0E */
                wr8(m, a4 + 0x24u, 7u);                  /* 0x0ACF1E */
            else
                wr8(m, a4 + 0x24u, 5u);                  /* 0x0ACF16 */
            r->a[7] += 4u;
            return 0;
        }
    } else {
        wr8(m, a4 + 0x25u, (uint8_t)(rd8(m, a4 + 0x25u) & ~1u)); /* 0x0ACE9C */
    }
    d0 = rd32(m, a4 + 0x2Cu);                            /* 0x0ACEA2 */
    wr32(m, a4 + 6u, rd32(m, a4 + 6u) + d0);             /* 0x0ACEA6 */
    if ((int16_t)rd16(m, a4 + 6u) < 0x18)                /* 0x0ACEAA */
        wr16(m, a4 + 6u, 0x0018u);                       /* 0x0ACEB2 */
    if ((int16_t)rd16(m, a4 + 6u) > 0x0128)              /* 0x0ACEB8 */
        wr16(m, a4 + 6u, 0x0128u);                       /* 0x0ACEC0 */
    d0 = rd32(m, a4 + 0x28u);                            /* 0x0ACEC6 */
    wr32(m, a4 + 0x0Au, rd32(m, a4 + 0x0Au) + d0);       /* 0x0ACECA */
    d0 = (uint32_t)((int32_t)d0 + 0x4000);               /* 0x0ACECE */
    if ((int32_t)d0 > 0x00070000)                        /* 0x0ACED4 */
        d0 = 0x00070000u;                                /* 0x0ACEDC */
    r->d[0] = d0;
    wr32(m, a4 + 0x28u, d0);                             /* 0x0ACEE2 */
    if (rd8(m, a4 + 0x25u) & 8u) {                       /* 0x0ACEE6 */
        push_long(m, r, a4);                             /* 0x0ACEEE pea (a4) */
        push_long(m, r, 0x000ACEF6u);                    /* 0x0ACEF0 jsr 0x0431AE */
        if (Bb_0431AE(m, r) < 0)
            return -1;
        r->a[7] += 4u;                                   /* 0x0ACEF6 */
    }
    if (rd8(m, a4 + 0x25u) & 1u) {                       /* 0x0ACEFA bclr #0,$25(a4) */
        wr8(m, a4 + 0x25u, (uint8_t)(rd8(m, a4 + 0x25u) & ~1u));
        return h_0AC830(m, r);                           /* 0x0ACF00 bne 0x0AC830 */
    }
    r->a[7] += 4u;                                       /* 0x0ACF04 rts */
    return 0;
}
