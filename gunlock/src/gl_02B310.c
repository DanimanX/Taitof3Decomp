/* ROM 0x02B310: clip layer-3 sprite by Z range, probe tilemap 0x616000, queue 0x3257E */
#include "gl_auto.h"

static uint32_t divs_w(uint32_t dividend, int16_t divisor)
{
    int32_t num = (int32_t)dividend;
    int32_t q, rem;

    if (divisor == 0 || (num == (-0x7FFFFFFF - 1) && divisor == -1)) {
        return dividend;
    }
    q = num / (int32_t)divisor;
    if (q < -32768 || q > 32767) {
        return dividend;
    }
    rem = num % (int32_t)divisor;
    return ((uint32_t)(uint16_t)(int16_t)rem << 16) | (uint16_t)(int16_t)q;
}

int Gl_02B310(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d3w;
    uint16_t d2w;
    uint32_t a1;

    r->d[3] = (r->d[3] >> 16) | (r->d[3] << 16);        /* 0x02B310 swap d3 */
    d3w = rd16(m, r->a[4] + 2u) & 1u;                   /* 0x02B312 move.w 2(a4), d3 ; andi.w #1, d3 */
    r->d[3] = set_word(r->d[3], d3w);
    if (d3w != rd16(m, a5 - 0x7F62u)) {                 /* 0x02B31A cmp.w -$7f62(a5), d3 ; bne.b $2b332 */
        r->a[7] += 4u;                                  /* 0x02B332 rts */
        return 0;
    }

    r->d[2] = r->d[2] - rd32(m, a5 - 0x4114u) + 0x0000C000u; /* 0x02B320..0x02B324 */
    if (r->d[2] >= 0x0000C000u) {                       /* 0x02B32A cmpi.l #$c000, d2 ; bcs.b $2b334 */
        r->a[7] += 4u;                                  /* 0x02B332 rts */
        return 0;
    }

    r->d[3] = (r->d[3] >> 16) | (r->d[3] << 16);        /* 0x02B334 swap d3 */
    if (rd8(m, a5 - 0x40F4u) == 0u) {                   /* 0x02B336 tst.b -$40f4(a5) ; beq.b $2b38c */
        r->a[7] += 4u;                                  /* 0x02B38C rts */
        return 0;
    }

    a1 = rd32(m, a5 + 0x31B2u);                         /* 0x02B33C movea.l $31b2(a5), a1 */
    r->a[1] = a1;
    if (a1 >= 0x0040B6B8u) {                            /* 0x02B340 cmpa.l #$40b6b8, a1 ; bcc.b $2b38c */
        r->a[7] += 4u;                                  /* 0x02B38C rts */
        return 0;
    }

    d2w = rd16(m, a5 - 0x40FCu);                        /* 0x02B348 move.w -$40fc(a5), d2 */
    r->d[2] = set_word(r->d[2], d2w);
    r->d[0] -= rd32(m, a5 - 0x2968u);                   /* 0x02B34C sub.l -$2968(a5), d0 */
    r->d[0] = divs_w(r->d[0], (int16_t)d2w);            /* 0x02B350 divs.w d2, d0 */
    r->d[1] = divs_w(r->d[1], (int16_t)d2w);            /* 0x02B352 divs.w d2, d1 */

    push_word(m, r, (uint16_t)r->d[2]);                 /* 0x02B354 movem.w d0-d2, -(a7) */
    push_word(m, r, (uint16_t)r->d[1]);
    push_word(m, r, (uint16_t)r->d[0]);

    push_long(m, r, 0x0002B35Eu);                       /* 0x02B358 jsr $25b6a.l */
    if (Gl_025B6A(m, r) < 0) {
        return -1;
    }

    /* 0x02B35E beq.b $2b38e: Gl_025B6A returns Z from its last tst.w 2(a2,d2/d0.w) */
    if (rd16(m, r->a[2] + 2u + (int32_t)(int16_t)(uint16_t)r->d[2]) == 0u ||
        rd16(m, r->a[2] + 2u + (int32_t)(int16_t)(uint16_t)r->d[0]) == 0u) {
        /* 0x02B38E movem.w (a7)+, d0-d2 */
        r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7]);
        r->a[7] += 2u;
        r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7]);
        r->a[7] += 2u;
        r->d[2] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7]);
        r->a[7] += 2u;
        r->a[7] += 4u;                                  /* 0x02B392 rts */
        return 0;
    }

    /* 0x02B360 movem.w (a7)+, d0-d2 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7]);
    r->a[7] += 2u;
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7]);
    r->a[7] += 2u;
    r->d[2] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7]);
    r->a[7] += 2u;

    wr16(m, a5 + 0x31B6u,
         (uint16_t)(rd16(m, a5 + 0x31B6u) + 1u));       /* 0x02B364 addq.w #$1, $31b6(a5) */
    wr16(m, a1, 0u);                                    /* 0x02B368 clr.w (a1)+ */
    a1 += 2u;
    {
        uint8_t b = rd8(m, 0x0002EE74u + (int32_t)(int16_t)(uint16_t)r->d[2]);
        r->d[4] = (r->d[4] & 0xFFFFFF00u) | b;          /* 0x02B36A move.b $3b08(pc,d2.w), d4 */
    }
    wr16(m, a1, (uint16_t)r->d[4]);                     /* 0x02B370 move.w d4, (a1)+ */
    a1 += 2u;
    d3w = (uint16_t)r->d[3] & 0x00C0u;                  /* 0x02B372 andi.w #$c0, d3 */
    r->d[3] = set_word(r->d[3], d3w);
    wr16(m, a1, d3w);                                   /* 0x02B376 move.w d3, (a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[0]);                     /* 0x02B378 move.w d0, (a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[1]);                     /* 0x02B37A move.w d1, (a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[5]);                     /* 0x02B37C move.w d5, (a1)+ */
    a1 += 2u;
    wr32(m, a1, r->a[0]);                               /* 0x02B37E move.l a0, (a1)+ */
    a1 += 4u;
    wr32(m, a1, 0x0003257Eu);                           /* 0x02B380 move.l #$3257e, (a1)+ */
    a1 += 4u;
    r->a[1] = a1;
    wr32(m, a5 + 0x31B2u, a1);                          /* 0x02B386 move.l a1, $31b2(a5) */
    r->a[7] += 4u;                                      /* 0x02B38A rts */
    return 0;
}
