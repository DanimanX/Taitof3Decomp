/* ROM 0x0AD0F0: Initialize 7 articulated sub-sprites from 0x0AD308..0x0AD420 and spawn-table 0x0AD444, then tick them, queue via 0x02EB7A/0x02EA7C, and spawn child 0x70 objects via 0x03A3B8. */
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

/* ROM 0x03A3B8: allocate a free 0x180-byte object slot from 0x414208..0x418A08. */
static void sGl_03A3B8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1;
    uint16_t d7w = 0x002Fu;
    uint8_t dir;

    push_long(m, r, r->d[7]);                           /* 0x03A3B8 move.l d7, -(a7) */
    dir = (uint8_t)~rd8(m, a5 + 0x6209u);               /* 0x03A3BA not.b $6209(a5) */
    wr8(m, a5 + 0x6209u, dir);

    if ((dir & 0x80u) == 0u) {
        a1 = 0x00414208u;                               /* 0x03A3C0 */
        for (;;) {
            if (rd16(m, a1) == 0u)
                goto found;
            a1 += 0x0180u;
            d7w = (uint16_t)(d7w - 1u);
            if (d7w == 0xFFFFu)
                goto empty;
        }
    } else {
        a1 = 0x00418A08u;                               /* 0x03A3DE */
        for (;;) {
            a1 -= 0x0180u;
            if (rd16(m, a1) == 0u)
                goto found;
            d7w = (uint16_t)(d7w - 1u);
            if (d7w == 0xFFFFu)
                goto empty;
        }
    }

empty:
    /* 0x03A3D6 / 0x03A3F4 (no capture reaches it yet, not counted) */
    r->d[7] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[1] = 0u;
    r->a[7] += 4u;
    return;

found:
    /* 0x03A3FC..0x03A42C */
    wr16(m, a1, (uint16_t)r->d[3]);
    wr32(m, a1 + 0x04u, rd32(m, 0x0003904Cu + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[3] * 4u));
    wr32(m, a1 + 0x08u, r->d[0]);
    wr32(m, a1 + 0x0Cu, r->d[1]);
    wr32(m, a1 + 0x10u, r->d[2]);
    wr32(m, a1 + 0x40u, r->d[4]);
    wr32(m, a1 + 0x3Cu, 0u);
    wr16(m, a1 + 0x34u, 0u);
    wr16(m, a1 + 0x3Au, 0u);
    wr16(m, a1 + 0x24u, 0x07FFu);
    wr16(m, a1 + 0x26u, 0x07FFu);
    r->a[1] = a1;
    r->d[7] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[7] += 4u;
}

int Gl_0AD0F0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a4 = r->a[4];
    uint32_t a0, a1, a2, a3;
    uint16_t d6w, d7w;
    uint32_t timer;

    /* 0x0AD0F0..0AD106 */
    wr32(m, a4 + 0x04u, 0x000AD176u);
    a0 = 0x000AD444u;
    wr32(m, a4 + 0x18u, rd32(m, a0));
    a0 += 4u;
    wr32(m, a4 + 0x1Cu, a0);
    wr32(m, a4 + 0x20u, 0u);

    /* 0x0AD10E..0AD12C */
    d6w = 0u;
    d7w = 6u;
    a0 = 0x000AD308u;
    a1 = a4 + 0x60u;
    wr32(m, a4 + 0x08u, 0u);
    wr32(m, a4 + 0x0Cu, 0u);
    wr32(m, a4 + 0x10u, 0u);

    /* 0x0AD134..0AD172  initialize 7 sub-records of 0x26 bytes at A4+0x60 */
    for (;;) {
        uint32_t rec = a1 + (uint32_t)(int32_t)(int16_t)d6w;
        a2 = rd32(m, a0);
        a0 += 4u;
        wr32(m, rec + 0x12u, rd32(m, a2)); a2 += 4u;
        wr32(m, rec + 0x00u, rd32(m, a2)); a2 += 4u;
        wr32(m, rec + 0x04u, rd32(m, a2)); a2 += 4u;
        wr32(m, rec + 0x0Au, 0u);
        wr32(m, rec + 0x0Eu, 0u);
        wr32(m, rec + 0x1Eu, 0u);
        wr32(m, rec + 0x22u, 0u);
        wr32(m, rec + 0x16u, rd32(m, a2)); a2 += 4u;
        wr16(m, rec + 0x08u, rd16(m, a2)); a2 += 2u;
        wr32(m, rec + 0x1Au, a2);
        d6w = (uint16_t)(d6w + 0x0026u);
        d7w = (uint16_t)(d7w - 1u);
        if (d7w == 0xFFFFu)
            break;
    }

    r->d[6] = (uint32_t)d6w;
    r->d[7] = (uint32_t)d7w;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[2] = a2;

    /* 0x0AD176..0AD182 */
    timer = rd32(m, rd32(m, a4 + 0x14u) + 0x68u);
    if (timer > 0x0320u) {
        wr16(m, a4, 0u);                                /* 0x0AD304 clr.w (a4) */
        r->a[7] = sp + 4u;
        return 0;
    }

    /* 0x0AD186..0AD1AE */
    if (timer == 0x02E0u) {
        /* 0x0AD194..0AD1AA (no capture reaches it yet, not counted) */
        return -1;
    }

    /* 0x0AD1B0..0AD230  first 3 sub-records via Gl_02EB7A */
    d6w = 0u;
    r->d[6] = 0u;
    d7w = 2u;
    a3 = a4 + 0x60u;
    r->a[3] = a3;
    for (;;) {
        uint32_t rec = a3 + (uint32_t)(int32_t)(int16_t)d6w;
        uint32_t d0 = rd32(m, rec + 0x12u);
        uint32_t d1;
        uint16_t d2w;

        timer = rd32(m, rd32(m, a4 + 0x14u) + 0x68u);
        if (d0 < timer) {
            /* 0x0AD1C6..0AD1DE (no capture reaches it yet, not counted) */
            return -1;
        }

        d2w = 0x0120u;
        if (rd16(m, rec + 0x08u) != 0x0122u)
            d2w = (uint16_t)(d2w + 0x0020u);
        r->d[2] = set_word(r->d[2], d2w);

        d0 = rd32(m, rec + 0x1Eu) + rd32(m, rec + 0x0Au);
        wr32(m, rec + 0x0Au, d0);
        d0 += rd32(m, rec + 0x00u);
        wr32(m, rec + 0x00u, d0);
        d0 = (d0 >> 16) | (d0 << 16);
        r->d[0] = d0;

        d1 = rd32(m, rec + 0x22u) + rd32(m, rec + 0x0Eu);
        wr32(m, rec + 0x0Eu, d1);
        d1 += rd32(m, rec + 0x04u);
        wr32(m, rec + 0x04u, d1);
        d1 = (d1 >> 16) | (d1 << 16);
        r->d[1] = d1;

        r->a[0] = rd32(m, rec + 0x16u);
        r->d[3] = set_word(r->d[3], rd16(m, rec + 0x08u));
        push_long(m, r, 0x000AD22Cu);
        if (Gl_02EB7A(m, r) < 0)
            return -1;

        d6w = (uint16_t)(d6w + 0x0026u);
        r->d[6] = set_word(r->d[6], d6w);
        d7w = (uint16_t)(d7w - 1u);
        r->d[7] = set_word(r->d[7], d7w);
        if (d7w == 0xFFFFu)
            break;
    }

    /* 0x0AD234..0AD2AE  next 4 sub-records via Gl_02EA7C */
    d7w = 3u;
    r->d[7] = 3u;
    for (;;) {
        uint32_t rec = a3 + (uint32_t)(int32_t)(int16_t)d6w;
        uint32_t d0 = rd32(m, rec + 0x12u);
        uint32_t d1;
        uint16_t d2w;

        timer = rd32(m, rd32(m, a4 + 0x14u) + 0x68u);
        if (d0 < timer) {                               /* 0x0AD244..0AD25C */
            a0 = rd32(m, rec + 0x1Au);
            wr32(m, rec + 0x12u, rd32(m, a0)); a0 += 4u;
            wr32(m, rec + 0x1Eu, rd32(m, a0)); a0 += 4u;
            wr32(m, rec + 0x22u, rd32(m, a0)); a0 += 4u;
            wr32(m, rec + 0x16u, rd32(m, a0)); a0 += 4u;
            wr16(m, rec + 0x08u, rd16(m, a0)); a0 += 2u;
            wr32(m, rec + 0x1Au, a0);
            r->a[0] = a0;
        }

        d2w = 0x0120u;
        if (rd16(m, rec + 0x08u) != 0x0122u)
            d2w = (uint16_t)(d2w + 0x0010u);
        r->d[2] = set_word(r->d[2], d2w);

        d0 = rd32(m, rec + 0x1Eu) + rd32(m, rec + 0x0Au);
        wr32(m, rec + 0x0Au, d0);
        d0 += rd32(m, rec + 0x00u);
        wr32(m, rec + 0x00u, d0);
        d0 = (d0 >> 16) | (d0 << 16);
        r->d[0] = d0;

        d1 = rd32(m, rec + 0x22u) + rd32(m, rec + 0x0Eu);
        wr32(m, rec + 0x0Eu, d1);
        d1 += rd32(m, rec + 0x04u);
        wr32(m, rec + 0x04u, d1);
        d1 = (d1 >> 16) | (d1 << 16);
        r->d[1] = d1;

        r->a[0] = rd32(m, rec + 0x16u);
        r->d[3] = set_word(r->d[3], rd16(m, rec + 0x08u));
        push_long(m, r, 0x000AD2AAu);
        if (Gl_02EA7C(m, r) < 0)
            return -1;

        d6w = (uint16_t)(d6w + 0x0026u);
        r->d[6] = set_word(r->d[6], d6w);
        d7w = (uint16_t)(d7w - 1u);
        r->d[7] = set_word(r->d[7], d7w);
        if (d7w == 0xFFFFu)
            break;
    }

    /* 0x0AD2B2..0AD300  spawn entries from 0AD444 table */
    for (;;) {
        uint32_t d0 = rd32(m, a4 + 0x18u);
        uint16_t d5w;
        r->d[0] = d0;
        timer = rd32(m, rd32(m, a4 + 0x14u) + 0x68u);
        if (d0 >= timer)
            break;

        if (rd32(m, a4 + 0x20u) == 0u) {
            push_word(m, r, 0x0042u);
            push_long(m, r, 0x000AD2D0u);
            if (sGl_0B563E(m, r) < 0)
                return -1;
            r->a[7] += 2u;
        }

        r->d[0] = 0x13u;
        r->d[3] = 0x70u;
        a2 = rd32(m, a4 + 0x1Cu);
        r->d[2] = rd32(m, a2);
        a2 += 4u;
        d5w = rd16(m, a2);
        a2 += 2u;
        r->d[5] = set_word(r->d[5], d5w);
        a3 = a4 + 0x60u + (uint32_t)(int32_t)(int16_t)d5w;
        r->a[3] = a3;
        r->d[1] = a3;
        push_long(m, r, 0x000AD2EAu);
        sGl_03A3B8(m, r);

        wr32(m, r->a[1] + 0x14u, rd32(m, a4 + 0x14u));
        wr32(m, r->a[1] + 0x18u, rd32(m, a2)); a2 += 4u;
        wr32(m, r->a[1] + 0x1Cu, rd32(m, a2)); a2 += 4u;
        wr32(m, a4 + 0x18u, rd32(m, a2)); a2 += 4u;
        wr32(m, a4 + 0x1Cu, a2);
        r->a[2] = a2;
    }

    r->a[7] = sp + 4u;                                  /* 0x0AD302 rts */
    return 0;
}
