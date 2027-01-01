/* ROM 0x0B478A: compute BCD bonus score in 0x41F6C4 and BCD HH:MM:SS:FF time in 0x41F6B8..0x41F6BB from frame count 0x41F6C0. */
#include "pb_auto.h"

static uint8_t bcd_add(uint8_t src, uint8_t dst, uint8_t *x_flag)
{
    uint16_t lo = (uint16_t)(src & 0x0Fu) + (uint16_t)(dst & 0x0Fu) + (uint16_t)(*x_flag);
    uint16_t hi = (uint16_t)(src & 0xF0u) + (uint16_t)(dst & 0xF0u);
    uint16_t res;

    if (lo > 9u) {
        lo += 6u;
    }
    res = hi + lo;
    if (res > 0x99u) {
        res += 0x60u;
    }
    *x_flag = (res > 0xFFu) ? 1u : 0u;
    return (uint8_t)res;
}

static uint8_t bcd_sub(uint8_t src, uint8_t dst, uint8_t *x_flag)
{
    uint16_t lo = (uint16_t)(dst & 0x0Fu) - (uint16_t)(src & 0x0Fu) - (uint16_t)(*x_flag);
    uint16_t res = (uint16_t)dst - (uint16_t)src - (uint16_t)(*x_flag);
    uint8_t borrow = (res > 0xFFu) ? 1u : 0u;

    if (lo > 0x0Fu) {
        res -= 6u;
    }
    if (borrow) {
        res -= 0x60u;
    }
    *x_flag = borrow;
    return (uint8_t)res;
}

static void bcd_accum_loop(const f3mem_t *m, uint32_t *d0, uint32_t *d1, uint16_t count)
{
    uint16_t cnt = count;
    uint8_t x = 0u;

    do {                                            /* 0x0B47E2, 0x0B487E */
        uint32_t a0 = 0x0041F6C8u;
        uint32_t a1 = 0x0041F6CCu;                  /* 0x0B47E8, 0x0B4884 */
        int i;

        for (i = 0; i < 4; i++) {                   /* 4x abcd.b -(a1), -(a0) */
            uint8_t s = rd8(m, --a1);
            uint8_t d = rd8(m, --a0);
            wr8(m, a0, bcd_add(s, d, &x));          /* 0x0B47EE, 0x0B47F0, 0x0B47F2, 0x0B47F4, 0x0B488A, 0x0B488C, 0x0B488E, 0x0B4890 */
        }
        *d1 = set_word(*d1, 0u);                    /* 0x0B47F6, 0x0B4892 clr.w d1 */
        cnt = (uint16_t)(cnt - 1u);                 /* 0x0B47F8, 0x0B4894 dbra d0 */
    } while (cnt != 0xFFFFu);
    *d0 = set_word(*d0, 0xFFFFu);

    wr32(m, 0x0041F6C8u, 0x00050000u);              /* 0x0B47FC, 0x0B4898 */
    {
        uint32_t a0 = 0x0041F6C8u;                  /* 0x0B4806, 0x0B48A2 */
        uint32_t a1 = 0x0041F6CCu;                  /* 0x0B480C, 0x0B48A8 */
        int i;
        x = 0u;
        for (i = 0; i < 4; i++) {                   /* 4x sbcd -(a0), -(a1) */
            uint8_t s = rd8(m, --a0);
            uint8_t d = rd8(m, --a1);
            wr8(m, a1, bcd_sub(s, d, &x));          /* 0x0B4812, 0x0B4814, 0x0B4816, 0x0B4818, 0x0B48AE, 0x0B48B0, 0x0B48B2, 0x0B48B4 */
        }
    }
    wr32(m, 0x0041F6C4u, rd32(m, 0x0041F6C8u));     /* 0x0B481A..0x0B482C, 0x0B48B6..0x0B48C8 */
    if (rd32(m, 0x0041F6C4u) >= 0x00050001u) {      /* 0x0B482E, 0x0B4838, 0x0B48CA, 0x0B48D4 */
        wr32(m, 0x0041F6C4u, 0u);
    }
}

int Pb_0B478A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = r->d[0];
    uint32_t d1 = r->d[1];
    uint32_t d2 = r->d[2];
    uint8_t d1b;

    switch (r->pc) {
    case 0x000B483Cu:
        goto L_0B483C;
    case 0x000B48D8u:
        goto L_0B48D8;
    default:
        break;
    }

    r->a[7] -= 8u;                                  /* 0x0B478A movem.l a0-a1, -(a7) */
    wr32(m, r->a[7] + 0u, r->a[0]);
    wr32(m, r->a[7] + 4u, r->a[1]);

    d0 = rd32(m, 0x0041F6C0u);                      /* 0x0B479A, 0x0B4846 */
    if (rd16(m, 0x0041F76Eu) == 2u) {               /* 0x0B478E..0x0B4796 */
        if (d0 < 0x00000E11u) {                     /* 0x0B47A0..0x0B47A6 */
            wr32(m, 0x0041F6C4u, 0x00050000u);      /* 0x0B47A8 */
            goto L_0B48DE;                          /* 0x0B47B2 bra.w $b48de */
        } else {
            wr32(m, 0x0041F6C4u, 0u);               /* 0x0B47B6 */
            wr32(m, 0x0041F6C8u, 0x00000020u);      /* 0x0B47BC */
            if (d0 < 0x00003520u) {                 /* 0x0B47C6..0x0B47CC */
                uint16_t d0w;
                d0 -= 0x00000E10u;                  /* 0x0B47D0, 0x0B47D6 (bcs never taken: d0 >= 0xE11) */
                d0 >>= 2;                           /* 0x0B47D8 */
                d0w = (uint16_t)((uint16_t)d0 - 1u); /* 0x0B47DA */
                if ((uint16_t)d0 == 0u) {           /* 0x0B47DE bcs.w $b48de */
                    d0 = set_word(d0, 0xFFFFu);
                } else {
                    d0 = set_word(d0, d0w);
                    bcd_accum_loop(m, &d0, &d1, d0w);
                }
            }
        }
    } else {
        if (d0 < 0x0000012Du) {                     /* 0x0B484C..0x0B4852 */
            wr32(m, 0x0041F6C4u, 0x00050000u);      /* 0x0B4854 */
            goto L_0B48DE;                          /* 0x0B485E bra.b $b48de */
        } else {
            wr32(m, 0x0041F6C4u, 0u);               /* 0x0B4860 */
            wr32(m, 0x0041F6C8u, 0x00000020u);      /* 0x0B4866 */
            if (d0 < 0x00000AF0u) {                 /* 0x0B4870..0x0B4876 */
                d0 -= 0x0000012Cu;                  /* 0x0B4878 */
                bcd_accum_loop(m, &d0, &d1, (uint16_t)d0);
            }
        }
    }
    goto L_0B48DE;

L_0B483C:
    /* Dead code behind impossible test: game never reaches here because 0x41F6C4 <= 0x50000 */
    wr32(m, 0x0041F6C4u, 0u);                       /* 0x0B483C clr.l $41f6c4.l */
    goto L_0B48DE;                                  /* 0x0B4842 bra.w $b48de */

L_0B48D8:
    /* Dead code behind impossible test: game never reaches here because 0x41F6C4 <= 0x50000 */
    wr32(m, 0x0041F6C4u, 0u);                       /* 0x0B48D8 clr.l $41f6c4.l */

L_0B48DE:
    /* 0x0B48DE: convert frame count in 0x41F6C0 to BCD HH:MM:SS:FF at 0x41F6B8..0x41F6BB */
    d0 = rd32(m, 0x0041F6C0u);                      /* 0x0B48E4 */
    d1b = 0u;                                       /* 0x0B48EA */
    d2 = (d2 & 0xFFFFFF00u) | 1u;                   /* 0x0B48EC */
    while (d0 >= 0x00034BC0u) {                     /* 0x0B48F0..0x0B4906 */
        uint8_t x = 0u;
        d0 -= 0x00034BC0u;
        d1b = bcd_add(1u, d1b, &x);
        if (d1b == 0x99u) {                         /* 0x0B4900..0x0B4904 */
            wr8(m, 0x0041F6B8u, 0x99u);             /* 0x0B4960 */
            wr8(m, 0x0041F6B9u, 0x59u);             /* 0x0B4964 */
            wr8(m, 0x0041F6BAu, 0x59u);             /* 0x0B496A */
            wr8(m, 0x0041F6BBu, 0x59u);             /* 0x0B4970 */
            goto done;                              /* 0x0B4976 bra.b $b495a */
        }
    }
    wr8(m, 0x0041F6B8u, d1b);                       /* 0x0B4908 */

    d1b = 0u;                                       /* 0x0B490A */
    d2 = (d2 & 0xFFFFFF00u) | 1u;                   /* 0x0B490C */
    while (d0 >= 0x00000E10u) {                     /* 0x0B4910..0x0B4920 */
        uint8_t x = 0u;
        d0 -= 0x00000E10u;
        d1b = bcd_add(1u, d1b, &x);
    }
    wr8(m, 0x0041F6B9u, d1b);                       /* 0x0B4922 */

    d1b = 0u;                                       /* 0x0B4926 */
    d2 = (d2 & 0xFFFFFF00u) | 1u;                   /* 0x0B4928 */
    while (d0 >= 0x0000003Cu) {                     /* 0x0B492C..0x0B493C */
        uint8_t x = 0u;
        d0 -= 0x0000003Cu;
        d1b = bcd_add(1u, d1b, &x);
    }
    wr8(m, 0x0041F6BAu, d1b);                       /* 0x0B493E */

    d1b = 0u;                                       /* 0x0B4942 */
    d2 = (d2 & 0xFFFFFF00u) | 1u;                   /* 0x0B4944 */
    while (d0 != 0u) {                              /* 0x0B4948..0x0B4954 */
        uint8_t x = 0u;
        d0 -= 1u;
        d1b = bcd_add(1u, d1b, &x);
    }
    wr8(m, 0x0041F6BBu, d1b);                       /* 0x0B4956 */

done:
    r->d[0] = d0;
    r->d[1] = (d1 & 0xFFFFFF00u) | d1b;
    r->d[2] = d2;
    r->a[0] = rd32(m, r->a[7] + 0u);                /* 0x0B495A movem.l (a7)+, a0-a1 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->pc = rd32(m, r->a[7]);                       /* 0x0B495E rts */
    r->a[7] += 4u;
    return 0;
}
