/* ROM 0x006E66: AI command matcher (entry 3 of the 0x006A32 jump table): set anim A2+0x58 on a matched input. */
#include "kk_auto.h"

/* ROM 0x007408: D0.w = edge bits 6..4 of A2+0x66/0x67. */
static void sKk_007408(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0 = (uint16_t)((rd8(m, r->a[2] + 0x66u) >> 4) & 7u); /* 0x007408 */
    uint16_t d1 = (uint16_t)((rd8(m, r->a[2] + 0x67u) >> 4) & 7u);

    d0 ^= d1;                                                      /* 0x00741C */
    r->d[0] = set_word(r->d[0], d0);
    r->d[1] = set_word(r->d[1], d1);
    r->a[7] += 4u;                                                 /* 0x00741E */
}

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

int Kk_006E66(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    if ((int16_t)rd16(m, a2 + 0x60u) <= 0x22) {                    /* 0x006E66 */
        push_long(m, r, 0x00006E72u);
        sKk_007450(m, r);                                          /* 0x006E6E */
        if ((uint16_t)r->d[0] != 0u &&
            sKk_try(m, r, 0x00006B09u, 0x00006B10u, 0x00006E80u)) {
            sKk_set(m, r, 0x0043u, 0u);                            /* 0x006E84 */
            goto out;
        }
    }

    push_long(m, r, 0x00006E96u);
    sKk_007408(m, r);                                              /* 0x006E92 */
    if ((uint16_t)r->d[0] != 0u) {
        r->d[7] = set_word(r->d[7], (uint16_t)r->d[0]);            /* 0x006E9A */
        if ((int8_t)rd8(m, rd32(m, a2 + 0x2Cu) + 1u) >= 0 &&       /* 0x006E9C */
            sKk_try(m, r, 0x00006A8Eu, 0x00006A94u, 0x00006EB2u))
            sKk_set(m, r, 0x002Eu, 0x00006EC6u);                   /* 0x006EB6 */
        else if (sKk_try(m, r, 0x00006A86u, 0x00006A8Au, 0x00006ED8u))
            sKk_set(m, r, 0x0038u, 0x00006EECu);                   /* 0x006EDC */
        else if (sKk_try(m, r, 0x00006A94u, 0x00006A8Eu, 0x00006EFEu))
            sKk_set(m, r, 0x003Du, 0x00006F14u);                   /* 0x006F04 */
        goto out;
    }

    push_long(m, r, 0x00006F1Eu);
    sKk_007420(m, r);                                              /* 0x006F1A */
    if ((uint16_t)r->d[0] != 0u) {
        r->d[7] = set_word(r->d[7], (uint16_t)r->d[0]);            /* 0x006F22 */
        if (sKk_try(m, r, 0x00006A8Eu, 0x00006A94u, 0x00006F30u))
            sKk_set(m, r, 0x0033u, 0x00006F46u);                   /* 0x006F36 */
    }
out:
    r->a[7] += 4u;                                                 /* rts */
    return 0;
}
