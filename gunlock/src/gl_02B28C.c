/* ROM 0x02B28C: clip layer-3 sprite by Z range, probe tilemap 0x616000, queue 0x3247C */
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

int Gl_02B28C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d3w;
    uint16_t d2w;
    uint32_t a1;

    r->d[3] = (r->d[3] >> 16) | (r->d[3] << 16);        /* 0x02B28C swap d3 */
    d3w = rd16(m, r->a[4] + 2u) & 1u;                   /* 0x02B28E move.w 2(a4), d3 ; andi.w #1, d3 */
    r->d[3] = set_word(r->d[3], d3w);
    if (d3w != rd16(m, a5 - 0x7F62u)) {                 /* 0x02B296 cmp.w -$7f62(a5), d3 ; bne.b $2b2ae */
        r->a[7] += 4u;                                  /* 0x02B2AE rts */
        return 0;
    }

    r->d[2] = r->d[2] - rd32(m, a5 - 0x4114u) + 0x0000C000u; /* 0x02B29C..0x02B2A0 */
    if (r->d[2] >= 0x0000C000u) {                       /* 0x02B2A6 cmpi.l #$c000, d2 ; bcs.b $2b2b0 */
        r->a[7] += 4u;                                  /* 0x02B2AE rts */
        return 0;
    }

    r->d[3] = (r->d[3] >> 16) | (r->d[3] << 16);        /* 0x02B2B0 swap d3 */
    if (rd8(m, a5 - 0x40F4u) == 0u) {                   /* 0x02B2B2 tst.b -$40f4(a5) ; beq.b $2b308 */
        r->a[7] += 4u;                                  /* 0x02B308 rts */
        return 0;
    }

    a1 = rd32(m, a5 + 0x31B2u);                         /* 0x02B2B8 movea.l $31b2(a5), a1 */
    r->a[1] = a1;
    if (a1 >= 0x0040B6B8u) {                            /* 0x02B2BC cmpa.l #$40b6b8, a1 ; bcc.b $2b308 */
        r->a[7] += 4u;                                  /* 0x02B308 rts */
        return 0;
    }

    d2w = rd16(m, a5 - 0x40FCu);                        /* 0x02B2C4 move.w -$40fc(a5), d2 */
    r->d[2] = set_word(r->d[2], d2w);
    r->d[0] -= rd32(m, a5 - 0x2968u);                   /* 0x02B2C8 sub.l -$2968(a5), d0 */
    r->d[0] = divs_w(r->d[0], (int16_t)d2w);            /* 0x02B2CC divs.w d2, d0 */
    r->d[1] = divs_w(r->d[1], (int16_t)d2w);            /* 0x02B2CE divs.w d2, d1 */

    push_word(m, r, (uint16_t)r->d[2]);                 /* 0x02B2D0 movem.w d0-d2, -(a7) */
    push_word(m, r, (uint16_t)r->d[1]);
    push_word(m, r, (uint16_t)r->d[0]);

    push_long(m, r, 0x0002B2DAu);                       /* 0x02B2D4 jsr $25b6a.l */
    if (Gl_025B6A(m, r) < 0) {
        return -1;
    }

    /* 0x02B2DA beq.b $2b30a: Gl_025B6A returns Z from its last tst.w 2(a2,d2/d0.w) */
    if (rd16(m, r->a[2] + 2u + (int32_t)(int16_t)(uint16_t)r->d[2]) == 0u ||
        rd16(m, r->a[2] + 2u + (int32_t)(int16_t)(uint16_t)r->d[0]) == 0u) {
        /* 0x02B30A movem.w (a7)+, d0-d2 */
        r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7]);
        r->a[7] += 2u;
        r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7]);
        r->a[7] += 2u;
        r->d[2] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7]);
        r->a[7] += 2u;
        r->a[7] += 4u;                                  /* 0x02B30E rts */
        return 0;
    }

    /* 0x02B2DC movem.w (a7)+, d0-d2 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7]);
    r->a[7] += 2u;
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7]);
    r->a[7] += 2u;
    r->d[2] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7]);
    r->a[7] += 2u;

    wr16(m, a5 + 0x31B6u,
         (uint16_t)(rd16(m, a5 + 0x31B6u) + 1u));       /* 0x02B2E0 addq.w #$1, $31b6(a5) */
    wr16(m, a1, 0u);                                    /* 0x02B2E4 clr.w (a1)+ */
    a1 += 2u;
    {
        uint8_t b = rd8(m, 0x0002EE74u + (int32_t)(int16_t)(uint16_t)r->d[2]);
        r->d[4] = (r->d[4] & 0xFFFFFF00u) | b;          /* 0x02B2E6 move.b $3b8c(pc,d2.w), d4 */
    }
    wr16(m, a1, (uint16_t)r->d[4]);                     /* 0x02B2EC move.w d4, (a1)+ */
    a1 += 2u;
    d3w = (uint16_t)r->d[3] & 0x00C0u;                  /* 0x02B2EE andi.w #$c0, d3 */
    r->d[3] = set_word(r->d[3], d3w);
    wr16(m, a1, d3w);                                   /* 0x02B2F2 move.w d3, (a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[0]);                     /* 0x02B2F4 move.w d0, (a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[1]);                     /* 0x02B2F6 move.w d1, (a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[5]);                     /* 0x02B2F8 move.w d5, (a1)+ */
    a1 += 2u;
    wr32(m, a1, r->a[0]);                               /* 0x02B2FA move.l a0, (a1)+ */
    a1 += 4u;
    wr32(m, a1, 0x0003247Cu);                           /* 0x02B2FC move.l #$3247c, (a1)+ */
    a1 += 4u;
    r->a[1] = a1;
    wr32(m, a5 + 0x31B2u, a1);                          /* 0x02B302 move.l a1, $31b2(a5) */
    r->a[7] += 4u;                                      /* 0x02B306 rts */
    return 0;
}
