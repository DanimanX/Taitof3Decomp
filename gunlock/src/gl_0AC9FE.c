/* ROM 0x0AC9FE: queue the multi-part scene sprite records and animate countdown timers. */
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
    for (unsigned i = 0u; i < len; ++i) {              /* 0x0B55EA..0x0B5604 */
        wr8(m, r->a[1] + (uint32_t)(int32_t)(int16_t)ring, rd8(m, packet + i));
        ring = (ring + 1u) & 0x03FFu;
    }
    r->d[1] = set_word(r->d[1], ring);
    r->a[7] += 4u;                                     /* 0x0B5608 */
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

    if ((rd8(m, a5 - 0x7F5Cu) & 0x80u) != 0u) {        /* 0x0B563E..0x0B5642 */
        r->a[7] += 4u;
        return 0;
    }
    for (int i = 2; i >= 0; --i)                       /* 0x0B5644 movem.l d0-d2/a0-a2,-(a7) */
        push_long(m, r, r->a[i]);
    for (int i = 2; i >= 0; --i)
        push_long(m, r, r->d[i]);

    sound = (int16_t)rd16(m, r->a[7] + 0x1Cu);         /* 0x0B564E */
    if (rd8(m, a5 + 0x70A0u) == 0u && sound >= 0 &&
        sound <= (int16_t)rd16(m, 0x000B5EB4u)) {
        uint32_t cmd = rd32(m, rd32(m, a5 + 0x709Cu) + 4u * (uint16_t)sound);
        uint16_t vec = rd16(m, 0x000B568Eu + 2u * rd8(m, cmd));
        r->a[1] = 0x00C00000u;                         /* 0x0B565E */
        r->d[1] = set_word(r->d[1], rd16(m, 0x00C00480u) >> 1); /* 0x0B5664..0x0B5668 */
        r->a[0] = cmd + 1u;
        push_long(m, r, 0x000B5682u);                  /* 0x0B567E */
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
        wr16(m, 0x00C00480u, (uint16_t)(r->d[1] * 2u)); /* 0x0B5682..0x0B5684 */
    }

    for (unsigned i = 0u; i < 3u; ++i)                 /* 0x0B5688 */
        r->d[i] = rd32(m, r->a[7] + 4u * i);
    for (unsigned i = 0u; i < 3u; ++i)
        r->a[i] = rd32(m, r->a[7] + 12u + 4u * i);
    r->a[7] += 28u;                                    /* 0x0B568C */
    return 0;
}

static int call_2ea7c(const f3mem_t *m, f3regs_t *r, uint32_t a0, uint32_t ret)
{
    r->a[0] = a0;
    push_long(m, r, ret);
    return Gl_02EA7C(m, r);
}

static int call_2ed76(const f3mem_t *m, f3regs_t *r, uint32_t a0, uint32_t d5, uint32_t ret)
{
    r->a[0] = a0;
    r->d[5] = d5;
    push_long(m, r, ret);
    return Gl_02ED76(m, r);
}

static int call_2ec78(const f3mem_t *m, f3regs_t *r, uint16_t d0, uint16_t d2, uint32_t d5, uint32_t ret)
{
    r->d[0] = set_word(r->d[0], d0);
    r->d[2] = set_word(r->d[2], d2);
    r->d[5] = d5;
    push_long(m, r, ret);
    return Gl_02EC78(m, r);
}

int Gl_0AC9FE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t v60;

    r->d[0] = 0u;                                      /* 0x0AC9FE */
    r->d[1] = 0u;                                      /* 0x0ACA00 */
    r->d[2] = set_word(r->d[2], 0x0114u);              /* 0x0ACA02 */
    r->d[3] = set_word(r->d[3], 0x01C0u);              /* 0x0ACA06 */

    if (call_2ea7c(m, r, 0x000C6580u, 0x000ACA16u) < 0) /* 0x0ACA0A..0x0ACA10 */
        return -1;
    if (call_2ea7c(m, r, 0x000C65C2u, 0x000ACA22u) < 0) /* 0x0ACA16..0x0ACA1C */
        return -1;
    if (call_2ed76(m, r, 0x000C6574u, 0u, 0x000ACA30u) < 0) /* 0x0ACA22..0x0ACA2A */
        return -1;
    if (call_2ed76(m, r, 0x000C6586u, 0u, 0x000ACA3Eu) < 0) /* 0x0ACA30..0x0ACA38 */
        return -1;
    r->d[2] = set_word(r->d[2], (uint16_t)(r->d[2] + 2u)); /* 0x0ACA3E */
    if (call_2ea7c(m, r, 0x000C6568u, 0x000ACA4Cu) < 0) /* 0x0ACA40..0x0ACA46 */
        return -1;

    v60 = rd16(m, a4 + 0x60u);                         /* 0x0ACA4C */
    r->d[0] = set_word(r->d[0], v60);
    if (v60 != 0u) {                                   /* 0x0ACA50 */
        if ((rd8(m, rd32(m, a4 + 0x14u) + 0x6Bu) & 1u) != 0u) { /* 0x0ACA52..0x0ACA5C */
            wr16(m, a4 + 0x60u, (uint16_t)(v60 - 1u)); /* 0x0ACA60 */
            wr16(m, a4 + 0x62u, (uint16_t)(rd16(m, a4 + 0x62u) + 1u)); /* 0x0ACA64 */
        }
    } else {
        if ((rd8(m, rd32(m, a4 + 0x14u) + 0x6Bu) & 1u) != 0u) { /* 0x0ACA6C..0x0ACA76 */
            push_word(m, r, 0x001Bu);                  /* 0x0ACA78 */
            push_long(m, r, 0x000ACA82u);              /* 0x0ACA7C */
            if (sub_0B563E(m, r) < 0)
                return -1;
            r->a[7] += 2u;                             /* 0x0ACA82 */
        }
        r->d[2] = set_word(r->d[2], 0x0112u);          /* 0x0ACA84 */
        if (call_2ea7c(m, r, 0x000C656Eu, 0x000ACA94u) < 0) /* 0x0ACA88..0x0ACA8E */
            return -1;
        r->a[0] = 0x000C6592u;                         /* 0x0ACA94 */

        const uint32_t rets[4] = {0x000ACAA8u, 0x000ACAB6u, 0x000ACAC4u, 0x000ACAD2u};
        for (uint32_t i = 0u; i < 4u; ++i) {           /* 0x0ACA9A..0x0ACACC */
            uint16_t v = (uint16_t)(rd16(m, a4 + 0x64u + i * 2u) - 1u);
            wr16(m, a4 + 0x64u + i * 2u, v);
            if ((int16_t)v < 0) {
                r->d[5] = i;
                push_long(m, r, rets[i]);
                if (Gl_02ED76(m, r) < 0)
                    return -1;
            }
        }

        r->a[0] = 0x000C65B0u;                         /* 0x0ACAD2 */
        r->d[1] = 0x10u;                               /* 0x0ACAD8 */
        if (call_2ec78(m, r, (uint16_t)r->d[0], 0x0113u, 2u, 0x000ACAE6u) < 0) /* 0x0ACADA..0x0ACAE0 */
            return -1;
        if (call_2ec78(m, r, (uint16_t)r->d[0], 0x0112u, 3u, 0x000ACAF2u) < 0) /* 0x0ACAE6..0x0ACAEC */
            return -1;
    }

    r->a[0] = 0x000C65B0u;                             /* 0x0ACAF2 */
    r->d[1] = 0x10u;                                   /* 0x0ACAF8 */
    if (call_2ec78(m, r, rd16(m, a4 + 0x60u), 0x0111u, 1u, 0x000ACB0Au) < 0) /* 0x0ACAFA..0x0ACB04 */
        return -1;
    if (call_2ec78(m, r, rd16(m, a4 + 0x62u), 0x0110u, 0u, 0x000ACB1Au) < 0) /* 0x0ACB0A..0x0ACB14 */
        return -1;

    r->d[0] = 0u;                                      /* 0x0ACB1A */
    r->d[1] = 0x10u;                                   /* 0x0ACB1C */
    r->d[2] = set_word(r->d[2], 0x0114u);              /* 0x0ACB1E */
    r->d[3] = set_word(r->d[3], 0x01C8u);              /* 0x0ACB22 */
    if (call_2ed76(m, r, 0x000C6826u, 3u, 0x000ACB34u) < 0) /* 0x0ACB26..0x0ACB2E */
        return -1;

    r->a[7] += 4u;                                     /* 0x0ACB34 */
    return 0;
}
