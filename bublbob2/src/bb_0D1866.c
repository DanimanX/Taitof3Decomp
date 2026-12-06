/* ROM 0x0D1866: shrink boss HP bar tiles via Bb_01B434_copy / clearing 0x610108
 * entries until scaled count - 1 < A5+0x6F0C, then advance phase and call 0x0D18EE.
 * Fixed: the 0D18EE dispatcher jsr pushes 0D18FA (was 0D18FC). */
#include "bb_auto.h"

/* ROM 0x042694: dispatch effect spawner 0x2D (Bb_0C8DEA) via table 0x0426DE. */
static int h_042694_2d(const f3mem_t *m, f3regs_t *r)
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
    uint32_t extra = sp + 0x12u;
    uint16_t d4 = 0x0012u;
    int i;

    r->a[7] -= 36u;
    for (i = 0; i < 5; i++)
        wr32(m, r->a[7] + (uint32_t)i * 4u, sv_d[i]);
    for (i = 0; i < 4; i++)
        wr32(m, r->a[7] + 20u + (uint32_t)i * 4u, sv_a[i]);

    d3 = rd16(m, extra);
    extra += 2u;
    if (d3 > 0u) {
        uint16_t cnt = (uint16_t)(d3 - 1u);
        uint32_t src = extra + (uint32_t)cnt * 2u + 2u;
        for (;;) {
            src -= 2u;
            push_word(m, r, rd16(m, src));
            d4 = (uint16_t)(d4 + 2u);
            if (cnt-- == 0u)
                break;
        }
    }
    r->a[6] = a6;
    r->a[0] = a0 + 4u;
    r->a[1] = a1;
    r->d[0] = set_word(r->d[0], d0);
    r->d[1] = d1;
    r->d[2] = d2;
    push_long(m, r, a6);
    push_long(m, r, a1);
    push_long(m, r, d1);
    push_long(m, r, d2);
    push_word(m, r, d0);
    push_long(m, r, 0x000426D6u);
    if (target == 0x000C8DEAu) {
        if (Bb_0C8DEA(m, r) < 0)
            return -1;
    } else {
        return -1;
    }
    r->a[7] += (uint32_t)d4;
    for (i = 0; i < 5; i++)
        r->d[i] = sv_d[i];
    r->a[0] = sv_a[0];
    r->a[1] = sv_a[1];
    r->a[2] = sv_a[2];
    r->a[6] = sv_a[3];
    r->a[7] += 36u;
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x0D1914: spawn boss HP indicator effect 0x2D via 0x042694 on timer
 * A5+0x6F19 when A5+0x6F15 is clear (reset if A5+0x6F17 is set). */
static int h_0D1914(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if (rd8(m, a5 + 0x6F17u) != 0u)
        wr8(m, a5 + 0x6F15u, 0u);
    if (rd8(m, a5 + 0x6F15u) == 0u) {
        uint8_t t = (uint8_t)(rd8(m, a5 + 0x6F19u) - 1u);

        wr8(m, a5 + 0x6F19u, t);
        if (t & 0x80u) {
            wr8(m, a5 + 0x6F19u, 0x10u);
            wr8(m, a5 + 0x6F15u, 1u);
            push_word(m, r, 0u);
            push_long(m, r, 0u);
            push_long(m, r, 0u);
            push_long(m, r, r->a[6]);
            push_word(m, r, 0x002Du);
            push_long(m, r, 0x000D1952u);
            if (h_042694_2d(m, r) < 0)
                return -1;
            r->a[7] += 0x10u;
        }
    }
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x0D18EE: dispatch boss HP indicator init (0x0D1906) or tick (0x0D1914) on A5+0x6F18. */
static int h_0D18EE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = rd8(m, a5 + 0x6F18u);

    r->d[0] = d0;
    push_long(m, r, 0x000D18FAu);
    if (d0 == 0u) {
        /* ROM 0x0D1906: initialize boss HP indicator timer/flag and advance A5+0x6F18. */
        wr8(m, a5 + 0x6F19u, 0u);
        wr8(m, a5 + 0x6F15u, 0u);
        wr8(m, a5 + 0x6F18u, (uint8_t)(rd8(m, a5 + 0x6F18u) + 1u));
        r->a[7] += 4u;
    } else if (d0 == 1u) {
        if (h_0D1914(m, r) < 0)
            return -1;
    } else {
        return -1;
    }
    r->a[7] += 4u;
    return 0;
}

int Bb_0D1866(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    for (;;) {
        uint16_t d0 = (uint16_t)(rd8(m, a5 + 0x6F16u) - 1u); /* 0x0D1866-0x0D186C */
        uint16_t sh = (uint16_t)r->d[4];       /* 0x0D186E */
        uint32_t a0;

        if (sh != 0u) {                        /* 0x0D1870 beq */
            sh &= 63u;                         /* 0x0D1872 lsl.w d4,d0 */
            d0 = (sh >= 16u) ? 0u : (uint16_t)(d0 << sh);
        }
        r->d[0] = d0;
        if ((int16_t)d0 < (int16_t)rd16(m, a5 + 0x6F0Cu)) { /* 0x0D1874-0x0D1878 cmp.w $6f0c(a5),d0 ; bge */
            uint8_t cnt = rd8(m, a5 + 0x6F16u); /* 0x0D187A */

            if (cnt == 0u || (cnt & 0x80u))    /* 0x0D187E-0x0D1880 */
                wr8(m, a5 + 0x6F0Eu, (uint8_t)(rd8(m, a5 + 0x6F0Eu) + 1u)); /* 0x0D1882 */
            break;
        }
        a0 = rd32(m, a5 + 0x6F10u);            /* 0x0D188E / 0x0D18B6 */
        r->a[0] = a0;
        if (rd8(m, a5 + 0x6F14u) == 0u) {      /* 0x0D1888-0x0D188C */
            r->a[1] = 0x00084C22u;             /* 0x0D1892 */
            push_long(m, r, 0x00084C22u);      /* 0x0D1898 */
            push_word(m, r, 0x0056u);          /* 0x0D189A */
            push_long(m, r, a0);               /* 0x0D189E */
            push_long(m, r, 0x000D18A6u);      /* 0x0D18A0 jsr $1b434 */
            Bb_01B434_copy(m, r);
            r->a[7] += 0x0Au;                  /* 0x0D18A6 */
            wr8(m, a5 + 0x6F14u, (uint8_t)(rd8(m, a5 + 0x6F14u) ^ 1u)); /* 0x0D18AA */
            wr8(m, a5 + 0x6F16u, (uint8_t)(rd8(m, a5 + 0x6F16u) - 1u)); /* 0x0D18B0 */
        } else {
            wr32(m, a0, 0u);                   /* 0x0D18BA clr.l (a0) */
            wr8(m, a5 + 0x6F14u, (uint8_t)(rd8(m, a5 + 0x6F14u) ^ 1u)); /* 0x0D18BC */
            wr8(m, a5 + 0x6F16u, (uint8_t)(rd8(m, a5 + 0x6F16u) - 1u)); /* 0x0D18C2 */
            wr32(m, a5 + 0x6F10u, a0 - 4u);    /* 0x0D18C6 */
        }
    }
    push_long(m, r, 0x000D18D4u);              /* 0x0D18D0 bsr.w $d18ee */
    if (h_0D18EE(m, r) < 0)
        return -1;
    r->a[7] += 4u;                             /* 0x0D18D4 rts */
    return 0;
}
