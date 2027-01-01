/* ROM 0x0A9216: randomly pick a board bubble slot using RNG 0x000F1E and flag it for update */
#include "pb_auto.h"

/* ROM 0x000F1E: advance LCG seed at A5-0x250A and return swapped word in D0 */
static int sub_000F1E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = rd32(m, a5 - 0x250Au);            /* 0x000F1E */

    d0 = (uint32_t)((int32_t)d0 * 7) + 5u;          /* 0x000F22..0x000F2A */
    wr32(m, a5 - 0x250Au, d0);                      /* 0x000F2C */
    r->d[0] = (d0 >> 16) | (d0 << 16);              /* 0x000F30 swap d0 */
    r->a[7] += 4u;                                  /* 0x000F32 rts */
    return 0;
}

int Pb_0A9216(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w;
    uint32_t a0, a1;

    push_long(m, r, r->a[4]);                       /* 0x0A9216 movem.l a0-a4,-(a7) */
    push_long(m, r, r->a[3]);
    push_long(m, r, r->a[2]);
    push_long(m, r, r->a[1]);
    push_long(m, r, r->a[0]);

    push_long(m, r, 0x000A9220u);                   /* 0x0A921A jsr 0xF1E */
    sub_000F1E(m, r);

    d0w = (uint16_t)r->d[0];
    if (rd16(m, 0x0041F76Eu) != 1u) {               /* 0x0A9220 0x0A9228 */
        d0w &= 0x00FFu;                             /* 0x0A922A */
        while (d0w >= 0x0090u) {                    /* 0x0A922E..0x0A9238 */
            d0w = (uint16_t)(d0w - 0x0090u);
        }
    } else {
        d0w &= 0x01FFu;                             /* 0x0A923A */
        while (d0w >= 0x0180u) {                    /* 0x0A923E..0x0A9248 */
            d0w = (uint16_t)(d0w - 0x0180u);
        }
    }
    r->d[0] = set_word(r->d[0], d0w);

    a0 = r->a[0];
    if (d0w == 0u) {                                /* 0x0A924A 0x0A924C */
        if ((rd8(m, a0) & 0x80u) == 0u) {           /* 0x0A92B6 */
            goto done;                              /* 0x0A92BA */
        }
        uint8_t b2 = rd8(m, a0 + 2u);               /* 0x0A92BC */
        if (b2 == 0u) {
            goto done;                              /* 0x0A92C0 */
        }
        if (b2 >= 9u) {                             /* 0x0A92C2 */
            goto done;                              /* 0x0A92C8 */
        }
        uint8_t b1 = rd8(m, a0 + 1u);               /* 0x0A92CA */
        if ((b1 & 0x20u) != 0u) {
            goto done;                              /* 0x0A92D0 */
        }
        if ((b1 & 0x10u) != 0u) {                   /* 0x0A92D2 */
            goto done;                              /* 0x0A92D8 */
        }
        wr8(m, a0 + 1u, (uint8_t)(b1 | 0x18u));     /* 0x0A92DA 0x0A92E0 */
        wr8(m, a0 + 6u, 0u);                        /* 0x0A92E6 */
        wr8(m, a0 + 7u, 0u);                        /* 0x0A92EA */
        goto done;                                  /* 0x0A92EE */
    } else if (d0w == 1u) {                         /* 0x0A9250 0x0A9254 */
        if ((rd8(m, a0) & 0x80u) == 0u) {           /* 0x0A92F0 */
            goto done;                              /* 0x0A92F4 */
        }
        uint8_t b11 = rd8(m, a0 + 0x11u);           /* 0x0A92F6 */
        if (b11 == 0u) {
            goto done;                              /* 0x0A92FA */
        }
        if (b11 >= 9u) {                            /* 0x0A92FC */
            goto done;                              /* 0x0A9302 */
        }
        uint8_t bdf = rd8(m, a0 + 0xDFu);           /* 0x0A9304 */
        if ((bdf & 0x10u) != 0u) {
            goto done;                              /* 0x0A930A */
        }
        wr8(m, a0 + 0xDFu, (uint8_t)(bdf | 0x18u)); /* 0x0A930C 0x0A9312 */
        wr8(m, a0 + 0x12u, 0u);                     /* 0x0A9318 */
        wr8(m, a0 + 0x13u, 0u);                     /* 0x0A931C */
    } else {
        d0w = (uint16_t)(d0w << 4);                 /* 0x0A9258 */
        r->d[0] = set_word(r->d[0], d0w);
        a1 = r->a[4] + (uint32_t)(int32_t)(int16_t)d0w; /* 0x0A925A 0x0A925C */
        if ((rd8(m, a1) & 0x80u) == 0u) {           /* 0x0A925E */
            goto done;                              /* 0x0A9262 */
        }
        uint8_t b2 = rd8(m, a1 + 2u);               /* 0x0A9266 */
        if (b2 == 0u) {
            goto done;                              /* 0x0A926A */
        }
        if (b2 >= 9u) {                             /* 0x0A926E */
            goto done;                              /* 0x0A9274 */
        }
        uint8_t b1 = rd8(m, a1 + 1u);               /* 0x0A9278 */
        if ((b1 & 0x20u) != 0u) {
            goto done;                              /* 0x0A927E */
        }
        if ((b1 & 0x04u) != 0u) {                   /* 0x0A9282 */
            goto done;                              /* 0x0A9288 */
        }
        if ((b1 & 0x02u) != 0u) {                   /* 0x0A928C */
            goto done;                              /* 0x0A9292 */
        }
        if ((b1 & 0x10u) != 0u) {                   /* 0x0A9296 */
            goto done;                              /* 0x0A929C */
        }
        wr8(m, a1 + 1u, (uint8_t)(b1 | 0x18u));     /* 0x0A92A0 0x0A92A6 */
        wr8(m, a1 + 6u, 0u);                        /* 0x0A92AC */
        wr8(m, a1 + 7u, 0u);                        /* 0x0A92B0 */
        goto done;                                  /* 0x0A92B4 */
    }

done:
    r->a[0] = rd32(m, r->a[7] + 0u);                /* 0x0A9320 movem.l (a7)+,a0-a4 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[2] = rd32(m, r->a[7] + 8u);
    r->a[3] = rd32(m, r->a[7] + 12u);
    r->a[4] = rd32(m, r->a[7] + 16u);
    r->a[7] += 20u;
    r->a[7] += 4u;                                  /* 0x0A9324 rts */
    return 0;
}
