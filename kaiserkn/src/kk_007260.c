/* ROM 0x007260: AI command matcher (entry 7 of the 0x006A32 jump table): set anim A2+0x58 on a matched input. */
#include "kk_auto.h"

/* ROM 0x007434: remap D7.w via ROM table at 0x007440. */
static void sKk_007434(const f3mem_t *m, f3regs_t *r)
{
    int16_t idx = (int16_t)((uint16_t)r->d[7] * 2u);               /* 0x007434 */

    r->d[7] = set_word(r->d[7], (uint16_t)(rd16(m, 0x007440u + (uint32_t)(int32_t)idx) & 0x00FFu));
    r->a[7] += 4u;                                                 /* 0x00743E */
}

/* Matched-input tail: set bit 5 of A2+1, anim A2+0x58 = v, plus the D7 remap when ret != 0. */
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
    Kk_0077F0(m, r);
    return (int16_t)(uint16_t)r->d[0] >= 0;
}

int Kk_007260(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    if ((int16_t)rd16(m, a2 + 0x60u) > 0x22)                       /* 0x007260..0x007266 */
        goto normal;
    push_long(m, r, 0x0000726Cu);                                  /* 0x007268 */
    Kk_007450(m, r);
    if ((uint16_t)r->d[0] == 0u)                                   /* 0x00726C */
        goto normal;
    push_long(m, r, 0x00007272u);                                  /* 0x00726E */
    if (Kk_007722(m, r) < 0)
        return -1;
    if ((int16_t)(uint16_t)r->d[0] > 0x54)                         /* 0x007272..0x007276 */
        goto normal;
    push_long(m, r, 0x0000727Cu);                                  /* 0x007278 */
    Kk_0074BE(m, r);
    if ((uint16_t)r->d[0] == 0u)                                   /* 0x00727C */
        goto normal;
    if (sKk_try(m, r, 0x00006B37u, 0x00006B3Fu, 0x0000728Au)) {    /* 0x00727E..0x00728C */
        sKk_set(m, r, 0x0042u, 0u);                                /* 0x00728E..0x00729A */
        goto out;
    }

normal:
    push_long(m, r, 0x000072A0u);                                  /* 0x00729C */
    Kk_007420(m, r);
    if ((uint16_t)r->d[0] != 0u) {                                 /* 0x0072A0 */
        r->d[7] = set_word(r->d[7], (uint16_t)r->d[0]);            /* 0x0072A4 */
        if (sKk_try(m, r, 0x00006AC7u, 0x00006ACBu, 0x000072B2u))  /* 0x0072A6..0x0072B4 */
            sKk_set(m, r, 0x003Du, 0x000072C8u);                   /* 0x0072B8..0x0072CC */
        else if (sKk_try(m, r, 0x00006A9Fu, 0x00006A9Au, 0x000072DAu)) /* 0x0072CE..0x0072DC */
            sKk_set(m, r, 0x0033u, 0x000072F0u);                   /* 0x0072E0..0x0072F4 */
        else if (sKk_try(m, r, 0x00006AC4u, 0x00006AC4u, 0x00007302u)) /* 0x0072F6..0x007304 */
            sKk_set(m, r, 0x0038u, 0x00007318u);                   /* 0x007308..0x00731C */
        else if (sKk_try(m, r, 0x00006A8Eu, 0x00006A94u, 0x0000732Au)) /* 0x00731E..0x00732C */
            sKk_set(m, r, 0x002Eu, 0x00007340u);                   /* 0x007330..0x007344 */
    }
out:
    r->a[7] += 4u;                                                 /* rts */
    return 0;
}
