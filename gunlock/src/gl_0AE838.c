/* ROM 0x0AE838: ending credits/scene object setup and sequence controller: decompress 4 tilemaps via 0x013090, queue fading layers via 0x02EB26/0x02ED76 and palette animations via 0x002C50/0x002CCA based on *(A4+0x14)+0x68 progress. */
#include "gl_auto.h"

#define W16(reg, v) (((reg) & 0xFFFF0000u) | (uint16_t)(v))
#define B8(reg, v)  (((reg) & 0xFFFFFF00u) | (uint8_t)(v))

/* ROM 0x02EB26: append one sprite/layer descriptor (A0, D0..D5) to the display list at A5-0x2918/A5-0x2914. */
static int sGl_02EB26(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d6;
    uint32_t a1;

    push_long(m, r, r->d[6]);                                   /* 0x02EB26 move.l d6, -(a7) */
    d6 = rd16(m, a5 - 0x291Au);                                 /* 0x02EB28 move.w -$291a(a5), d6 */
    r->d[6] = W16(r->d[6], d6);
    if ((int16_t)d6 >= 0x7F || (int16_t)(uint16_t)r->d[2] <= 0) { /* 0x02EB2C..0x02EB36 (no capture reaches it yet, not counted) */
        r->d[6] = rd32(m, r->a[7]);
        r->a[7] += 4u;
        r->d[0] = W16(r->d[0], 0x07FFu);
        r->d[1] = W16(r->d[1], 0x07FFu);
        r->d[2] = W16(r->d[2], 0xFFFFu);
        r->a[7] += 4u;
        return 0;
    }

    d6 = (uint16_t)(d6 + 1u);                                   /* 0x02EB38 addq.w #$1, d6 */
    r->d[6] = W16(r->d[6], d6);
    wr16(m, a5 - 0x291Au, d6);                                  /* 0x02EB3A move.w d6, -$291a(a5) */
    a1 = rd32(m, a5 - 0x2918u);                                 /* 0x02EB3E movea.l -$2918(a5), a1 */
    wr16(m, a1, d6); a1 += 2u;                                  /* 0x02EB42 move.w d6, (a1)+ */
    wr16(m, a1, (uint16_t)r->d[2]); a1 += 2u;                   /* 0x02EB44 move.w d2, (a1)+ */
    wr32(m, a5 - 0x2918u, a1);                                  /* 0x02EB46 move.l a1, -$2918(a5) */

    a1 = rd32(m, a5 - 0x2914u);                                 /* 0x02EB4A movea.l -$2914(a5), a1 */
    wr16(m, a1, 0u); a1 += 2u;                                  /* 0x02EB4E clr.w (a1)+ */
    wr16(m, a1, (uint16_t)r->d[4]); a1 += 2u;                   /* 0x02EB50 move.w d4, (a1)+ */
    wr16(m, a1, (uint16_t)r->d[3]); a1 += 2u;                   /* 0x02EB52 move.w d3, (a1)+ */
    wr16(m, a1, (uint16_t)r->d[0]); a1 += 2u;                   /* 0x02EB54 move.w d0, (a1)+ */
    wr16(m, a1, (uint16_t)r->d[1]); a1 += 2u;                   /* 0x02EB56 move.w d1, (a1)+ */
    wr16(m, a1, (uint16_t)r->d[5]); a1 += 2u;                   /* 0x02EB58 move.w d5, (a1)+ */
    wr32(m, a1, r->a[0]); a1 += 4u;                             /* 0x02EB5A move.l a0, (a1)+ */
    wr32(m, a1, 0x000326E4u); a1 += 4u;                         /* 0x02EB5C move.l #$326e4, (a1)+ */
    r->a[1] = a1;
    wr32(m, a5 - 0x2914u, a1);                                  /* 0x02EB62 move.l a1, -$2914(a5) */

    r->d[6] = rd32(m, r->a[7]);                                 /* 0x02EB66 move.l (a7)+, d6 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                              /* 0x02EB68 rts */
    return 0;
}

static int queue_three_layers(const f3mem_t *m, f3regs_t *r, uint32_t a4,
                              uint8_t mask, const uint32_t rets[3])
{
    uint32_t a2 = 0x000AEE6Eu;
    int i;

    r->d[2] = W16(r->d[2], 0x0114u);                            /* 0x0AE8A4 / 0x0AE9AE move.w #$114, d2 */
    for (i = 0; i < 3; i++) {
        r->a[0] = rd32(m, a2); a2 += 4u;
        r->d[0] = W16(r->d[0], rd16(m, a2)); a2 += 2u;
        r->d[1] = W16(r->d[1], rd16(m, a2)); a2 += 2u;
        r->d[3] = W16(r->d[3], rd16(m, a2)); a2 += 2u;
        r->a[2] = a2;
        r->d[4] = B8(r->d[4], mask & rd8(m, a4 + 8u + (uint32_t)i));
        push_long(m, r, rets[i]);
        sGl_02EB26(m, r);
    }
    return 0;
}

int Gl_0AE838(const f3mem_t *m, f3regs_t *r)
{
    static const uint32_t src_addrs[4] = { 0x000B12FAu, 0x000B0F8Eu, 0x000B0FA0u, 0x000B11F8u };
    static const uint32_t dst_addrs[4] = { 0x00612000u, 0x00614000u, 0x00610000u, 0x00616000u };
    static const uint32_t ret_decom[4] = { 0x000AE852u, 0x000AE864u, 0x000AE876u, 0x000AE888u };
    static const uint32_t ret_lay1[3]  = { 0x000AE8BEu, 0x000AE8D4u, 0x000AE8EAu };
    static const uint32_t ret_lay2[3]  = { 0x000AE9C8u, 0x000AE9DEu, 0x000AE9F4u };
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t ptr14, prog, a2;
    int i;

    wr32(m, a4 + 4u, 0x000AE888u);                              /* 0x0AE838 move.l #$ae888, $4(a4) */
    for (i = 0; i < 4; i++) {                                   /* 0x0AE840..0x0AE882 */
        r->a[2] = src_addrs[i];
        r->a[3] = dst_addrs[i];
        push_long(m, r, ret_decom[i]);
        if (Gl_013090(m, r) < 0)
            return -1;
    }

    ptr14 = rd32(m, a4 + 0x14u);                                /* 0x0AE888 cmpi.l #$1bd0, ([$14, a4], $68) */
    prog = rd32(m, ptr14 + 0x68u);
    if (prog <= 0x00001BD0u) {                                  /* 0x0AE894 bhi.w $ae96c */
        wr32(m, a4 + 8u, rd32(m, a5 - 0x7F0Au));               /* 0x0AE898 move.l -$7f0a(a5), $8(a4) */
        queue_three_layers(m, r, a4, 0x7Fu, ret_lay1);          /* 0x0AE89E..0x0AE8E4 */

        r->d[0] = 0u;                                           /* 0x0AE8EA */
        r->d[1] = 0u;                                           /* 0x0AE8EC */
        r->d[3] = W16(r->d[3], 0x0158u);                        /* 0x0AE8EE */
        r->a[0] = 0x000C6586u;                                  /* 0x0AE8F2 */
        r->d[2] = W16(r->d[2], 0x0114u);                        /* 0x0AE8F8 */
        r->d[5] = 0u;                                           /* 0x0AE8FC */
        push_long(m, r, 0x000AE904u);                           /* 0x0AE8FE jsr $2ed76.l */
        if (Gl_02ED76(m, r) < 0)
            return -1;
        r->d[2] = W16(r->d[2], 0x0115u);                        /* 0x0AE904 */
        r->d[5] = 1u;                                           /* 0x0AE908 */
        push_long(m, r, 0x000AE910u);                           /* 0x0AE90A jsr $2ed76.l */
        if (Gl_02ED76(m, r) < 0)
            return -1;

        r->a[0] = (rd8(m, ptr14 + 0x6Bu) & 1u) != 0u ? 0x000B13FAu : 0x000B137Eu; /* 0x0AE910..0x0AE95E */
        r->d[0] = W16(r->d[0], 0x7004u);
        r->d[1] = 0x1Eu;
        push_long(m, r, (rd8(m, ptr14 + 0x6Bu) & 1u) != 0u ? 0x000AE930u : 0x000AE958u);
        if (Gl_002C50(m, r) < 0)
            return -1;
        r->d[0] = W16(r->d[0], 0x5604u);
        r->d[1] = 0x1Eu;
        r->a[0] = (rd8(m, ptr14 + 0x6Bu) & 1u) != 0u ? 0x000B13FAu : 0x000B137Eu;
        push_long(m, r, (rd8(m, ptr14 + 0x6Bu) & 1u) != 0u ? 0x000AE942u : 0x000AE96Au);
        if (Gl_002C50(m, r) < 0)
            return -1;
        r->a[7] += 4u;                                          /* 0x0AE96A rts */
        return 0;
    }

    wr32(m, a4 + 4u, 0x000AE974u);                              /* 0x0AE96C move.l #$ae974, $4(a4) */
    if (prog <= 0x00001C00u) {                                  /* 0x0AE974..0x0AE980 bhi.w $aea58 */
        for (i = 0; i < 3; i++) {                               /* 0x0AE984..0x0AE9A4 */
            uint8_t b = rd8(m, a4 + 8u + (uint32_t)i);
            if (b < 0xF8u)
                wr8(m, a4 + 8u + (uint32_t)i, (uint8_t)(b + 4u));
        }
        queue_three_layers(m, r, a4, 0xFFu, ret_lay2);          /* 0x0AE9A8..0x0AE9EE */

        r->d[0] = 0u;                                           /* 0x0AE9F4 */
        r->d[1] = 0u;                                           /* 0x0AE9F6 */
        r->d[3] = W16(r->d[3], 0x0158u);                        /* 0x0AE9F8 */
        r->a[0] = 0x000C6586u;                                  /* 0x0AE9FC */
        r->d[2] = W16(r->d[2], 0x0114u);                        /* 0x0AEA02 */
        r->d[5] = 0u;                                           /* 0x0AEA06 */
        push_long(m, r, 0x000AEA0Eu);                           /* 0x0AEA08 jsr $2ed76.l */
        if (Gl_02ED76(m, r) < 0)
            return -1;
        r->d[2] = W16(r->d[2], 0x0115u);                        /* 0x0AEA0E */
        r->d[5] = 1u;                                           /* 0x0AEA12 */
        push_long(m, r, 0x000AEA1Au);                           /* 0x0AEA14 jsr $2ed76.l */
        if (Gl_02ED76(m, r) < 0)
            return -1;

        r->d[0] = W16(r->d[0], 0x2484u);                        /* 0x0AEA1A */
        r->d[1] = 0x1Eu;                                        /* 0x0AEA1E */
        r->d[2] = 2u;                                           /* 0x0AEA20 */
        r->a[0] = 0x000B1AFEu;                                  /* 0x0AEA22 */
        push_long(m, r, 0x000AEA2Eu);                           /* 0x0AEA28 jsr $2cca.l */
        if (Gl_002CCA(m, r) < 0)
            return -1;
        r->d[0] = W16(r->d[0], 0x7004u);                        /* 0x0AEA2E */
        r->d[1] = 0x1Eu;                                        /* 0x0AEA32 */
        r->d[2] = 4u;                                           /* 0x0AEA34 */
        r->a[0] = 0x000B1DE6u;                                  /* 0x0AEA36 */
        push_long(m, r, 0x000AEA42u);                           /* 0x0AEA3C jsr $2cca.l */
        if (Gl_002CCA(m, r) < 0)
            return -1;
        r->d[0] = W16(r->d[0], 0x5604u);                        /* 0x0AEA42 */
        r->d[1] = 0x1Eu;                                        /* 0x0AEA46 */
        r->d[2] = 4u;                                           /* 0x0AEA48 */
        r->a[0] = 0x000B1DE6u;                                  /* 0x0AEA4A */
        push_long(m, r, 0x000AEA56u);                           /* 0x0AEA50 jsr $2cca.l */
        if (Gl_002CCA(m, r) < 0)
            return -1;
        r->a[7] += 4u;                                          /* 0x0AEA56 rts */
        return 0;
    }

    wr32(m, a4 + 4u, 0x000AEA60u);                              /* 0x0AEA58 move.l #$aea60, $4(a4) */
    if (prog <= 0x00001C20u) {                                  /* 0x0AEA60..0x0AEA6C bhi.b $aeaae */
        a2 = 0x000AEE8Cu;                                       /* 0x0AEA6E */
        r->a[0] = rd32(m, a2); a2 += 4u;
        r->d[0] = W16(r->d[0], rd16(m, a2)); a2 += 2u;
        r->d[1] = W16(r->d[1], rd16(m, a2)); a2 += 2u;
        r->d[3] = W16(r->d[3], rd16(m, a2)); a2 += 2u;
        r->a[2] = a2;
        r->d[4] = 0u;                                           /* 0x0AEA7C moveq #$0, d4 */
        push_long(m, r, 0x000AEA84u);                           /* 0x0AEA7E jsr $2eb26.l */
        sGl_02EB26(m, r);

        r->d[0] = W16(r->d[0], 0x7084u);                        /* 0x0AEA84 */
        r->d[1] = 0x1Eu;                                        /* 0x0AEA88 */
        r->d[2] = 8u;                                           /* 0x0AEA8A */
        r->a[0] = 0x000B137Eu;                                  /* 0x0AEA8C */
        push_long(m, r, 0x000AEA98u);                           /* 0x0AEA92 jsr $2cca.l */
        if (Gl_002CCA(m, r) < 0)
            return -1;
        r->d[0] = W16(r->d[0], 0x2484u);                        /* 0x0AEA98 */
        r->d[1] = 0x1Eu;                                        /* 0x0AEA9C */
        r->d[2] = 2u;                                           /* 0x0AEA9E */
        r->a[0] = 0x000B1AFEu;                                  /* 0x0AEAA0 */
        push_long(m, r, 0x000AEAACu);                           /* 0x0AEAA6 jsr $2cca.l */
        if (Gl_002CCA(m, r) < 0)
            return -1;
        r->a[7] += 4u;                                          /* 0x0AEAAC rts */
        return 0;
    }

    wr32(m, a4 + 4u, 0x000AEABCu);                              /* 0x0AEAAE move.l #$aeabc, $4(a4) */
    wr8(m, a4 + 8u, 0u);                                        /* 0x0AEAB6 move.b #$0, $8(a4) */
    r->d[4] = B8(r->d[4], rd8(m, a4 + 8u));                     /* 0x0AEABC move.b $8(a4), d4 */
    if ((uint8_t)r->d[4] >= 0xF0u) {                            /* 0x0AEAC0..0x0AEAC4 bcc.b $aeb1c (no capture reaches it yet, not counted) */
        push_long(m, r, 0x000B1F18u);
        push_word(m, r, 1u);
        push_long(m, r, 0x000AEB2Cu);
        if (Gl_001638(m, r) < 0)
            return -1;
        r->a[7] += 6u;
        wr16(m, a4, 0u);
        r->a[7] += 4u;
        return 0;
    }

    a2 = 0x000AEE8Cu;                                           /* 0x0AEAC6 */
    r->a[0] = rd32(m, a2); a2 += 4u;
    r->d[0] = W16(r->d[0], rd16(m, a2)); a2 += 2u;
    r->d[1] = W16(r->d[1], rd16(m, a2)); a2 += 2u;
    r->d[3] = W16(r->d[3], rd16(m, a2)); a2 += 2u;
    r->a[2] = a2;
    push_long(m, r, 0x000AEADAu);                               /* 0x0AEAD4 jsr $2eb26.l */
    sGl_02EB26(m, r);
    wr8(m, a4 + 8u, (uint8_t)(rd8(m, a4 + 8u) + 4u));           /* 0x0AEADA addq.b #$4, $8(a4) */

    r->d[0] = W16(r->d[0], 0x7084u);                            /* 0x0AEADE */
    r->d[1] = 0x1Eu;                                            /* 0x0AEAE2 */
    r->d[2] = 4u;                                               /* 0x0AEAE4 */
    r->a[0] = 0x000B1E24u;                                      /* 0x0AEAE6 */
    push_long(m, r, 0x000AEAF2u);                               /* 0x0AEAEC jsr $2cca.l */
    if (Gl_002CCA(m, r) < 0)
        return -1;
    r->d[0] = W16(r->d[0], 0x2484u);                            /* 0x0AEAF2 */
    r->d[1] = 0x1Eu;                                            /* 0x0AEAF6 */
    r->d[2] = 2u;                                               /* 0x0AEAF8 */
    r->a[0] = 0x000B1AFEu;                                      /* 0x0AEAFA */
    push_long(m, r, 0x000AEB06u);                               /* 0x0AEB00 jsr $2cca.l */
    if (Gl_002CCA(m, r) < 0)
        return -1;
    r->d[0] = W16(r->d[0], 0x2404u);                            /* 0x0AEB06 */
    r->d[1] = 0x1Eu;                                            /* 0x0AEB0A */
    r->d[2] = 4u;                                               /* 0x0AEB0C */
    r->a[0] = 0x000B1AC0u;                                      /* 0x0AEB0E */
    push_long(m, r, 0x000AEB1Au);                               /* 0x0AEB14 jsr $2cca.l */
    if (Gl_002CCA(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                              /* 0x0AEB1A rts */
    return 0;
}
