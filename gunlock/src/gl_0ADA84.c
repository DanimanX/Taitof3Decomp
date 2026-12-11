/* ROM 0x0ADA84: Tick the ending-cutscene exploding ship: damp velocity, queue main/detail sprites via 0x02EA7C/0x02ED76, fade and burst 5 explosion sequences at timer >= 0x32A, clear at > 0x380. */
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
        if (target == 0x000B574Eu) {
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

int Gl_0ADA84(const f3mem_t *m, f3regs_t *r)
{
    static const uint16_t burst_cnt_off[5] = {0x60u, 0x62u, 0x64u, 0x66u, 0x68u};
    static const uint32_t burst_sub_x[5] = {0u, 0x0000C000u, 0xFFFF0000u, 0xFFFF2000u, 0x00008000u};
    static const uint32_t burst_sub_y[5] = {0u, 0xFFFF0000u, 0xFFFF0000u, 0x00020000u, 0x00010000u};
    static const uint32_t burst_snd_ret[5] = {0x000ADBA2u, 0x000ADBFEu, 0x000ADC5Au, 0x000ADCB6u, 0x000ADD12u};
    static const uint32_t burst_tbl[5] = {0x000B007Fu, 0x000B00A4u, 0x000B0043u, 0x000B00EEu, 0x000B0027u};
    static const uint16_t burst_dx[5] = {0u, 0x0018u, 0xFFE0u, 0xFFE4u, 0x0010u};
    static const uint16_t burst_dy[5] = {0u, 0xFFF8u, 0xFFF8u, 0x0010u, 0x0008u};
    static const uint32_t burst_spr[5] = {0x000C4D38u, 0x000C4D8Cu, 0x000C4CCCu, 0x000C4ED6u, 0x000C4CCCu};
    static const uint32_t burst_ret[5] = {0x000ADBE4u, 0x000ADC40u, 0x000ADC9Cu, 0x000ADCF8u, 0x000ADD52u};

    uint32_t sp = r->a[7];
    uint32_t a4 = r->a[4];
    uint32_t parent = rd32(m, a4 + 0x14u);
    uint32_t timer = rd32(m, parent + 0x68u);
    uint32_t d0, d1;

    /* 0x0ADA84..0ADAA2  exit path when timer > 0x380 */
    if (timer > 0x0380u) {
        r->a[2] = 0x000B12FAu;
        r->a[3] = 0x00616000u;
        push_long(m, r, 0x000ADD6Eu);
        if (Gl_013090(m, r) < 0)
            return -1;

        r->d[0] = set_word(r->d[0], 0x4904u);
        r->d[1] = 0x1Eu;
        r->a[0] = 0x000B1A06u;
        push_long(m, r, 0x000ADD80u);
        if (Gl_002C50(m, r) < 0)
            return -1;

        r->d[0] = set_word(r->d[0], 0x5584u);
        r->d[1] = 0x1Eu;
        r->a[0] = 0x000B1A06u;
        push_long(m, r, 0x000ADD92u);
        if (Gl_002C50(m, r) < 0)
            return -1;

        push_word(m, r, 0x0031u);
        push_long(m, r, 0x000ADD9Cu);
        if (Gl_0B57D2(m, r) < 0)
            return -1;
        r->a[7] += 2u;                                  /* 0x0ADD9C addq.l #2, a7 */
        wr16(m, a4, 0u);                                /* 0x0ADD9E clr.w (a4) */
        r->a[7] = sp + 4u;                              /* 0x0ADDA0 rts */
        return 0;
    }

    /* 0x0ADA94..0ADAB4  velocity damping (15/16) and position update */
    d0 = rd32(m, a4 + 0x6Au);
    d1 = d0;
    d0 = (uint32_t)((int32_t)d0 >> 4);
    d1 -= d0;
    wr32(m, a4 + 0x6Au, d1);
    wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + d1);

    d0 = rd32(m, a4 + 0x6Eu);
    d1 = d0;
    d0 = (uint32_t)((int32_t)d0 >> 4);
    d1 -= d0;
    wr32(m, a4 + 0x6Eu, d1);
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + d1);

    /* 0x0ADAB8..0ADACE  main body sprite via 0x02EA7C */
    r->d[0] = set_word(d0, rd16(m, a4 + 0x08u));
    r->d[1] = set_word(d1, rd16(m, a4 + 0x0Cu));
    r->d[2] = set_word(r->d[2], rd16(m, a4 + 0x10u));
    r->d[3] = set_word(r->d[3], 0x0120u);
    r->a[0] = 0x000C64DAu;
    push_long(m, r, 0x000ADAD4u);
    if (Gl_02EA7C(m, r) < 0)
        return -1;

    /* 0x0ADAD4..0ADB32  5 detail sprites via 0x02ED76 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 0x002Cu));
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 0x0018u));
    r->d[2] = set_word(r->d[2], 0x0122u);
    r->d[3] = set_word(r->d[3], 0x0128u);
    r->d[5] = 4u;
    r->a[0] = ((rd8(m, rd32(m, a4 + 0x14u) + 0x6Bu) & 1u) != 0u) ? 0x000C596Eu : 0x000C566Eu;
    push_long(m, r, 0x000ADB06u);
    if (Gl_02ED76(m, r) < 0)
        return -1;

    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + 0x0010u));
    r->d[5] = 2u;
    push_long(m, r, 0x000ADB12u);
    if (Gl_02ED76(m, r) < 0)
        return -1;

    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x0004u));
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + 0x0010u));
    push_long(m, r, 0x000ADB1Eu);
    if (Gl_02ED76(m, r) < 0)
        return -1;

    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x0040u));
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 0x0014u));
    r->d[5] = 0x2Cu;
    push_long(m, r, 0x000ADB2Eu);
    if (Gl_02ED76(m, r) < 0)
        return -1;

    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + 0x0010u));
    push_long(m, r, 0x000ADB38u);
    if (Gl_02ED76(m, r) < 0)
        return -1;

    /* 0x0ADB38  addi.l #$10000, $c(a4) */
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + 0x00010000u);

    /* 0x0ADB40..0ADB4C */
    timer = rd32(m, rd32(m, a4 + 0x14u) + 0x68u);
    if (timer < 0x032Au) {
        r->a[7] = sp + 4u;
        return 0;
    }

    /* 0x0ADB50..0ADB86  3 palette fades via 0x002CCA */
    {
        static const uint16_t pal_dst[3] = {0x2884u, 0x4904u, 0x5584u};
        static const uint32_t pal_ret[3] = {0x000ADB64u, 0x000ADB78u, 0x000ADB8Cu};
        for (unsigned i = 0; i < 3u; ++i) {
            r->d[0] = set_word(r->d[0], pal_dst[i]);
            r->d[1] = 0x1Eu;
            r->d[2] = 4u;
            r->a[0] = 0x000B1D2Cu;
            push_long(m, r, pal_ret[i]);
            if (Gl_002CCA(m, r) < 0)
                return -1;
        }
    }

    /* 0x0ADB8C  move.w #$124, d3 */
    r->d[3] = set_word(r->d[3], 0x0124u);

    /* 0x0ADB90..0ADD5A  5 explosion burst timers */
    for (unsigned i = 0; i < 5u; ++i) {
        uint16_t off = burst_cnt_off[i];
        int16_t cnt = (int16_t)(rd16(m, a4 + off) + 1u);
        wr16(m, a4 + off, (uint16_t)cnt);
        if (cnt < 0)
            continue;
        if (cnt == 0) {
            push_word(m, r, 0x0031u);
            push_long(m, r, burst_snd_ret[i]);
            if (sGl_0B563E(m, r) < 0)
                return -1;
            r->a[7] += 2u;
            wr32(m, a4 + 0x6Au, rd32(m, a4 + 0x6Au) - burst_sub_x[i]);
            wr32(m, a4 + 0x6Eu, rd32(m, a4 + 0x6Eu) - burst_sub_y[i]);
        }
        r->d[6] = set_word(r->d[6], (uint16_t)cnt);
        r->a[0] = burst_tbl[i];
        uint8_t frame = rd8(m, r->a[0] + (uint32_t)(int32_t)cnt);
        r->d[5] = (r->d[5] & 0xFFFFFF00u) | frame;
        if ((int8_t)frame >= 0) {
            r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, a4 + 0x08u) + burst_dx[i]));
            r->d[1] = set_word(r->d[1], (uint16_t)(rd16(m, a4 + 0x0Cu) + burst_dy[i]));
            r->d[2] = set_word(r->d[2], 0x0121u);
            r->a[0] = burst_spr[i];
            push_long(m, r, burst_ret[i]);
            if (Gl_02ED76(m, r) < 0)
                return -1;
        } else {
            wr16(m, a4 + off, 0xFF80u);
        }
    }

    r->a[7] = sp + 4u;                                  /* 0x0ADD5A rts */
    return 0;
}
