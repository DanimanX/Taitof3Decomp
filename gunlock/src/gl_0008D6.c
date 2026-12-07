/* ROM 0x0008D6: initialize tilemap planes (0x620000..0x621000 and 0x624000..0x62C000) and scroll/layer state at A5, then call 0x009A16; return via popped A4. */
#include "gl_auto.h"

/* ROM 0x009A16: reset scroll/layer control flags and compute playfield RAM plane pointers in A5. */
static int sGl_009A16(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0, a1, a2, a3;
    uint16_t d5;
    uint8_t d6;
    int nonneg;

    wr8(m, a5 - 0x5CD0u, 0u);                  /* 0x009A16 sf.b -$5cd0(a5) */
    wr8(m, a5 - 0x5CCFu, 0u);                  /* 0x009A1A sf.b -$5ccf(a5) */
    wr8(m, a5 - 0x5CCEu, 0u);                  /* 0x009A1E sf.b -$5cce(a5) */
    wr8(m, a5 - 0x5CCDu, 0u);                  /* 0x009A22 sf.b -$5ccd(a5) */

    r->d[0] = set_word(r->d[0], 0x0F00u);      /* 0x009A26 move.w #$f00, d0 */
    wr16(m, a5 - 0x5CCCu, 0x0F00u);            /* 0x009A2A */
    wr16(m, a5 - 0x5CCAu, 0x0F00u);            /* 0x009A2E */
    wr16(m, a5 - 0x5CC8u, 0x0F00u);            /* 0x009A32 */

    r->d[0] = 0u;                              /* 0x009A36 moveq #$0, d0 */
    wr16(m, a5 - 0x5C9Cu, 0u);                 /* 0x009A38 */
    wr16(m, a5 - 0x5C9Au, 0u);                 /* 0x009A3C */

    r->d[0] = set_word(r->d[0], 0x003Fu);      /* 0x009A40 move.w #$3f, d0 */
    wr16(m, a5 - 0x5C98u, 0x003Fu);            /* 0x009A44 */
    wr16(m, a5 - 0x5C96u, 0x003Fu);            /* 0x009A48 */
    wr16(m, a5 - 0x5C94u, 0x003Fu);            /* 0x009A4C */
    wr16(m, a5 - 0x5C92u, 0x003Fu);            /* 0x009A50 */

    r->d[0] = set_word(r->d[0], 0x0080u);      /* 0x009A54 move.w #$80, d0 */
    wr16(m, a5 - 0x7F34u, 0x0080u);            /* 0x009A58 */
    wr16(m, a5 - 0x7F32u, 0x0080u);            /* 0x009A5C */
    wr16(m, a5 - 0x7F30u, 0x0080u);            /* 0x009A60 */
    wr16(m, a5 - 0x7F2Eu, 0x0080u);            /* 0x009A64 */

    /* 0x009A6C */
    if ((rd8(m, a5 - 0x5CCDu) & 0x80u) == 0u) { /* 0x009A6C tst.b ; bmi */
        wr8(m, a5 - 0x5CCEu, (uint8_t)~rd8(m, a5 - 0x5CCEu)); /* 0x009A72 not.b -$5cce(a5) */
    }
    d5 = (rd8(m, a5 - 0x5D51u) == 0u) ? 0x003Eu : 0x0002u; /* 0x009A76..0x009A82 */
    r->d[5] = set_word(r->d[5], d5);
    nonneg = rd8(m, a5 - 0x5CCEu) != 0u;

    d6 = rd8(m, a5 - 0x5CCCu);                 /* 0x009A86 */
    a2 = 0x00624400u;                          /* 0x009A8A */
    a3 = 0x00624600u;                          /* 0x009A90 */
    if (nonneg) {                              /* 0x009A96 */
        if (d6 & 0x40u) a2 += 0x800u;          /* 0x009AA2 (no capture reaches it yet, not counted) */
        if (d6 & 0x80u) a3 += 0x800u;          /* 0x009AAC (no capture reaches it yet, not counted) */
    }
    a2 += d5; a3 += d5;                        /* 0x009AB0 / 0x009AB2 */
    wr32(m, a5 - 0x5CC4u, a2);                 /* 0x009AB4 */
    wr32(m, a5 - 0x5CC0u, a3);                 /* 0x009AB8 */

    d6 = rd8(m, a5 - 0x5CCAu);                 /* 0x009ABC */
    a0 = 0x0062A000u; a1 = 0x0062A200u;        /* 0x009AC0..0x009AD2 */
    a2 = 0x0062A400u; a3 = 0x0062A600u;
    if (nonneg) {                              /* 0x009AD8 */
        if (d6 & 0x10u) a0 += 0x800u;          /* 0x009AE4 (no capture reaches it yet, not counted) */
        if (d6 & 0x20u) a1 += 0x800u;          /* 0x009AEE (no capture reaches it yet, not counted) */
        if (d6 & 0x40u) a2 += 0x800u;          /* 0x009AF8 (no capture reaches it yet, not counted) */
        if (d6 & 0x80u) a3 += 0x800u;          /* 0x009B02 (no capture reaches it yet, not counted) */
    }
    a0 += d5; a1 += d5; a2 += d5; a3 += d5;    /* 0x009B06..0x009B0C */
    wr32(m, a5 - 0x5CBCu, a0);                 /* 0x009B0E */
    wr32(m, a5 - 0x5CB8u, a1);                 /* 0x009B12 */
    wr32(m, a5 - 0x5CB4u, a2);                 /* 0x009B16 */
    wr32(m, a5 - 0x5CB0u, a3);                 /* 0x009B1A */

    d6 = rd8(m, a5 - 0x5CC8u);                 /* 0x009B1E */
    a0 = 0x00628000u; a1 = 0x00628200u;        /* 0x009B22..0x009B34 */
    a2 = 0x00628400u; a3 = 0x00628600u;
    if (nonneg) {                              /* 0x009B3A */
        if (d6 & 0x10u) a0 += 0x800u;          /* 0x009B46 (no capture reaches it yet, not counted) */
        if (d6 & 0x20u) a1 += 0x800u;          /* 0x009B50 (no capture reaches it yet, not counted) */
        if (d6 & 0x40u) a2 += 0x800u;          /* 0x009B5A (no capture reaches it yet, not counted) */
        if (d6 & 0x80u) a3 += 0x800u;          /* 0x009B64 (no capture reaches it yet, not counted) */
    }
    a0 += d5; a1 += d5; a2 += d5; a3 += d5;    /* 0x009B68..0x009B6E */
    wr32(m, a5 - 0x5CACu, a0);                 /* 0x009B70 */
    wr32(m, a5 - 0x5CA8u, a1);                 /* 0x009B74 */
    wr32(m, a5 - 0x5CA4u, a2);                 /* 0x009B78 */
    wr32(m, a5 - 0x5CA0u, a3);                 /* 0x009B7C */

    if (rd8(m, a5 - 0x5CD0u) != 0u) {          /* 0x009B80 (no capture reaches it yet, not counted) */
        wr32(m, a5 - 0x5CC4u, 0x00402374u);
        wr32(m, a5 - 0x5CB4u, 0x00402538u);
        wr32(m, a5 - 0x5CA4u, 0x004026FCu);
    }

    r->d[6] = (r->d[6] & 0xFFFFFF00u) | d6;
    r->a[0] = a0; r->a[1] = a1; r->a[2] = a2; r->a[3] = a3;
    r->a[7] += 4u;                             /* 0x009B9E rts */
    return 0;
}

int Gl_0008D6(const f3mem_t *m, f3regs_t *r)
{
    static const uint16_t rom_off[12] = {
        0x10u, 0x12u, 0x12u, 0x14u, 0x16u, 0x1Au, 0x1Cu, 0x1Eu,
        0x38u, 0x3Au, 0x3Cu, 0x3Eu
    };
    static const int32_t a5_off[12] = {
        -0x7F2C, -0x7F2A, -0x7F16, -0x7F28, -0x7F26, -0x7F24,
        -0x7F22, -0x7F20, -0x7F1E, -0x7F1C, -0x7F1A, -0x7F18
    };
    uint32_t a5 = r->a[5];
    uint32_t a4 = rd32(m, r->a[7]);            /* 0x0008D6 movea.l (a7)+, a4 */
    uint32_t a0 = 0x00620000u;                 /* 0x0008D8 */
    uint32_t a1 = 0x00000A34u;                 /* 0x0008DE */
    uint32_t a2 = 0u, a3 = 0u;
    uint16_t d0 = 0x1000u;                     /* 0x0008E4 */
    int flip = rd8(m, a5 - 0x5D51u) != 0u;     /* 0x0008E8 */
    int i, j;

    r->a[7] += 4u;
    r->a[4] = a4;

    for (i = 0; i < 8; i++) {                  /* 0x0008E2 */
        if (!flip) {                           /* 0x0008EE..0x00091A (no capture reaches it yet, not counted) */
            d0 |= 0x000Fu;
            a2 = a0 + 0x3Eu;
            a3 = a2 + 0x1C0u;
            do {
                wr16(m, a0, d0);
                a0 += 2u;
            } while (a0 <= a2);
            d0 = (uint16_t)((d0 & 0xFFF0u) | rd8(m, a1++));
            do {
                wr16(m, a0, d0);
                a0 += 2u;
            } while (a0 < a3);
            d0 |= 0x000Fu;
            wr16(m, a0, d0);
            a0 += 2u;
        } else {
            d0 |= 0x000Fu;                     /* 0x00091C */
            wr16(m, a0, d0);                   /* 0x000920 */
            a0 += 2u;
            d0 = (uint16_t)((d0 & 0xFFF0u) | rd8(m, a1++)); /* 0x000922..0x000926 */
            a2 = a0 + 0x1BEu;                  /* 0x000928 */
            a3 = a0 + 0x1FEu;                  /* 0x00092C */
            do {
                wr16(m, a0, d0);               /* 0x000930 */
                a0 += 2u;
            } while (a0 < a2);                 /* 0x000932 bcs */
            d0 |= 0x000Fu;                     /* 0x000936 */
            do {
                wr16(m, a0, d0);               /* 0x00093A */
                a0 += 2u;
            } while (a0 < a3);                 /* 0x00093C bcs */
        }
        d0 = (uint16_t)(d0 + 0x0400u);         /* 0x000912 / 0x000940 */
    }

    a0 = 0x00000A3Cu;                          /* 0x000948 */
    a1 = 0x00624000u + (flip ? 2u : 0x3Eu);    /* 0x00094C..0x00095E */
    for (i = 0; i < 8; i++) {                  /* 0x000962..0x0009B8 */
        int b;
        for (b = 0; b < 4; b++) {
            d0 = rd16(m, a0);                  /* 0x000964 / 0x000978 / 0x00098C / 0x0009A0 */
            a0 += 2u;
            for (j = 0; j < 224; j++) {
                wr16(m, a1 + 0x800u, d0);
                wr16(m, a1, d0);
                a1 += 2u;
            }
            a1 += 0x40u;
        }
        a1 += 0x800u;                          /* 0x0009B4 */
    }

    a0 = 0x00000A3Cu;                          /* 0x0009BC */
    wr8(m, a5 - 0x7F14u, 0u);                  /* 0x0009D2 */
    wr8(m, a5 - 0x7F13u, 0u);                  /* 0x0009D6 */
    for (i = 0; i < 12; i++) {
        wr16(m, (uint32_t)((int32_t)a5 + a5_off[i]), rd16(m, a0 + rom_off[i])); /* 0x0009C0..0x000A0A */
    }

    r->d[0] = set_word(r->d[0], d0);
    r->d[1] = set_word(r->d[1], 0xFFFFu);
    r->d[3] = 0x0000FFFFu;
    r->d[7] = 0x0000FFFFu;
    r->a[0] = a0; r->a[1] = a1; r->a[2] = a2; r->a[3] = a3;

    push_long(m, r, a4);                       /* 0x000A10 move.l a4, -(a7) */
    push_long(m, r, 0x00000A18u);              /* 0x000A12 jsr $9a16.l */
    sGl_009A16(m, r);
    a4 = rd32(m, r->a[7]);                     /* 0x000A18 movea.l (a7)+, a4 */
    r->a[7] += 4u;
    r->a[4] = a4;

    wr16(m, flip ? 0x006261FEu : 0x00626000u, 0x0800u); /* 0x000A1A..0x000A30 (unflipped 0x000A20: no capture reaches it yet, not counted) */
    return 0;                                  /* 0x000A32 jmp (a4) */
}
