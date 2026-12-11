/* ROM 0x0ACF84: Tick the ending-credits sprite-column object, queuing draw callback 0x0AD014, playing alternating sounds 0x19/0x1A, fading palette at frame > 0x2A0, and clearing at > 0x320. */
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
        if (target != 0x000B574Eu)
            return -1; /* no capture reaches other sound handlers yet */
        sGl_0B574E(m, r);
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

int Gl_0ACF84(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a4 = r->a[4];
    uint32_t d0;
    uint32_t timer;

    /* 0x0ACF84..0x0ACF8C */
    r->d[0] = set_word(r->d[0], 0x022Cu);
    r->a[0] = 0x000AD014u;
    push_long(m, r, 0x000ACF92u);
    if (Gl_02941E(m, r) < 0)
        return -1;

    /* 0x0ACF92..0x0ACF9C  d0 = 7 & ([$14, a4], $68) */
    timer = rd32(m, rd32(m, a4 + 0x14u) + 0x68u);
    d0 = 7u & timer;
    r->d[0] = d0;
    if (d0 == 0u) {
        int16_t cnt = (int16_t)(rd16(m, a4 + 0x18u) - 1u); /* 0x0ACF9E subq.w #1, $18(a4) */
        wr16(m, a4 + 0x18u, (uint16_t)cnt);
        if (cnt >= 0) {                                 /* 0x0ACFA2 bmi.b $acfc6 */
            if ((rd8(m, a4 + 0x19u) & 1u) != 0u) {      /* 0x0ACFA4 btst.b #0, $19(a4) */
                push_word(m, r, 0x0019u);               /* 0x0ACFAC */
                push_long(m, r, 0x000ACFB6u);           /* 0x0ACFB0 */
                if (sGl_0B563E(m, r) < 0)
                    return -1;
                r->a[7] += 2u;                          /* 0x0ACFB6 addq.l #2, a7 */
            } else {
                push_word(m, r, 0x001Au);               /* 0x0ACFBA */
                push_long(m, r, 0x000ACFC4u);           /* 0x0ACFBE */
                if (sGl_0B563E(m, r) < 0)
                    return -1;
                r->a[7] += 2u;                          /* 0x0ACFC4 addq.l #2, a7 */
            }
        }
    }

    /* 0x0ACFC6..0x0ACFD4 */
    timer = rd32(m, rd32(m, a4 + 0x14u) + 0x68u);
    if (timer <= 0x02A0u) {
        r->a[7] = sp + 4u;                              /* 0x0ACFD4 rts */
        return 0;
    }

    /* 0x0ACFD6..0x0ACFEC */
    wr32(m, a4 + 0x04u, 0x000ACFDEu);
    r->d[0] = set_word(r->d[0], 0x2684u);
    r->d[1] = 0x1Eu;
    r->d[2] = 2u;
    r->a[0] = 0x000B1D2Cu;
    push_long(m, r, 0x000ACFF2u);
    if (Gl_002CCA(m, r) < 0)
        return -1;

    /* 0x0ACFF2..0x0ACFFA */
    r->d[0] = set_word(r->d[0], 0x022Cu);
    r->a[0] = 0x000AD014u;
    push_long(m, r, 0x000AD000u);
    if (Gl_02941E(m, r) < 0)
        return -1;

    /* 0x0AD000..0x0AD012 */
    timer = rd32(m, rd32(m, a4 + 0x14u) + 0x68u);
    if (timer > 0x0320u)
        wr16(m, a4, 0u);                                /* 0x0AD010 clr.w (a4) */
    r->a[7] = sp + 4u;                                  /* 0x0AD00E / 0x0AD012 rts */
    return 0;
}
