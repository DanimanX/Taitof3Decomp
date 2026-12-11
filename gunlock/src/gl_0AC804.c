/* ROM 0x0AC804: load palettes and fade the foreground mix bytes until the parent timer expires. */
#include "gl_auto.h"

/* ROM 0x0024A4: clear (D1+1) rows of (D0+1) tilemap longs at A0, stride 0x100. */
static void sub_0024A4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0 = r->a[0];
    uint32_t a1 = r->a[1];
    uint32_t d1 = r->d[1];
    uint16_t d0w = (uint16_t)r->d[0];

    push_word(m, r, (uint16_t)r->d[2]);                /* 0x0024A4 */
    r->d[2] = 0u;                                      /* 0x0024A6 */
    for (;;) {
        uint16_t cnt;

        d1 = (d1 >> 16) | (d1 << 16);                  /* 0x0024A8 */
        d1 = set_word(d1, d0w);                        /* 0x0024AA */
        a1 = a0;                                       /* 0x0024AC */
        cnt = (uint16_t)d1;
        for (;;) {
            wr32(m, a1, 0u);                           /* 0x0024AE */
            a1 += 4u;
            cnt = (uint16_t)(cnt - 1u);                /* 0x0024B0 */
            if (cnt == 0xFFFFu)
                break;
        }
        d1 = set_word(d1, 0xFFFFu);
        a0 += 0x100u;                                  /* 0x0024B4 */
        d1 = (d1 >> 16) | (d1 << 16);                  /* 0x0024B8 */
        cnt = (uint16_t)((uint16_t)d1 - 1u);           /* 0x0024BA */
        d1 = set_word(d1, cnt);
        if (cnt == 0xFFFFu)
            break;
    }
    r->d[1] = d1;
    r->d[2] = set_word(r->d[2], rd16(m, r->a[7]));     /* 0x0024BE */
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] = sp + 4u;                                 /* 0x0024C0 */
}

/* ROM 0x013090: run a tilemap command stream at (A2) into layer base A3. */
static int sub_013090(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];

    for (;;) {
        uint16_t d0w = rd16(m, a2);                    /* 0x013090 */
        a2 += 2u;
        r->d[0] = set_word(r->d[0], d0w);
        if ((int16_t)d0w < 0) {                        /* 0x013092 */
            if (d0w == 0xFFFFu) {                      /* 0x013094 */
                r->a[2] = a2;
                r->a[7] += 4u;                         /* 0x01309A */
                return 0;
            }
            /* 0x01309C (no capture reaches it yet, not counted) */
            return -1;
        }
        r->a[2] = a2;
        r->a[3] = a3;
        if ((r->d[0] & (1u << 14)) != 0u) {            /* 0x0130A8..0x0130AC */
            r->d[0] = set_word(r->d[0], d0w & 0x3FFFu); /* 0x0130F4 */
            r->d[1] = set_word(r->d[1], (uint16_t)r->d[0]); /* 0x0130F8 */
            r->d[0] = set_word(r->d[0], rd16(m, a2));  /* 0x0130FA */
            a2 += 2u;
            r->d[2] = set_word(r->d[2], rd16(m, a2));  /* 0x0130FC */
            a2 += 2u;
            r->a[0] = (uint32_t)((int32_t)a3 + (int32_t)(int16_t)(uint16_t)r->d[2]); /* 0x0130FE */
            r->a[2] = a2;
            push_long(m, r, 0x00013108u);              /* 0x013102 */
            sub_0024A4(m, r);
            a2 = r->a[2];
            a3 = r->a[3];
            continue;
        }
        r->d[0] = set_word(r->d[0], d0w & 0x01FFu);    /* 0x0130AE */
        r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);   /* 0x0130B2 */
        r->d[2] = set_word(r->d[2], rd16(m, a2));      /* 0x0130B4 */
        a2 += 2u;
        r->a[0] = (uint32_t)((int32_t)a3 + (int32_t)(int16_t)(uint16_t)r->d[2]); /* 0x0130B6 */
        r->d[1] = rd32(m, a2);                         /* 0x0130BA */
        a2 += 4u;
        r->d[2] = r->d[1] & 0x0FFFFFFFu;               /* 0x0130BC..0x0130BE */
        r->a[1] = r->d[2];                             /* 0x0130C4 */
        r->d[1] = (r->d[1] << 3) | (r->d[1] >> 29);    /* 0x0130C6 */
        r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] & 7u)); /* 0x0130C8 */
        uint16_t idx = (uint16_t)(r->d[1] & 7u);
        r->a[2] = a2;
        r->a[3] = a3;
        push_long(m, r, 0x000130D2u);                  /* 0x0130CC */
        if (idx == 0u) {
            if (Gl_001F7C(m, r) < 0)
                return -1;
        } else if (idx == 2u) {
            if (Gl_00208C(m, r) < 0)
                return -1;
        } else if (idx == 4u) {
            if (Gl_002000(m, r) < 0)
                return -1;
        } else if (idx == 6u) {
            if (Gl_002116(m, r) < 0)
                return -1;
        } else {
            return -1;
        }
        a2 = r->a[2];
        a3 = r->a[3];
    }
}

static int call_13090(const f3mem_t *m, f3regs_t *r, uint32_t a2, uint32_t a3, uint32_t ret)
{
    r->a[2] = a2;
    r->a[3] = a3;
    push_long(m, r, ret);
    return sub_013090(m, r);
}

static int call_2cca(const f3mem_t *m, f3regs_t *r, uint16_t d0, uint32_t d1, uint32_t d2, uint32_t a0, uint32_t ret)
{
    r->d[0] = set_word(r->d[0], d0);
    r->d[1] = d1;
    r->d[2] = d2;
    r->a[0] = a0;
    push_long(m, r, ret);
    return Gl_002CCA(m, r);
}

/* ROM 0x0AFD3C: compute 8.16 scroll/mix vectors for layer pair A from 0x4000CC. */
static void sub_0AFD3C(const f3mem_t *m, f3regs_t *r)
{
    uint8_t val = rd8(m, 0x4000CCu);
    uint16_t masked = (uint16_t)(val & 0xFEu);

    r->d[0] = 0u;                                      /* 0x0AFD3C */
    r->d[1] = 0u;                                      /* 0x0AFD3E */
    if (rd8(m, r->a[5] - 0x5D51u) == 0u) {             /* 0x0AFD40, 0x0AFD44 */
        r->d[1] = (uint32_t)((int32_t)(int16_t)masked * 0x71); /* 0x0AFD48..0x0AFD54 */
        r->d[0] = (uint32_t)((int32_t)(int16_t)val * 0xB7);    /* 0x0AFD58..0x0AFD5E */
    } else {
        /* 0x0AFD68 (no capture reaches it yet, not counted) */
        r->d[1] = (uint32_t)((int32_t)(int16_t)masked * (int16_t)0xFF8F);
        r->d[0] = (uint32_t)((int32_t)(int16_t)val * (int16_t)0xFF49);
    }
    r->d[0] <<= 8;                                     /* 0x0AFD82 */
    r->d[1] <<= 8;                                     /* 0x0AFD84 */
    wr32(m, 0x4000ACu, r->d[0]);                       /* 0x0AFD86 */
    wr32(m, 0x4000A8u, r->d[1]);                       /* 0x0AFD8C */
    r->a[7] += 4u;                                     /* 0x0AFD92 */
}

/* ROM 0x0AFD94: compute 8.16 scroll/mix vectors for layer pair B from 0x4000CE. */
static void sub_0AFD94(const f3mem_t *m, f3regs_t *r)
{
    uint8_t val = rd8(m, 0x4000CEu);
    uint16_t masked = (uint16_t)(val & 0xFEu);

    r->d[0] = 0u;                                      /* 0x0AFD94 */
    r->d[1] = 0u;                                      /* 0x0AFD96 */
    if (rd8(m, r->a[5] - 0x5D51u) == 0u) {             /* 0x0AFD98, 0x0AFD9C */
        r->d[1] = (uint32_t)((int32_t)(int16_t)masked * 0x71); /* 0x0AFDA0..0x0AFDAC */
        r->d[0] = (uint32_t)((int32_t)(int16_t)val * 0xB3);    /* 0x0AFDB0..0x0AFDB6 */
    } else {
        /* 0x0AFDC0 (no capture reaches it yet, not counted) */
        r->d[1] = (uint32_t)((int32_t)(int16_t)masked * (int16_t)0xFF8F);
        r->d[0] = (uint32_t)((int32_t)(int16_t)val * (int16_t)0xFF4D);
    }
    r->d[0] <<= 8;                                     /* 0x0AFDDA */
    r->d[1] <<= 8;                                     /* 0x0AFDDC */
    wr32(m, 0x4000B4u, r->d[0]);                       /* 0x0AFDDE */
    wr32(m, 0x4000B0u, r->d[1]);                       /* 0x0AFDE4 */
    r->a[7] += 4u;                                     /* 0x0AFDEA */
}

static void update_mix(const f3mem_t *m, f3regs_t *r, uint32_t ret1, uint32_t ret2)
{
    uint8_t cc = rd8(m, 0x4000CCu);
    uint8_t ce = rd8(m, 0x4000CEu);

    wr8(m, 0x4000CDu, (uint8_t)(0x80u - (cc >> 1)));
    wr8(m, 0x4000D3u, (uint8_t)(0x80u - (ce >> 1)));
    push_long(m, r, ret1);
    sub_0AFD3C(m, r);
    push_long(m, r, ret2);
    sub_0AFD94(m, r);
}

int Gl_0AC804(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint8_t ce;

    wr32(m, a4 + 4u, 0x000AC830u);                     /* 0x0AC804 */
    if (call_13090(m, r, 0x000B0F72u, 0x00612000u, 0x000AC81Eu) < 0) /* 0x0AC80C..0x0AC818 */
        return -1;
    if (call_13090(m, r, 0x000B0F84u, 0x00610000u, 0x000AC830u) < 0) /* 0x0AC81E..0x0AC82A */
        return -1;

    wr8(m, 0x4000CCu, (uint8_t)(rd8(m, 0x4000CCu) - 1u)); /* 0x0AC830 */
    ce = (uint8_t)(rd8(m, 0x4000CEu) - 1u);            /* 0x0AC836 */
    wr8(m, 0x4000CEu, ce);

    if (ce != 0u) {                                    /* 0x0AC83C */
        /* 0x0AC83E (no capture reaches it yet, not counted) */
        update_mix(m, r, 0x000AC86Au, 0x000AC86Eu);
        if (call_2cca(m, r, 0x2484u, 0x1Eu, 1u, 0x000B1A82u, 0x000AC882u) < 0)
            return -1;
        r->a[7] += 4u;
        return 0;
    }

    wr32(m, a4 + 4u, 0x000AC8BCu);                     /* 0x0AC884 */
    update_mix(m, r, 0x000AC8B8u, 0x000AC8BCu);        /* 0x0AC88C..0x0AC8B8 */

    if (rd32(m, rd32(m, a4 + 0x14u) + 0x68u) <= 0x201u) { /* 0x0AC8BC, 0x0AC8C8 */
        if (call_2cca(m, r, 0x2484u, 0x1Eu, 1u, 0x000B1D6Au, 0x000AC8DEu) < 0) /* 0x0AC8CA..0x0AC8D8 */
            return -1;
        r->a[7] += 4u;                                 /* 0x0AC8DE */
        return 0;
    }

    if (call_13090(m, r, 0x000B12FAu, 0x00612000u, 0x000AC8F2u) < 0) /* 0x0AC8E0..0x0AC8EC */
        return -1;
    if (call_13090(m, r, 0x000B12FAu, 0x00610000u, 0x000AC904u) < 0) /* 0x0AC8F2..0x0AC8FE */
        return -1;
    wr16(m, a4, 0u);                                   /* 0x0AC904 */
    r->a[7] += 4u;                                     /* 0x0AC906 */
    return 0;
}
