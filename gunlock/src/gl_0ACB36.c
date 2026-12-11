/* ROM 0x0ACB36: initialize scene 4 layers, queue starfield/text sprites, and fade mix C. */
#include "gl_auto.h"

/* ROM 0x0B55EA: expand the sprite command list at A5+0x7122 into the DPRAM ring. */
static void s0B55EA(const f3mem_t *m, f3regs_t *r, uint16_t header, const uint8_t *payload, uint32_t ret)
{
    uint32_t packet = r->a[5] + 0x7122u;
    unsigned len = header >> 8;
    uint16_t ring = (uint16_t)r->d[1];

    wr16(m, packet, header);
    for (unsigned i = 2u; i < len; ++i)
        wr8(m, packet + i, payload[i - 2u]);
    push_long(m, r, ret);
    for (unsigned i = 0u; i < len; ++i) {
        wr8(m, r->a[1] + (uint32_t)(int32_t)(int16_t)ring, rd8(m, packet + i));
        ring = (ring + 1u) & 0x03FFu;
    }
    r->d[1] = set_word(r->d[1], ring);
    r->a[7] += 4u;
}

/* ROM 0x0B574E: start a sound on the descriptor's channel. */
static void s0B574E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint8_t ch = rd8(m, a0);
    uint8_t slot = rd8(m, a0 + 2u);
    uint16_t idx = (uint16_t)((ch - 1u) * 8u);
    idx = (idx & 0xFF00u) | (uint8_t)(idx + slot);
    uint32_t cache = r->a[5] + 0x7075u + (uint32_t)(int32_t)(int16_t)idx;
    push_long(m, r, cache);
    uint8_t old = rd8(m, cache);
    if (old != 0u) {
        const uint8_t stop[3] = {ch, slot, old};
        s0B55EA(m, r, 0x058Fu, stop, 0x000B577Eu);
    }
    const uint8_t start[4] = {ch, slot, rd8(m, a0 + 3u), rd8(m, a0 + 4u)};
    s0B55EA(m, r, 0x068Du, start, 0x000B5798u);
    uint8_t level = rd8(m, a0 + 5u);
    const uint8_t vol[4] = {ch, slot, level, rd8(m, a0 + 1u)};
    s0B55EA(m, r, 0x068Eu, vol, 0x000B57B2u);
    wr8(m, rd32(m, r->a[7]), level);
    r->a[7] += 8u;
}

/* ROM 0x0B563E: dispatch sound command index (word at SP+4). */
static int sub_0B563E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int16_t sound;

    if ((rd8(m, a5 - 0x7F5Cu) & 0x80u) != 0u) {
        r->a[7] += 4u;
        return 0;
    }
    for (int i = 2; i >= 0; --i)
        push_long(m, r, r->a[i]);
    for (int i = 2; i >= 0; --i)
        push_long(m, r, r->d[i]);

    sound = (int16_t)rd16(m, r->a[7] + 0x1Cu);
    if (rd8(m, a5 + 0x70A0u) == 0u && sound >= 0 &&
        sound <= (int16_t)rd16(m, 0x000B5EB4u)) {
        uint32_t cmd = rd32(m, rd32(m, a5 + 0x709Cu) + 4u * (uint16_t)sound);
        uint16_t vec = rd16(m, 0x000B568Eu + 2u * rd8(m, cmd));
        r->a[1] = 0x00C00000u;
        r->d[1] = set_word(r->d[1], rd16(m, 0x00C00480u) >> 1);
        r->a[0] = cmd + 1u;
        push_long(m, r, 0x000B5682u);
        if (vec == 0x000Au) {
            if (Gl_0B5698(m, r) < 0)
                return -1;
        } else if (vec == 0x00C0u) {
            s0B574E(m, r);
        } else if (vec == 0x0142u) {
            r->a[7] += 4u;
        } else {
            return -1;
        }
        wr16(m, 0x00C00480u, (uint16_t)(r->d[1] * 2u));
    }

    for (unsigned i = 0u; i < 3u; ++i)
        r->d[i] = rd32(m, r->a[7] + 4u * i);
    for (unsigned i = 0u; i < 3u; ++i)
        r->a[i] = rd32(m, r->a[7] + 12u + 4u * i);
    r->a[7] += 28u;
    return 0;
}

/* ROM 0x0AFE44: compute 8.16 scroll/mix vectors for layer pair C from 0x4000D2. */
static void sub_0AFE44(const f3mem_t *m, f3regs_t *r)
{
    uint8_t val = rd8(m, 0x4000D2u);
    uint16_t masked = (uint16_t)(val & 0xFEu);

    r->d[0] = 0u;                                      /* 0x0AFE44 */
    r->d[1] = 0u;                                      /* 0x0AFE46 */
    if (rd8(m, r->a[5] - 0x5D51u) == 0u) {             /* 0x0AFE48, 0x0AFE4C */
        r->d[1] = (uint32_t)((int32_t)(int16_t)masked * 0x71); /* 0x0AFE50..0x0AFE5C */
        r->d[0] = (uint32_t)((int32_t)(int16_t)val * 0xAB);    /* 0x0AFE60..0x0AFE66 */
    } else {
        /* 0x0AFE70 (no capture reaches it yet, not counted) */
        r->d[1] = (uint32_t)((int32_t)(int16_t)masked * (int16_t)0xFF8F);
        r->d[0] = (uint32_t)((int32_t)(int16_t)val * (int16_t)0xFF55);
    }
    r->d[0] <<= 8;                                     /* 0x0AFE8A */
    r->d[1] <<= 8;                                     /* 0x0AFE8C */
    wr32(m, 0x4000C4u, r->d[0]);                       /* 0x0AFE8E */
    wr32(m, 0x4000C0u, r->d[1]);                       /* 0x0AFE94 */
    r->a[7] += 4u;                                     /* 0x0AFE9A */
}

static int call_2c50(const f3mem_t *m, f3regs_t *r, uint16_t d0, uint32_t d1, uint32_t a0, uint32_t ret)
{
    r->d[0] = set_word(r->d[0], d0);
    r->d[1] = d1;
    r->a[0] = a0;
    push_long(m, r, ret);
    return Gl_002C50(m, r);
}

static int call_2ecce(const f3mem_t *m, f3regs_t *r, uint32_t a0, uint32_t ret)
{
    r->a[0] = a0;
    push_long(m, r, ret);
    return Gl_02ECCE(m, r);
}

static int draw_record_strip(const f3mem_t *m, f3regs_t *r, uint16_t d2_start, uint32_t base)
{
    r->d[2] = set_word(r->d[2], d2_start);
    r->d[3] = set_word(r->d[3], 0x0172u);
    r->d[5] = 0u;
    r->a[0] = 0x000C662Eu;
    r->a[3] = base + rd32(m, r->a[4] + 0x60u);
    r->d[6] = 7u;
    for (;;) {
        uint16_t flag = rd16(m, r->a[3]);
        r->a[3] += 2u;
        r->d[7] = set_word(r->d[7], flag);
        if (flag != 0u)
            break;
        r->d[4] = set_word(r->d[4], rd16(m, r->a[3]));
        r->a[3] += 2u;
        r->d[5] = set_word(r->d[5], rd16(m, r->a[3]));
        r->a[3] += 2u;
        r->d[0] = set_word(r->d[0], rd16(m, r->a[3]));
        r->a[3] += 2u;
        r->d[1] = set_word(r->d[1], rd16(m, r->a[3]));
        r->a[3] += 2u;
        push_long(m, r, base == 0x000AA576u ? 0x000ACCFAu : 0x000ACD3Au);
        if (Gl_02EDCC(m, r) < 0)
            return -1;
        r->d[0] = set_word(r->d[0], rd16(m, r->a[3]));
        r->a[3] += 2u;
        r->d[1] = set_word(r->d[1], rd16(m, r->a[3]));
        r->a[3] += 2u;
        push_long(m, r, base == 0x000AA576u ? 0x000ACD04u : 0x000ACD44u);
        if (Gl_02EDCC(m, r) < 0)
            return -1;
        r->d[2] = set_word(r->d[2], (uint16_t)(r->d[2] - 1u));
        r->d[3] = set_word(r->d[3], (uint16_t)(r->d[3] - 2u));
        uint16_t cnt = (uint16_t)(r->d[6] - 1u);
        r->d[6] = set_word(r->d[6], cnt);
        if (cnt == 0xFFFFu)
            break;
    }
    return 0;
}

int Gl_0ACB36(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint8_t d2b;

    wr32(m, a4 + 4u, 0x000ACC30u);                     /* 0x0ACB36 */
    wr32(m, a4 + 0x60u, 0u);                           /* 0x0ACB3E */
    wr16(m, a4 + 0x64u, 0x0100u);                      /* 0x0ACB46 */

    r->a[2] = 0x000B101Cu;                             /* 0x0ACB4C */
    r->a[3] = 0x00616000u;                             /* 0x0ACB52 */
    push_long(m, r, 0x000ACB5Eu);                      /* 0x0ACB58 */
    if (Gl_013090(m, r) < 0)
        return -1;

    wr8(m, 0x4000D2u, 0x80u);                          /* 0x0ACB5E */
    wr8(m, 0x4000CFu, 0u);                             /* 0x0ACB66 */
    wr32(m, 0x4000C4u, 0u);                            /* 0x0ACB6E */
    wr32(m, 0x4000C0u, 0u);                            /* 0x0ACB74 */
    d2b = rd8(m, 0x4000D2u);                           /* 0x0ACB7A */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (d2b >> 1);    /* 0x0ACB80 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)(0x80u - (d2b >> 1)); /* 0x0ACB82..0x0ACB86 */
    wr8(m, 0x4000CFu, (uint8_t)r->d[1]);               /* 0x0ACB88 */

    static const struct { uint16_t d0; uint32_t a0; uint32_t ret; } stripes[8] = {
        {0x5904u, 0x000B17D8u, 0x000ACBA0u},
        {0x5984u, 0x000B1816u, 0x000ACBB2u},
        {0x5A04u, 0x000B1854u, 0x000ACBC4u},
        {0x5A84u, 0x000B1892u, 0x000ACBD6u},
        {0x5B04u, 0x000B18D0u, 0x000ACBE8u},
        {0x5B84u, 0x000B190Eu, 0x000ACBFAu},
        {0x5C04u, 0x000B194Cu, 0x000ACC0Cu},
        {0x5C84u, 0x000B198Au, 0x000ACC1Eu},
    };
    for (unsigned i = 0u; i < 8u; ++i) {               /* 0x0ACB8E..0x0ACC18 */
        if (call_2c50(m, r, stripes[i].d0, 0x1Eu, stripes[i].a0, stripes[i].ret) < 0)
            return -1;
    }

    wr16(m, a4 + 0x10u, 0x0130u);                      /* 0x0ACC1E */
    push_word(m, r, 0x0038u);                          /* 0x0ACC24 */
    push_long(m, r, 0x000ACC2Eu);                      /* 0x0ACC28 */
    if (sub_0B563E(m, r) < 0)
        return -1;
    r->a[7] += 2u;                                     /* 0x0ACC2E */

    if (rd32(m, rd32(m, a4 + 0x14u) + 0x68u) <= 0x280u) { /* 0x0ACC30..0x0ACC3C */
        r->d[4] = set_word(r->d[4], (uint16_t)(0xFFu & rd8(m, a4 + 0x64u))); /* 0x0ACC40..0x0ACC44 */
        if ((r->d[4] & 0xFFu) != 0u) {                 /* 0x0ACC48 */
            uint16_t step;
            r->d[0] = 4u;                              /* 0x0ACC52 */
            r->d[1] = 0u;                              /* 0x0ACC54 */
            r->d[2] = set_word(r->d[2], rd16(m, a4 + 0x10u)); /* 0x0ACC56 */
            wr16(m, a4 + 0x10u, (uint16_t)(r->d[2] + 6u));    /* 0x0ACC5A */
            r->d[3] = set_word(r->d[3], 0x0120u);      /* 0x0ACC5E */
            r->d[5] = 1u;                              /* 0x0ACC62 */
            if (call_2ecce(m, r, 0x000C6472u, 0x000ACC6Au) < 0) /* 0x0ACC4C..0x0ACC64 */
                return -1;
            r->d[2] = set_word(r->d[2], (uint16_t)(r->d[2] + 1u)); /* 0x0ACC6A */
            r->d[5] = ((rd8(m, rd32(m, a4 + 0x14u) + 0x6Bu) & 1u) != 0u) ? 1u : 0u; /* 0x0ACC6C..0x0ACC7A */
            if (call_2ecce(m, r, 0x000C64BCu, 0x000ACC88u) < 0) /* 0x0ACC7C..0x0ACC82 */
                return -1;
            if (call_2ecce(m, r, 0x000C64D0u, 0x000ACC94u) < 0) /* 0x0ACC88..0x0ACC8E */
                return -1;
            r->d[2] = set_word(r->d[2], (uint16_t)(r->d[2] - 2u)); /* 0x0ACC94 */
            r->d[5] = 3u;                              /* 0x0ACC96 */
            if (call_2ecce(m, r, 0x000C647Cu, 0x000ACCA4u) < 0) /* 0x0ACC98..0x0ACC9E */
                return -1;
            if (call_2ecce(m, r, 0x000C648Eu, 0x000ACCB0u) < 0) /* 0x0ACCA4..0x0ACCAA */
                return -1;
            step = (uint16_t)(((uint16_t)(0xFF00u - rd16(m, a4 + 0x64u)) >> 5) + 1u); /* 0x0ACCB0..0x0ACCBA */
            r->d[0] = set_word(r->d[0], step);
            wr16(m, a4 + 0x64u, (uint16_t)(rd16(m, a4 + 0x64u) + step)); /* 0x0ACCBC */
        }

        if (rd32(m, a4 + 0x60u) < 0x41Au) {            /* 0x0ACCC0..0x0ACCC8 */
            if (draw_record_strip(m, r, 0x0200u, 0x000AA576u) < 0) /* 0x0ACCCC..0x0ACD08 */
                return -1;
            if (draw_record_strip(m, r, 0x0300u, 0x000AA99Eu) < 0) /* 0x0ACD0C..0x0ACD48 */
                return -1;
            wr32(m, a4 + 0x60u, rd32(m, a4 + 0x60u) + 0xEu); /* 0x0ACD4C */
        }

        d2b = rd8(m, 0x4000D2u);                       /* 0x0ACD54 */
        if (d2b != 0u) {                               /* 0x0ACD5A */
            d2b = (uint8_t)(d2b - 1u);                 /* 0x0ACD5C */
            wr8(m, 0x4000D2u, d2b);
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | (d2b >> 1); /* 0x0ACD62..0x0ACD68 */
            r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)(0x80u - (d2b >> 1)); /* 0x0ACD6A..0x0ACD6E */
            wr8(m, 0x4000CFu, (uint8_t)r->d[1]);       /* 0x0ACD70 */
            push_long(m, r, 0x000ACD7Au);              /* 0x0ACD76 */
            sub_0AFE44(m, r);
            r->a[7] += 4u;                             /* 0x0ACD7A */
            return 0;
        }
    }

    push_word(m, r, 0x0038u);                          /* 0x0ACD7C */
    push_long(m, r, 0x000ACD86u);                      /* 0x0ACD80 */
    if (Gl_0B57D2(m, r) < 0)
        return -1;
    r->a[7] += 2u;                                     /* 0x0ACD86 */
    wr16(m, a4, 0u);                                   /* 0x0ACD88 */
    r->a[7] += 4u;                                     /* 0x0ACD8A */
    return 0;
}
