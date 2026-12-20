/* ROM 0x007260: AI command matcher (entry 7 of the 0x006A32 jump table): set anim A2+0x58 on a matched input. */
#include "kk_auto.h"

/* ROM 0x007420: D0.w = edge bits 2..0 of A2+0x68/0x69. */
static void sKk_007420(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0 = (uint16_t)(rd8(m, r->a[2] + 0x68u) & 7u);        /* 0x007420 */
    uint16_t d1 = (uint16_t)(rd8(m, r->a[2] + 0x69u) & 7u);

    d0 ^= d1;                                                      /* 0x007430 */
    r->d[0] = set_word(r->d[0], d0);
    r->d[1] = set_word(r->d[1], d1);
    r->a[7] += 4u;                                                 /* 0x007432 */
}

/* 0x007434 (no capture reaches it yet, not counted): remap D7.w via ROM table at 0x007440. */
static void sKk_007434(const f3mem_t *m, f3regs_t *r)
{
    int16_t idx = (int16_t)((uint16_t)r->d[7] * 2u);               /* 0x007434 */

    r->d[7] = set_word(r->d[7], (uint16_t)(rd16(m, 0x007440u + (uint32_t)(int32_t)idx) & 0x00FFu));
    r->a[7] += 4u;                                                 /* 0x00743E */
}

/* 0x007450 (no capture reaches it yet, not counted) */
static void sKk_007450(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint16_t d0 = (uint16_t)((rd8(m, a2 + 0x66u) >> 4) & 4u);      /* 0x007450 */
    uint16_t d1 = (uint16_t)((rd8(m, a2 + 0x67u) >> 4) & 4u);

    d0 ^= d1;                                                      /* 0x007464 */
    if (d0 != 0u) {
        d0 = (uint16_t)(rd8(m, a2 + 0x68u) & 4u);                  /* 0x00746A */
        d1 = (uint16_t)(rd8(m, a2 + 0x69u) & 4u);
        d0 ^= d1;
    }
    r->d[0] = set_word(r->d[0], d0);
    r->d[1] = set_word(r->d[1], d1);
    r->a[7] += 4u;                                                 /* 0x007468 / 0x00747C */
}

/* 0x0074BE (no capture reaches it yet, not counted): D0 = -1 if opponent A2+0x6C is free, else 0. */
static void sKk_0074BE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = rd32(m, r->a[2] + 0x6Cu);                        /* 0x0074BE */
    uint8_t f0 = rd8(m, a3);

    r->a[3] = a3;
    if ((f0 & 0x80u) != 0u ||
        ((f0 & 0x10u) != 0u && rd16(m, a3 + 0x1Au) != 0u) ||
        (f0 & 0x04u) != 0u ||
        rd16(m, a3 + 0xA6u) != 0u)
        r->d[0] = 0u;                                              /* 0x0074EA */
    else
        r->d[0] = 0xFFFFFFFFu;                                     /* 0x0074E6 */
    r->a[7] += 4u;
}

/* ROM 0x0077F0: match a directional command sequence in the A2+0x70 ring buffer. */
static void sKk_0077F0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a0 = r->a[0], a1 = r->a[1];
    uint32_t d0 = 7u, d1 = r->d[1];
    uint16_t w;

    if ((int32_t)rd32(m, rd32(m, a2 + 0x6Cu) + 4u) <= (int32_t)rd32(m, a2 + 4u))
        a1 = a0;
    a0 = rd32(m, a2 + 0x70u);
    if (rd8(m, a2) & 0x80u)
        d0 = 0x000Bu;

    for (;;) {
        uint8_t b = (uint8_t)(~rd8(m, a0)) & 0x0Fu;
        d1 = (d1 & 0xFFFFFF00u) | b;
        if (b == rd8(m, a1))
            break;
        a0 += 1u;
        w = (uint16_t)(d0 - 1u);
        d0 = set_word(d0, w);
        if (w == 0xFFFFu)
            goto done;
    }

    a0 += 1u;
    a1 += 1u;
    d0 = 9u;
    for (;;) {
        uint8_t b = (uint8_t)(~rd8(m, a0)) & 0x0Fu;
        d1 = (d1 & 0xFFFFFF00u) | b;
        if (b == rd8(m, a1)) {
            a0 += 1u;
            a1 += 1u;
            d0 = 9u;
            if ((int8_t)rd8(m, a1) < 0)
                break;
            continue;
        }
        a0 += 1u;
        w = (uint16_t)(d0 - 1u);
        d0 = set_word(d0, w);
        if (w == 0xFFFFu)
            break;
    }
done:
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;
}

/* Matched-input tail (no capture reaches it yet, not counted): set bit 5 of A2+1, anim A2+0x58 = v, plus the D7 remap when ret != 0. */
static void sKk_set(const f3mem_t *m, f3regs_t *r, uint16_t v, uint32_t ret)
{
    uint32_t a2 = r->a[2];

    wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) | 0x20u));
    wr16(m, a2 + 0x58u, v);
    if (ret != 0u) {
        push_long(m, r, ret);
        sKk_007434(m, r);
        wr16(m, a2 + 0x58u, (uint16_t)(rd16(m, a2 + 0x58u) + (uint16_t)r->d[7]));
    }
}

static int sKk_try(const f3mem_t *m, f3regs_t *r, uint32_t t0, uint32_t t1, uint32_t ret)
{
    r->a[0] = t0;
    r->a[1] = t1;
    push_long(m, r, ret);
    sKk_0077F0(m, r);
    return (int16_t)(uint16_t)r->d[0] >= 0;
}

int Kk_007260(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    if ((int16_t)rd16(m, a2 + 0x60u) <= 0x22) {                    /* 0x007260 */
        push_long(m, r, 0x0000726Cu);
        sKk_007450(m, r);                                          /* 0x007268 */
        if ((uint16_t)r->d[0] != 0u) {
            push_long(m, r, 0x00007272u);
            if (Kk_007722(m, r) < 0)                               /* 0x00726E */
                return -1;
            if ((int16_t)(uint16_t)r->d[0] <= 0x54) {
                push_long(m, r, 0x0000727Cu);
                sKk_0074BE(m, r);                                  /* 0x007278 */
                if ((uint16_t)r->d[0] != 0u &&
                    sKk_try(m, r, 0x00006B37u, 0x00006B3Fu, 0x0000728Au)) {
                    sKk_set(m, r, 0x0042u, 0u);                    /* 0x00728E */
                    goto out;
                }
            }
        }
    }

    push_long(m, r, 0x000072A0u);
    sKk_007420(m, r);                                              /* 0x00729C */
    if ((uint16_t)r->d[0] != 0u) {
        r->d[7] = set_word(r->d[7], (uint16_t)r->d[0]);            /* 0x0072A4 */
        if (sKk_try(m, r, 0x00006AC7u, 0x00006ACBu, 0x000072B2u))
            sKk_set(m, r, 0x003Du, 0x000072C8u);                   /* 0x0072B8 */
        else if (sKk_try(m, r, 0x00006A9Fu, 0x00006A9Au, 0x000072DAu))
            sKk_set(m, r, 0x0033u, 0x000072F0u);                   /* 0x0072E0 */
        else if (sKk_try(m, r, 0x00006AC4u, 0x00006AC4u, 0x00007302u))
            sKk_set(m, r, 0x0038u, 0x00007318u);                   /* 0x007308 */
        else if (sKk_try(m, r, 0x00006A8Eu, 0x00006A94u, 0x0000732Au))
            sKk_set(m, r, 0x002Eu, 0x00007340u);                   /* 0x007330 */
    }
out:
    r->a[7] += 4u;                                                 /* rts */
    return 0;
}
