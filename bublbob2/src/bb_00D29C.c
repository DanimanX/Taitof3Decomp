/* ROM 0x00D29C: in game mode 2 (A5-0x326B), build the HUD sprite records:
 * for both players (records A5-0x7118 + 0x20*i) a life counter icon when the
 * player is active (A5-0x3280+i == 2) with lives A5+0x272+i (count to
 * A5-0x276C + 0x66*i, capped at 10, minus 1), else hide it (bclr #2); a
 * fixed record at A5-0x6BD8; then the per-digit/per-flag glyph bytes and
 * pointers of the credit and option indicators (tables 0x00D458..0x00D482).
 * The other mode (0x00D486) is not translated. */
#include "bb_auto.h"

static uint32_t sidx(int zero) { return zero ? 0xFFFFFFFCu : 0u; } /* seq ; ext.w ; *4 */

int Bb_00D29C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a6, a3, a4, d0, d1 = r->d[1], d2 = r->d[2], d4;
    int i;

    if (rd8(m, a5 - 0x326Bu) != 2u)             /* 0x00D29C cmpi.b #2 ; bne 0x00D486 */
        return -1;
    a6 = a5 - 0x7118u;                          /* 0x00D2A6 */
    a3 = a5 - 0x36B8u;                          /* 0x00D2AA */
    a4 = a5 - 0x276Cu;                          /* 0x00D2AE */
    d4 = 0u;                                    /* 0x00D2B2 moveq #0,d4 */
    for (i = 0; i < 2; i++) {                   /* 0x00D2B4 moveq #1,d7 ; 0x00D322 dbra */
        int show = 0;

        if (rd8(m, a5 - 0x3280u + d4) == 2u) {  /* 0x00D2B6 cmpi.b #2,$cd80(a5,d4.w) */
            d1 = rd8(m, a5 + 0x272u + d4);      /* 0x00D2C6 moveq ; 0x00D2C8 move.b */
            show = d1 != 0u;                    /* 0x00D2CE beq */
        }
        if (!show) {
            wr8(m, a6, (uint8_t)(rd8(m, a6) & ~0x04u)); /* 0x00D2C0 bclr #2,(a6) */
        } else {
            wr8(m, a6, 0x84u);                  /* 0x00D2D0 */
            wr16(m, a6 + 6u, 0u);               /* 0x00D2D4 */
            wr16(m, a6 + 0x0Au, 0u);            /* 0x00D2DA */
            wr16(m, a6 + 4u, rd16(m, 0x0000D450u + d4 * 2u)); /* 0x00D2E0 */
            d2 = (d2 & 0xFFFF0000u) | rd16(m, a3 + 0x6Eu); /* 0x00D2E8 */
            wr8(m, a6 + 0x0Eu, rd8(m, 0x0000D454u + (uint32_t)(int32_t)(int16_t)d2)); /* 0x00D2EC */
            wr16(m, a6 + 0x10u, 0u);            /* 0x00D2F4 */
            wr16(m, a6 + 0x12u, 0u);            /* 0x00D2FA */
            wr16(m, a6 + 0x12u, (uint16_t)(rd16(m, a6 + 0x12u) + 0xF800u)); /* 0x00D300 */
            if (((uint16_t)(d1 - 0x0Au) & 0x8000u) == 0u) /* 0x00D306 cmpi.w #$a ; bmi */
                d1 = (d1 & 0xFFFF0000u) | 0x000Au; /* 0x00D30C */
            d1 = (d1 & 0xFFFF0000u) | (uint16_t)(d1 - 1u); /* 0x00D310 subq.w #1 */
            wr16(m, a4, (uint16_t)d1);          /* 0x00D312 */
        }
        a4 += 0x66u;                            /* 0x00D314 */
        a3 += 0x80u;                            /* 0x00D318 */
        a6 += 0x20u;                            /* 0x00D31C */
        d4 += 1u;                               /* 0x00D320 addq.l #1,d4 */
    }

    a6 = a5 - 0x6BD8u;                          /* 0x00D326 */
    wr8(m, a6, 0x84u);                          /* 0x00D32A */
    wr16(m, a6 + 6u, 0u);
    wr16(m, a6 + 0x0Au, 0u);
    wr16(m, a6 + 4u, 0x11D1u);                  /* 0x00D33A */
    wr8(m, a6 + 0x0Eu, 0u);
    wr16(m, a6 + 0x10u, 0u);
    wr16(m, a6 + 0x12u, 0x7530u);               /* 0x00D34C */

    d0 = rd8(m, a5 + 0x160u);                   /* 0x00D352 bfextu $160(a5){0:8} */
    wr8(m, a5 - 0x0BCFu, rd8(m, 0x0000D458u + d0)); /* 0x00D358 */
    wr32(m, a5 - 0x0BD8u, rd32(m, 0x0000D46Au + sidx(d0 == 0u))); /* 0x00D360-0x00D366 */
    d0 = rd8(m, a5 + 0x161u);                   /* 0x00D36E {8:8} */
    wr8(m, a5 - 0x0BC5u, rd8(m, 0x0000D458u + d0));
    wr32(m, a5 - 0x0BCEu, rd32(m, 0x0000D46Au + sidx(d0 == 0u)));
    d0 = rd8(m, a5 + 0x162u);                   /* 0x00D38A {16:8} */
    wr8(m, a5 - 0x0BBBu, rd8(m, 0x0000D458u + d0));
    wr32(m, a5 - 0x0BC4u, rd32(m, 0x0000D46Au + sidx(d0 == 0u)));

    d1 = rd8(m, a5 - 0x7FFDu) & 1u;             /* 0x00D3A6 bfextu -$7ffe(a5){15:1},d1 */
    d1 = (uint16_t)(d1 + d1);                   /* 0x00D3AC add.w d1,d1 */
    d0 = rd8(m, a5 + 0x20Au) & 1u;              /* 0x00D3AE bfextu $20a(a5){7:1} */
    d2 = (d2 & 0xFFFF0000u) | (uint16_t)(d1 + d0);
    wr8(m, a5 - 0x0BB1u, rd8(m, 0x0000D462u + (uint16_t)d2)); /* 0x00D3B8 */
    wr32(m, a5 - 0x0BBAu, rd32(m, 0x0000D472u + sidx(d0 == 0u))); /* 0x00D3C6 */
    d0 = (rd8(m, a5 + 0x20Au) >> 1) & 1u;       /* 0x00D3CE {6:1} */
    d2 = (d2 & 0xFFFF0000u) | (uint16_t)(d1 + d0);
    wr8(m, a5 - 0x0BA7u, rd8(m, 0x0000D462u + (uint16_t)d2)); /* 0x00D3D8 */
    wr32(m, a5 - 0x0BB0u, rd32(m, 0x0000D47Au + sidx(d0 == 0u))); /* 0x00D3E6 */
    d0 = (rd8(m, a5 + 0x20Au) >> 2) & 1u;       /* 0x00D3EE {5:1} */
    d2 = (d2 & 0xFFFF0000u) | (uint16_t)(d1 + d0);
    wr8(m, a5 - 0x0B9Du, rd8(m, 0x0000D462u + (uint16_t)d2)); /* 0x00D3F8 */
    wr32(m, a5 - 0x0BA6u, rd32(m, 0x0000D482u + sidx(d0 == 0u))); /* 0x00D406 */

    wr32(m, a5 - 0x0B9Cu, rd32(m, 0x0000D46Au + sidx(rd8(m, a5 + 0x6A4Cu) == 0u))); /* 0x00D40E-0x00D416 */
    wr32(m, a5 - 0x0B92u, rd32(m, 0x0000D46Au + sidx(rd8(m, a5 + 0x6A4Du) == 0u))); /* 0x00D41E */
    wr32(m, a5 - 0x0B88u, rd32(m, 0x0000D46Au + sidx(rd8(m, a5 + 0x6A4Eu) == 0u))); /* 0x00D42E */
    d0 = (rd8(m, a5 + 0x6A4Fu) == 0u) ? 0x0000FFFFu : 0u; /* 0x00D43E tst ; seq ; ext.w */
    wr32(m, a5 - 0x0B7Eu, rd32(m, 0x0000D46Au + sidx(d0 != 0u))); /* 0x00D446 */

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[4] = d4;
    r->d[7] = 0x0000FFFFu;
    r->a[3] = a3;
    r->a[4] = a4;
    r->a[6] = a6;
    r->a[7] += 4u;                              /* 0x00D44E rts */
    return 0;
}
