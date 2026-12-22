/* ROM 0x04D1CE: start a particle in the first free of the 48 slots of 0x20 bytes at A5+0x5798: D0/D1 speed, D2/D3 position, D4 kind (table 0x04D1B6); the longer lists are aged */
#include "kk_auto.h"

int Kk_04D1CE(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    r->a[0] = a5 + 0x5798u;                                            /* 0x04D1CE lea.l $5798(a5), a0 */
    push_word(m, r, (uint16_t)r->d[7]);                                /* 0x04D1D2 move.w d7, -(a7) */
    r->d[7] = set_word(r->d[7], 0x002Fu);                              /* 0x04D1D4 move.w #$2f, d7 */
L_04D1D8:
    wr16(m, r->a[0], (uint16_t)(rd16(m, r->a[0]) - 0x0001u));          /* 0x04D1D8..0x04D1DA subq.w #$1, (a0) ; bmi.b $4d1e8 */
    if ((int16_t)rd16(m, r->a[0]) < 0) goto L_04D1E8;
    r->a[0] += 0x20u;                                                  /* 0x04D1DC lea.l $20(a0), a0 */
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));             /* 0x04D1E0 dbra d7, $4d1d8 */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_04D1D8;
    r->d[7] = set_word(r->d[7], rd16(m, r->a[7]));                     /* 0x04D1E4 move.w (a7)+, d7 */
    r->a[7] += 2u;
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x04D1E6 rts  */
    return 0;
L_04D1E8:
    wr16(m, r->a[0], 0x002Fu);                                         /* 0x04D1E8 move.w #$2f, (a0) */
    wr16(m, r->a[0] + 0x1Au, 0u);                                      /* 0x04D1EC clr.w $1a(a0) */
    wr16(m, r->a[0] + 0x2u, 0u);                                       /* 0x04D1F0 clr.w $2(a0) */
    wr16(m, r->a[0] + 0x1Eu, 0u);                                      /* 0x04D1F4 clr.w $1e(a0) */
    wr16(m, r->a[0] + 0x1Cu, (uint16_t)r->d[3]);                       /* 0x04D1F8 move.w d3, $1c(a0) */
    r->d[3] = (r->d[3] >> 16) | (r->d[3] << 16);                       /* 0x04D1FC swap d3 */
    wr16(m, r->a[0] + 0x18u, (uint16_t)r->d[3]);                       /* 0x04D1FE move.w d3, $18(a0) */
    r->d[3] = set_word(r->d[3], (uint16_t)r->d[2]);                    /* 0x04D202 move.w d2, d3 */
    r->d[3] = (r->d[3] >> 16) | (r->d[3] << 16);                       /* 0x04D204 swap d3 */
    r->d[2] = set_word(r->d[2], 0u);                                   /* 0x04D206 clr.w d2 */
    r->d[3] = set_word(r->d[3], 0u);                                   /* 0x04D208 clr.w d3 */
    wr32(m, r->a[0] + 0x8u + 0x0u, r->d[0]);                           /* 0x04D20A movem.l d0-d3, $8(a0) */
    wr32(m, r->a[0] + 0x8u + 0x4u, r->d[1]);
    wr32(m, r->a[0] + 0x8u + 0x8u, r->d[2]);
    wr32(m, r->a[0] + 0x8u + 0xCu, r->d[3]);
    wr32(m, r->a[0] + 0x4u, rd32(m, 0x0004D1B6u + (uint32_t)(int32_t)(int16_t)r->d[4] * 4u)); /* 0x04D210 move.l $4d1b6(pc, d4.w), $4(a0) */
    goto L_04D21E;                                                     /* 0x04D216 bra.b $4d21e */
L_04D218:
    if ((int16_t)rd16(m, r->a[0]) < 0) goto L_04D21E;                  /* 0x04D218..0x04D21A tst.w (a0) ; bmi.b $4d21e */
    wr16(m, r->a[0], (uint16_t)(rd16(m, r->a[0]) - 0x0001u));          /* 0x04D21C subq.w #$1, (a0) */
L_04D21E:
    r->a[0] += 0x20u;                                                  /* 0x04D21E lea.l $20(a0), a0 */
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));             /* 0x04D222 dbra d7, $4d218 */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_04D218;
    r->d[7] = set_word(r->d[7], rd16(m, r->a[7]));                     /* 0x04D226 move.w (a7)+, d7 */
    r->a[7] += 2u;
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x04D228 rts  */
    return 0;
}
