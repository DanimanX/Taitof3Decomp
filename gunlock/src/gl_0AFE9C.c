/* ROM 0x0AFE9C: Initialize projectile/spark script from table 0x0AFF44 by +0x10(A4), play sound 0x31/0x32/0x33, and tail-call Gl_0AFFB4. */
#include "gl_auto.h"

/* ROM 0x0B55EA: copy one length-prefixed packet into the sound ring. */
static uint16_t sGl_0B55EA(const f3mem_t *m, f3regs_t *r, uint32_t fifo, uint16_t ring)
{
    uint32_t a1 = r->a[1];
    uint16_t len = (uint16_t)rd8(m, fifo);
    uint16_t d0w;
    uint32_t a2 = fifo + 1u;

    wr8(m, a1 + (uint32_t)(int32_t)(int16_t)ring, (uint8_t)len); /* 0x0B55F2 move.b d0, (a1, d1.w) */
    d0w = (uint16_t)(len - 1u);                     /* 0x0B55F6 subq.w #1, d0 */
    for (;;) {
        ring = (uint16_t)(ring + 1u) & 0x03FFu;     /* 0x0B55FE..0x0B5600 addq.w #1, d1 ; andi.w #$3ff, d1 */
        d0w = (uint16_t)(d0w - 1u);                 /* 0x0B5604 dbra d0, $b55fa */
        if (d0w == 0xFFFFu)
            break;
        wr8(m, a1 + (uint32_t)(int32_t)(int16_t)ring, rd8(m, a2)); /* 0x0B55FA move.b (a2)+, (a1, d1.w) */
        a2 += 1u;
    }
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], ring);
    r->a[2] = a2;
    r->a[7] += 4u;                                  /* 0x0B5608 rts */
    return ring;
}

/* ROM 0x0B574E: send a sound command and update its channel cache. */
static void sGl_0B574E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint16_t index = (uint16_t)((rd8(m, a0) - 1u) * 8u);
    uint32_t cache;
    uint8_t old;
    uint32_t fifo = r->a[5] + 0x7122u;
    uint16_t ring = (uint16_t)r->d[1];
    const uint16_t headers[3] = {0x058Fu, 0x068Du, 0x068Eu};
    const uint32_t returns[3] = {0x000B577Eu, 0x000B5798u, 0x000B57B2u};

    index = (index & 0xFF00u) | (uint8_t)(index + rd8(m, a0 + 2u));
    cache = r->a[5] + 0x7075u + (uint32_t)(int32_t)(int16_t)index;
    push_long(m, r, cache);
    old = rd8(m, cache);
    {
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
    }
    wr8(m, rd32(m, r->a[7]), rd8(m, a0 + 5u));
    r->a[7] += 8u;                                  /* 0x0B57B8 rts */
}

/* ROM 0x0B563E: dispatch a sound request (word arg at SP+4). */
static int sGl_0B563E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if ((rd8(m, a5 - 0x7F5Cu) & 0x80u) != 0u) {     /* 0x0B563E..0x0B5642 (no capture reaches it yet, not counted) */
        r->a[7] += 4u;                              /* 0x0B563C rts */
        return 0;
    }

    push_long(m, r, r->a[2]);                       /* 0x0B5644 movem.l d0-d2/a0-a2, -(a7) */
    push_long(m, r, r->a[1]);
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);

    {
        int16_t sound = (int16_t)rd16(m, r->a[7] + 0x1Cu); /* 0x0B564E move.w $1c(a7), d0 */
        int16_t max_cmd = (int16_t)rd16(m, 0x000B5EB4u); /* 0x0B5654 move.w $b5eb4.l, d2 */
        if (rd8(m, a5 + 0x70A0u) == 0u && sound >= 0 && sound <= max_cmd) {
            uint32_t a0 = rd32(m, rd32(m, a5 + 0x709Cu) + 4u * (uint16_t)sound);
            int16_t off = (int16_t)rd16(m, 0x000B568Eu + 2u * rd8(m, a0));
            uint32_t target = (uint32_t)(0x000B568Eu + (int32_t)off);

            r->a[1] = 0x00C00000u;                  /* 0x0B565E lea.l $c00000.l, a1 */
            r->d[1] = set_word(r->d[1], rd16(m, 0x00C00480u) >> 1); /* 0x0B5664..0x0B5668 */
            r->d[0] = (uint32_t)(uint16_t)off;
            r->d[2] = set_word(r->d[2], (uint16_t)max_cmd);
            r->a[0] = a0 + 1u;
            push_long(m, r, 0x000B5682u);           /* 0x0B567E jsr $b568e(pc, d0.w) */
            if (target == 0x000B5698u) {            /* (no capture reaches it yet, not counted) */
                if (Gl_0B5698(m, r) < 0)
                    return -1;
            } else if (target == 0x000B574Eu) {
                sGl_0B574E(m, r);
            } else {
                return -1;                          /* (no capture reaches it yet, not counted) */
            }
            wr16(m, 0x00C00480u, (uint16_t)(r->d[1] * 2u)); /* 0x0B5682..0x0B5684 */
        }
    }

    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x0B5688 movem.l (a7)+, d0-d2/a0-a2 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[1] = rd32(m, r->a[7] + 16u);
    r->a[2] = rd32(m, r->a[7] + 20u);
    r->a[7] += 28u;                                 /* 0x0B568C rts */
    return 0;
}

int Gl_0AFE9C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0 = rd32(m, a4 + 0x10u);              /* 0x0AFEA4 move.l $10(a4), d0 */
    uint16_t off;
    uint32_t target, ret_pc;
    uint16_t snd, ptr0c_w8;
    uint32_t ptr0c;

    wr32(m, a4 + 4u, 0x000AFFB4u);                  /* 0x0AFE9C move.l #$affb4, $4(a4) */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 * 2u)); /* 0x0AFEA8 add.w d0, d0 */
    off = rd16(m, 0x000AFEB2u + (uint32_t)(int16_t)(uint16_t)d0); /* 0x0AFEAA move.w $afeb2(pc, d0.w), d0 */
    target = (uint32_t)(0x000AFEB2u + (int32_t)(int16_t)off); /* 0x0AFEAE jmp $afeb2(pc, d0.w) */

    if (target == 0x000AFECEu) {                    /* 0x0AFECE */
        snd = 0x0032u;
        ret_pc = 0x000AFED8u;
    } else if (target == 0x000AFEDCu) {             /* 0x0AFEDC */
        snd = 0x0033u;
        ret_pc = 0x000AFEE6u;
    } else if (target == 0x000AFEEAu) {             /* 0x0AFEEA */
        snd = 0x0031u;
        ret_pc = 0x000AFEF4u;
    } else {
        return -1;                                  /* (no capture reaches it yet, not counted) */
    }

    r->d[0] = set_word(d0, off);
    push_word(m, r, snd);                           /* 0x0AFECE/DC/EA move.w #snd, -(a7) */
    push_long(m, r, ret_pc);                        /* 0x0AFED2/E0/EE jsr $b563e.l */
    if (sGl_0B563E(m, r) < 0)
        return -1;
    r->a[7] += 2u;                                  /* 0x0AFED8/E6/F4 addq.l #$2, a7 */

    d0 = rd32(m, a4 + 0x10u);                       /* 0x0AFEF6 move.l $10(a4), d0 */
    r->d[0] = d0;
    {
        int32_t idx8 = (int32_t)(int16_t)(uint16_t)d0 * 8;
        wr32(m, a4 + 0x60u, rd32(m, (uint32_t)(0x000AFF44 + idx8))); /* 0x0AFEFA move.l $48(pc, d0.w*8), $60(a4) */
        wr32(m, a4 + 0x64u, rd32(m, (uint32_t)(0x000AFF48 + idx8))); /* 0x0AFF02 move.l $44(pc, d0.w*8), $64(a4) */
    }
    wr16(m, a4 + 0x46u, 0x0156u);                   /* 0x0AFF0A move.w #$156, $46(a4) */
    wr16(m, a4 + 0x10u, 0x0138u);                   /* 0x0AFF10 move.w #$138, $10(a4) */

    ptr0c = rd32(m, a4 + 0x0Cu);
    ptr0c_w8 = rd16(m, ptr0c + 8u);
    if (ptr0c_w8 == 0x0142u)                        /* 0x0AFF16..0x0AFF20 cmpi.w #$142, ([$c,a4],$8) ; beq.w $affb4 */
        return Gl_0AFFB4(m, r);

    wr16(m, a4 + 0x46u, 0x0124u);                   /* 0x0AFF24 move.w #$124, $46(a4) */
    wr16(m, a4 + 0x10u, 0x0118u);                   /* 0x0AFF2A move.w #$118, $10(a4) */
    if (ptr0c_w8 != 0u)                             /* 0x0AFF30..0x0AFF38 tst.w ([$c,a4],$8) ; bne.b $affb4 */
        return Gl_0AFFB4(m, r);

    wr16(m, a4 + 0x10u, 0x0128u);                   /* 0x0AFF3A move.w #$128, $10(a4) */
    return Gl_0AFFB4(m, r);                        /* 0x0AFF40 bra.w $affb4 */
}
