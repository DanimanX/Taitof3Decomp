/* ROM 0x0ADE68: Set up ending tilemap/scroll state and tick blend ramp 0x4000CC/CD, scroll offset via 0x0AFD3C, palette fade, and stage transitions at timer > 0x540 / 0x590. */
#include "gl_auto.h"

/* ROM 0x0B55EA: copy one length-prefixed packet into the sound ring. */
static uint16_t sGl_0B55EA(const f3mem_t *m, f3regs_t *r, uint32_t fifo, uint16_t ring)
{
    uint32_t a1 = r->a[1];
    uint16_t len = (uint16_t)rd8(m, fifo);
    uint16_t d0w;
    uint32_t a2 = fifo + 1u;

    wr8(m, a1 + (uint32_t)(int32_t)(int16_t)ring, (uint8_t)len);
    d0w = (uint16_t)(len - 1u);
    for (;;) {
        ring = (uint16_t)(ring + 1u) & 0x03FFu;
        d0w = (uint16_t)(d0w - 1u);
        if (d0w == 0xFFFFu)
            break;
        wr8(m, a1 + (uint32_t)(int32_t)(int16_t)ring, rd8(m, a2));
        a2 += 1u;
    }
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], ring);
    r->a[2] = a2;
    r->a[7] += 4u;                                      /* 0x0B5608 rts */
    return ring;
}

/* ROM 0x0B574E: send a sound command and update its channel cache. */
static void sGl_0B574E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint16_t index = (uint16_t)((rd8(m, a0) - 1u) * 8u);
    index = (index & 0xFF00u) | (uint8_t)(index + rd8(m, a0 + 2u));
    uint32_t cache = r->a[5] + 0x7075u + (uint32_t)(int32_t)(int16_t)index;
    push_long(m, r, cache);
    uint8_t old = rd8(m, cache);
    uint32_t fifo = r->a[5] + 0x7122u;
    uint16_t ring = (uint16_t)r->d[1];
    const uint16_t headers[3] = {0x058Fu, 0x068Du, 0x068Eu};
    const uint32_t returns[3] = {0x000B577Eu, 0x000B5798u, 0x000B57B2u};
    const uint8_t fields[3][4] = {
        {rd8(m, a0), rd8(m, a0 + 2u), old, 0u},
        {rd8(m, a0), rd8(m, a0 + 2u), rd8(m, a0 + 3u), rd8(m, a0 + 4u)},
        {rd8(m, a0), rd8(m, a0 + 2u), rd8(m, a0 + 5u), rd8(m, a0 + 1u)}
    };
    for (unsigned p = (old == 0u) ? 1u : 0u; p < 3u; ++p) {
        unsigned len = headers[p] >> 8;
        wr16(m, fifo, headers[p]);
        for (unsigned i = 0; i < len - 2u; ++i)
            wr8(m, fifo + 2u + i, fields[p][i]);
        push_long(m, r, returns[p]);
        ring = sGl_0B55EA(m, r, fifo, ring);
    }
    wr8(m, rd32(m, r->a[7]), rd8(m, a0 + 5u));
    r->a[7] += 8u;                                      /* 0x0B57B8 rts */
}

/* ROM 0x0B563E: dispatch a sound request (word arg at SP+4). */
static int sGl_0B563E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    if ((rd8(m, a5 - 0x7F5Cu) & 0x80u) != 0u) {
        r->a[7] += 4u;                                  /* 0x0B563C rts */
        return 0;
    }
    push_long(m, r, r->a[2]);                           /* 0x0B5644 movem.l d0-d2/a0-a2,-(a7) */
    push_long(m, r, r->a[1]);
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);

    int16_t sound = (int16_t)rd16(m, r->a[7] + 0x1Cu);
    if (rd8(m, a5 + 0x70A0u) == 0u && sound >= 0 &&
        sound <= (int16_t)rd16(m, 0x000B5EB4u)) {
        r->a[1] = 0x00C00000u;
        r->d[1] = set_word(r->d[1], rd16(m, 0x00C00480u) >> 1);
        uint32_t a0 = rd32(m, rd32(m, a5 + 0x709Cu) + 4u * (uint16_t)sound);
        uint32_t target = 0x000B568Eu + (uint32_t)(int16_t)rd16(m, 0x000B568Eu + 2u * rd8(m, a0));
        r->a[0] = a0 + 1u;
        push_long(m, r, 0x000B5682u);
        if (target == 0x000B5698u) {
            if (Gl_0B5698(m, r) < 0)
                return -1;
        } else if (target == 0x000B574Eu) {
            sGl_0B574E(m, r);
        } else {
            return -1; /* no capture reaches other sound handlers yet */
        }
        wr16(m, 0x00C00480u, (uint16_t)(r->d[1] * 2u));
    }

    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[1] = rd32(m, r->a[7] + 16u);
    r->a[2] = rd32(m, r->a[7] + 20u);
    r->a[7] += 28u;                                     /* 0x0B568C rts */
    return 0;
}

/* ROM 0x0AFD3C: compute scroll offsets 0x4000AC/A8 from blend value 0x4000CC. */
static void sGl_0AFD3C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = 0u;
    uint32_t d1 = 0u;
    uint8_t cc = rd8(m, 0x004000CCu);

    if (rd8(m, r->a[5] - 0x5D51u) == 0u) {
        /* 0x0AFD48..0AFD62 (no capture reaches it yet, not counted) */
        int16_t w1 = (int16_t)(uint8_t)(0xFEu & cc);
        int16_t w0 = (int16_t)cc;
        d1 = (uint32_t)((int32_t)w1 * 0x0071);
        d0 = (uint32_t)((int32_t)w0 * 0x00B7);
    } else {
        int16_t w1 = (int16_t)(uint8_t)(0xFEu & cc);
        int16_t w0 = (int16_t)cc;
        d1 = (uint32_t)((int32_t)w1 * (int16_t)0xFF8Fu);
        d0 = (uint32_t)((int32_t)w0 * (int16_t)0xFF49u);
    }
    d0 <<= 8;
    d1 <<= 8;
    wr32(m, 0x004000ACu, d0);
    wr32(m, 0x004000A8u, d1);
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[7] += 4u;                                      /* 0x0AFD92 rts */
}

int Gl_0ADE68(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a4 = r->a[4];
    uint32_t timer;
    uint8_t d0b, d1b;

    /* 0x0ADE68..0ADEA2 */
    wr32(m, a4 + 0x04u, 0x000ADEA8u);
    wr32(m, 0x004000ACu, 0xFFF80000u);
    wr32(m, 0x004000A8u, 0x00080000u);

    r->a[2] = 0x000B12FAu;
    r->a[3] = 0x00610000u;
    push_long(m, r, 0x000ADE96u);
    if (Gl_013090(m, r) < 0)
        return -1;

    r->a[2] = 0x000B0FD6u;
    r->a[3] = 0x00610000u;
    push_long(m, r, 0x000ADEA8u);
    if (Gl_013090(m, r) < 0)
        return -1;

    /* 0x0ADEA8..0ADEC6 */
    timer = rd32(m, rd32(m, a4 + 0x14u) + 0x68u);
    if (timer >= 0x03B0u) {
        uint8_t cc = (uint8_t)(rd8(m, 0x004000CCu) + 1u);
        wr8(m, 0x004000CCu, cc);
        if (cc >= 0xF0u)
            wr8(m, 0x004000CCu, 0xF0u);
    }

    /* 0x0ADECE..0ADEDC */
    r->d[0] = set_word(r->d[0], 0x2604u);
    r->d[1] = 0x1Eu;
    r->d[2] = 2u;
    r->a[0] = 0x000B1D2Cu;
    push_long(m, r, 0x000ADEE2u);
    if (Gl_002CCA(m, r) < 0)
        return -1;

    /* 0x0ADEE2..0ADEF0 */
    d0b = (uint8_t)(rd8(m, 0x004000CCu) >> 1);
    d1b = (uint8_t)(0x80u - d0b);
    wr8(m, 0x004000CDu, d1b);

    /* 0x0ADEF6..0ADF04 */
    push_long(m, r, 0x000ADEFAu);
    sGl_0AFD3C(m, r);
    wr32(m, 0x004000ACu, rd32(m, 0x004000ACu) + 0xFFF80000u);
    wr32(m, 0x004000A8u, rd32(m, 0x004000A8u) + 0x00080000u);

    /* 0x0ADF0E..0ADF1C */
    timer = rd32(m, rd32(m, a4 + 0x14u) + 0x68u);
    if (timer <= 0x0540u) {
        r->a[7] = sp + 4u;
        return 0;
    }

    /* 0x0ADF1E..0ADF52 */
    wr32(m, a4 + 0x04u, 0x000ADF44u);
    push_word(m, r, 0x0042u);
    push_long(m, r, 0x000ADF30u);
    if (sGl_0B563E(m, r) < 0)
        return -1;
    r->a[7] += 2u;

    r->a[2] = 0x000B12FAu;
    r->a[3] = 0x00612000u;
    push_long(m, r, 0x000ADF44u);
    if (Gl_013090(m, r) < 0)
        return -1;

    r->d[0] = set_word(r->d[0], 0x2604u);
    r->d[1] = 0x1Eu;
    r->d[2] = 4u;
    r->a[0] = 0x000B1D6Au;
    push_long(m, r, 0x000ADF58u);
    if (Gl_002CCA(m, r) < 0)
        return -1;

    /* 0x0ADF58..0ADF66 */
    timer = rd32(m, rd32(m, a4 + 0x14u) + 0x68u);
    if (timer <= 0x0590u) {
        r->a[7] = sp + 4u;
        return 0;
    }

    /* 0x0ADF68..0ADF88 */
    r->a[2] = 0x000B12FAu;
    r->a[3] = 0x00610000u;
    push_long(m, r, 0x000ADF7Au);
    if (Gl_013090(m, r) < 0)
        return -1;

    push_word(m, r, 0x0042u);
    push_long(m, r, 0x000ADF84u);
    if (Gl_0B57D2(m, r) < 0)
        return -1;
    r->a[7] += 2u;
    wr16(m, a4, 0u);
    r->a[7] = sp + 4u;
    return 0;
}
