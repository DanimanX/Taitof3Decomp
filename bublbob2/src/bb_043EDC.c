/* ROM 0x043EDC: burst a special bubble by player +0x15, trigger chain reaction,
 * award 1 point, record facing into bit 7 of +3, and start burst animation. */
#include "bb_auto.h"

/* ROM 0x005FE6: add long SP+4 to player SP+8 score A5+0x230+4p during play. */
static void h_005FE6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp = r->a[7];
    uint32_t p, d1;
    uint16_t d2;

    if (rd8(m, a5 - 0x326Bu) != 2u)                                      /* 0x005FEA */
        goto out;
    p = (uint32_t)(int32_t)(int16_t)rd16(m, sp + 8u);                    /* 0x005FF2 */
    d1 = rd32(m, a5 + 0x230u + p * 4u) + rd32(m, sp + 4u);               /* 0x005FF6-0x005FFC */
    if (!((d1 - 0x05F5E0FFu) & 0x80000000u))                             /* 0x006000 */
        d1 = 0x05F5E0FFu;
    wr32(m, a5 + 0x230u + p * 4u, d1);                                   /* 0x00600E */
    if ((d1 - rd32(m, a5 + 0x220u)) & 0x80000000u)                       /* 0x006014 */
        goto out;
    if (d1 == rd32(m, a5 + 0x220u)) {                                    /* 0x00601A */
        d2 = rd16(m, a5 + 0x242u + p * 2u);                              /* 0x00601C */
        r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
        if ((uint16_t)(d2 - rd16(m, a5 + 0x240u)) & 0x8000u)             /* 0x006022 */
            goto out;
    }
    wr32(m, a5 + 0x220u, d1);                                            /* 0x006028 */
    wr16(m, a5 + 0x240u, rd16(m, a5 + 0x242u + p * 2u));                 /* 0x00602C */
out:
    r->a[7] += 4u;                                                       /* 0x006034 */
}

/* ROM 0x043B82: chain reaction on floating bubbles touching SP+4. */
static void h_043B82(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], a0 = r->a[5] - 0x66B8u, a1 = rd32(m, sp + 4u);
    uint32_t sv0 = r->d[0], sv4 = r->d[4], sva0 = r->a[0], sva1 = r->a[1];
    uint16_t d4;
    int i;

    wr32(m, sp - 16u, sv0); wr32(m, sp - 12u, sv4);                      /* 0x043B82 */
    wr32(m, sp - 8u, sva0); wr32(m, sp - 4u, sva1);
    r->a[7] = sp - 16u;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x17u;                           /* 0x043B8A */
    wr16(m, a1 + 0x18u, 0x1313u);                                        /* 0x043B92 */
    if (rd8(m, r->a[6] + 1u) & 0x20u) {                                  /* 0x043B98 */
        for (i = 0x17; ; i--) {
            if ((rd8(m, a0) & 0x80u) && rd8(m, a0 + 0x2Bu) == 1u &&
                a0 != a1 && (rd8(m, r->a[6] + 1u) & 0x20u)) {
                wr16(m, a0 + 0x18u, 0x1313u);                            /* 0x043BBA */
                push_long(m, r, a0);
                push_long(m, r, a1);
                push_word(m, r, 0u);
                r->a[0] = a0; r->a[1] = a1;
                push_long(m, r, 0x043BCEu);
                Bb_016ADE(m, r);
                d4 = rd16(m, r->a[7]);
                r->d[4] = (r->d[4] & 0xFFFF0000u) | d4;
                r->a[7] += 0x0Au;
                wr16(m, a0 + 0x18u, 0x1212u);
                if (d4 != 0u) {
                    wr8(m, a0 + 0x2Bu, 4u);
                    wr8(m, a0 + 0x15u, rd8(m, a1 + 0x15u));
                }
            }
            a0 += 0x40u;                                                 /* 0x043BEA */
            r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)(i - 1);
            if (i == 0)
                break;
        }
    }
    wr16(m, a1 + 0x18u, 0x1212u);                                        /* 0x043BF2 */
    r->d[0] = sv0; r->d[4] = sv4; r->a[0] = sva0; r->a[1] = sva1;        /* 0x043BF8 */
    r->a[7] = sp + 4u;                                                   /* 0x043BFC */
}

int Bb_043EDC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];
    uint32_t p, a0, bit;

    wr8(m, a6 + 0x0Eu, 0u);                                              /* 0x043EDC */
    p = rd8(m, a6 + 0x15u);                                              /* 0x043EE2-0x043EE4 */
    wr8(m, a5 + 0x224u + p, (uint8_t)(rd8(m, a5 + 0x224u + p) + 1u));    /* 0x043EE8 */
    a0 = 0x00404948u + p * 0x80u;                                        /* 0x043EEE-0x043EF2 */
    r->a[0] = a0;
    push_long(m, r, a6);                                                 /* 0x043EFA */
    push_long(m, r, 0x043F00u);                                          /* 0x043EFC */
    h_043B82(m, r);
    r->a[7] += 4u;                                                       /* 0x043F00 */
    wr8(m, a6 + 1u, rd8(m, a6 + 1u) & (uint8_t)~0x20u);                  /* 0x043F04 */
    wr8(m, a6 + 0x2Bu, 6u);                                              /* 0x043F0A */
    wr32(m, a6 + 0x38u, rd32(m, 0x043DE4u + (int32_t)(int16_t)rd16(m, a0 + 0x6Eu) * 4)); /* 0x043F10-0x043F14 */
    wr16(m, a6 + 0x3Eu, 0xFFFFu);                                        /* 0x043F1C */
    wr16(m, a6 + 0x3Cu, 0u);                                             /* 0x043F22 */
    push_long(m, r, a6);                                                 /* 0x043F28 */
    push_long(m, r, 0x043F2Eu);                                          /* 0x043F2A */
    if (Bb_0431AE(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                                       /* 0x043F2E */
    p = rd8(m, a6 + 0x15u);                                              /* 0x043F32-0x043F34 */
    push_word(m, r, (uint16_t)p);                                        /* 0x043F38 */
    push_long(m, r, 1u);                                                 /* 0x043F3A */
    push_long(m, r, 0x043F44u);                                          /* 0x043F3E jsr 0x005FE6 */
    h_005FE6(m, r);
    r->a[7] += 6u;                                                       /* 0x043F44 */
    bit = (rd8(m, 0x00404948u + (p << 7)) >> 1) & 1u;                    /* 0x043F48-0x043F4A */
    wr8(m, a6 + 3u, (uint8_t)((rd8(m, a6 + 3u) & 0x7Fu) | (bit << 7)));  /* 0x043F54 */
    r->d[0] = bit;
    push_long(m, r, a6);                                                 /* 0x043F5A -> 0x043F88 */
    push_long(m, r, 0x043F8Eu);                                          /* 0x043F8A */
    if (Bb_0431AE(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                                       /* 0x043F8E */
    if (rd8(m, a6 + 2u) & 0x80u) {                                       /* 0x043F92-0x043F98 */
        /* 0x043F9A (no capture reaches it yet, not counted) */
        return -1;
    }
    r->a[7] += 4u;                                                       /* 0x043FCE rts */
    return 0;
}
