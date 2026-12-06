/* ROM 0x0CCCBC: boss phase-5 scatter attack step; sets bit 1 of +0x76(A6),
 * counts down A5+0x6EE4 (spawning 6 projectiles via 0x042694(0x32) every 4
 * ticks), and when it underflows clears bit 1 of +0x76, sets bit 5 of +2(A6),
 * advances +0x70(A6), and picks edge index +0x62(A6) relative to target +0x7C.
 * Fixed (stack compare): 0x042694 sets A2 = extra-word pointer and D3 = 0xFFFF before the constructor. */
#include "bb_auto.h"

/* ROM 0x042694: dispatch projectile/effect constructor 0x32 -> Bb_0C5AB0. */
static int h_042694_32(const f3mem_t *m, f3regs_t *r)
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
    r->a[2] = extra_a2;                        /* 0x0426AE lea $36(a7),a2; 0x0426B6 (a2)+ */
    r->d[3] = set_word(r->d[3], 0xFFFFu);      /* 0x0426B8-0x0426C4 subq/dbra end */
    r->d[0] = set_word(r->d[0], d0);
    r->d[1] = d1;
    r->d[2] = d2;
    push_long(m, r, a6);                       /* 0x0426C8 pea (a6) */
    push_long(m, r, a1);                       /* 0x0426CA pea (a1) */
    push_long(m, r, d1);                       /* 0x0426CC move.l d1,-(a7) */
    push_long(m, r, d2);                       /* 0x0426CE move.l d2,-(a7) */
    push_word(m, r, d0);                       /* 0x0426D0 move.w d0,-(a7) */
    push_long(m, r, 0x000426D6u);              /* 0x0426D2 jsr ([a0]) */
    if (target == 0x000C5AB0u) {
        if (Bb_0C5AB0(m, r) < 0)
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

int Bb_0CCCBC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];
    uint16_t timer;

    wr8(m, a6 + 0x76u, (uint8_t)(rd8(m, a6 + 0x76u) | 0x02u)); /* 0x0CCCBC */
    timer = (uint16_t)(rd16(m, a5 + 0x6EE4u) - 1u);             /* 0x0CCCC2 */
    wr16(m, a5 + 0x6EE4u, timer);
    if ((int16_t)timer >= 0) {                                  /* 0x0CCCC6 bpl */
        uint16_t q = (uint16_t)(((timer >> 2) << 2) & 0xFFFFu); /* 0x0CCCFE-0x0CCD06 */

        r->d[0] = (uint32_t)q;
        if (q == timer) {                                       /* 0x0CCD08-0x0CCD0C */
            push_word(m, r, 0u);                                /* 0x0CCD0E */
            push_long(m, r, rd32(m, a6 + 6u));                  /* 0x0CCD12 */
            push_long(m, r, rd32(m, a6 + 0x0Au));               /* 0x0CCD16 */
            push_long(m, r, a6);                                /* 0x0CCD1A */
            push_word(m, r, 0x0032u);                           /* 0x0CCD1C */
            push_long(m, r, 0x000CCD26u);                       /* 0x0CCD20 jsr 0x042694 */
            if (h_042694_32(m, r) < 0)
                return -1;
            r->a[7] += 0x10u;                                   /* 0x0CCD26 lea $10(a7),a7 */
        }
    } else {
        uint32_t a0 = rd32(m, a6 + 0x7Cu);                      /* 0x0CCCD8 */
        uint8_t idx = 0u;
        uint16_t d1;

        wr8(m, a6 + 0x76u, (uint8_t)(rd8(m, a6 + 0x76u) & ~0x02u)); /* 0x0CCCC8 */
        wr8(m, a6 + 2u, (uint8_t)(rd8(m, a6 + 2u) | 0x20u));        /* 0x0CCCCE */
        wr8(m, a6 + 0x70u, (uint8_t)(rd8(m, a6 + 0x70u) + 1u));     /* 0x0CCCD4 */
        r->a[0] = a0;
        d1 = (uint16_t)(rd16(m, a6 + 6u) - rd16(m, a0 + 6u));       /* 0x0CCCDE-0x0CCCE2 */
        if (d1 & 0x8000u)                                           /* 0x0CCCE6 bpl */
            idx = (uint8_t)(idx + 1u);                              /* 0x0CCCE8 */
        d1 = (uint16_t)(rd16(m, a6 + 0x0Au) - rd16(m, a0 + 0x0Au)); /* 0x0CCCEA-0x0CCCEE */
        if (d1 & 0x8000u)                                           /* 0x0CCCF2 bpl */
            idx = (uint8_t)(idx + 2u);                              /* 0x0CCCF4 */
        r->d[0] = (uint32_t)idx;                                    /* 0x0CCCDC */
        r->d[1] = set_word(r->d[1], d1);
        wr8(m, a6 + 0x62u, rd8(m, 0x000CCD2Cu + (uint32_t)idx));    /* 0x0CCCF6 */
    }
    r->a[7] += 4u;                                                  /* 0x0CCD2A rts */
    return 0;
}
