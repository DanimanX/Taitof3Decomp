/* ROM 0x0AC464: initialize the ending/stage-clear background controller and planes. */
#include "gl_auto.h"

static int call_2c50(const f3mem_t *m, f3regs_t *r, uint16_t d0, uint32_t d1, uint32_t a0, uint32_t ret)
{
    r->d[0] = set_word(r->d[0], d0);
    r->d[1] = d1;
    r->a[0] = a0;
    push_long(m, r, ret);
    return Gl_002C50(m, r);
}

/* ROM 0x0B0C68: upload the palette/tilemap blocks for the scene layers. */
static int sub_0B0C68(const f3mem_t *m, f3regs_t *r)
{
    if (rd16(m, 0x402302u) == 8u) {                   /* 0x0B0C68, 0x0B0C70 */
        /* 0x0B0C72 (no capture reaches it yet, not counted) */
        if (call_2c50(m, r, 0x4804u, 0x1Eu, 0x000B1302u, 0x000B0C84u) < 0)
            return -1;
    } else {
        if (call_2c50(m, r, 0x4804u, 0x1Eu, 0x000B1340u, 0x000B0C98u) < 0) /* 0x0B0C86..0x0B0C92 */
            return -1;
    }

    if (call_2c50(m, r, 0x7004u, 0x1Eu, 0x000B13BCu, 0x000B0CAAu) < 0) /* 0x0B0C98..0x0B0CA4 */
        return -1;
    if (call_2c50(m, r, 0x7104u, 0x1Eu, 0x000B1438u, 0x000B0CBCu) < 0) /* 0x0B0CAA..0x0B0CB6 */
        return -1;
    if (call_2c50(m, r, 0x7184u, 0x1Eu, 0x000B1476u, 0x000B0CCEu) < 0) /* 0x0B0CBC..0x0B0CC8 */
        return -1;
    if (call_2c50(m, r, 0x4984u, 0x1Eu, 0x000B14F2u, 0x000B0CE0u) < 0) /* 0x0B0CCE..0x0B0CDA */
        return -1;
    if (call_2c50(m, r, 0x5004u, 0x1Eu, 0x000B14F2u, 0x000B0CF2u) < 0) /* 0x0B0CE0..0x0B0CEC */
        return -1;
    if (call_2c50(m, r, 0x4884u, 0x1Eu, 0x000B14F2u, 0x000B0D04u) < 0) /* 0x0B0CF2..0x0B0CFE */
        return -1;
    if (call_2c50(m, r, 0x5084u, 0x1Eu, 0x000B14F2u, 0x000B0D16u) < 0) /* 0x0B0D04..0x0B0D10 */
        return -1;
    if (call_2c50(m, r, 0x5104u, 0x1Eu, 0x000B152Eu, 0x000B0D28u) < 0) /* 0x0B0D16..0x0B0D22 */
        return -1;
    if (call_2c50(m, r, 0x5184u, 0x1Eu, 0x000B156Cu, 0x000B0D3Au) < 0) /* 0x0B0D28..0x0B0D34 */
        return -1;
    if (call_2c50(m, r, 0x5204u, 0x1Eu, 0x000B15AAu, 0x000B0D4Cu) < 0) /* 0x0B0D3A..0x0B0D46 */
        return -1;
    if (call_2c50(m, r, 0x5284u, 0x1Eu, 0x000B15E8u, 0x000B0D5Eu) < 0) /* 0x0B0D4C..0x0B0D58 */
        return -1;
    if (call_2c50(m, r, 0x5304u, 0x1Eu, 0x000B1626u, 0x000B0D70u) < 0) /* 0x0B0D5E..0x0B0D6A */
        return -1;
    if (call_2c50(m, r, 0x5384u, 0x1Eu, 0x000B1664u, 0x000B0D82u) < 0) /* 0x0B0D70..0x0B0D7C */
        return -1;
    if (call_2c50(m, r, 0x5404u, 0x1Eu, 0x000B16A2u, 0x000B0D94u) < 0) /* 0x0B0D82..0x0B0D8E */
        return -1;
    if (call_2c50(m, r, 0x5484u, 0x1Eu, 0x000B16E0u, 0x000B0DA6u) < 0) /* 0x0B0D94..0x0B0DA0 */
        return -1;
    if (call_2c50(m, r, 0x5504u, 0x1Eu, 0x000B171Eu, 0x000B0DB8u) < 0) /* 0x0B0DA6..0x0B0DB2 */
        return -1;
    if (call_2c50(m, r, 0x7204u, 0x1Eu, 0x000B13BCu, 0x000B0DCAu) < 0) /* 0x0B0DB8..0x0B0DC4 */
        return -1;
    if (call_2c50(m, r, 0x4904u, 0x1Eu, 0x000B1A06u, 0x000B0DDCu) < 0) /* 0x0B0DCA..0x0B0DD6 */
        return -1;
    if (call_2c50(m, r, 0x5584u, 0x1Eu, 0x000B1A06u, 0x000B0DEEu) < 0) /* 0x0B0DDC..0x0B0DE8 */
        return -1;

    r->a[7] += 4u;                                     /* 0x0B0DEE */
    return 0;
}

int Gl_0AC464(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t v60;

    wr16(m, a5 - 0x5CF4u, 0u);                         /* 0x0AC464 */
    wr8(m, a5 - 0x5CF7u, 0xFFu);                       /* 0x0AC46A */
    wr8(m, a5 - 0x5D1Cu, 1u);                          /* 0x0AC46E */
    r->a[0] = 0x000AC568u;                             /* 0x0AC474 */
    v60 = rd32(m, r->a[0]);                            /* 0x0AC47A */
    r->a[0] += 4u;
    wr32(m, a4 + 0x60u, v60);
    if ((int32_t)v60 < 0)                              /* 0x0AC47E (no capture reaches it yet, not counted) */
        return -1;

    wr32(m, a4 + 0x64u, r->a[0]);                      /* 0x0AC482 */
    wr32(m, a4 + 0x68u, 0u);                           /* 0x0AC486 */
    wr32(m, a4 + 4u, 0x000AC51Au);                     /* 0x0AC48A */
    wr16(m, a5 - 0x7F18u, 0x7002u);                    /* 0x0AC492 */
    wr16(m, a5 - 0x7F1Au, 0x7005u);                    /* 0x0AC498 */
    wr16(m, a5 - 0x7F1Cu, 0x7008u);                    /* 0x0AC49E */
    wr16(m, a5 - 0x7F1Eu, 0xB00Bu);                    /* 0x0AC4A4 */
    wr16(m, a5 - 0x7F20u, 0xE369u);                    /* 0x0AC4AA */

    push_long(m, r, 0x000AC4B6u);                      /* 0x0AC4B0 */
    if (Gl_013454(m, r) < 0)
        return -1;

    wr16(m, a5 - 0x7F2Cu, rd16(m, a5 - 0x7F2Cu) | 0x00CFu); /* 0x0AC4B6 */
    wr16(m, a5 - 0x7F22u, rd16(m, a5 - 0x7F22u) | 0xB000u); /* 0x0AC4BC */

    wr32(m, 0x4000ACu, 0u);                            /* 0x0AC4C2 */
    wr32(m, 0x4000A8u, 0u);                            /* 0x0AC4C8 */
    wr32(m, 0x4000B4u, 0u);                            /* 0x0AC4CE */
    wr32(m, 0x4000B0u, 0u);                            /* 0x0AC4D4 */
    wr32(m, 0x4000BCu, 0u);                            /* 0x0AC4DA */
    wr32(m, 0x4000B8u, 0u);                            /* 0x0AC4E0 */
    wr8(m, 0x4000CCu, 0u);                             /* 0x0AC4E6 */
    wr8(m, 0x4000CDu, 0x80u);                          /* 0x0AC4EE */
    wr8(m, 0x4000CEu, 0u);                             /* 0x0AC4F6 */
    wr8(m, 0x4000D3u, 0x80u);                          /* 0x0AC4FE */
    wr8(m, 0x4000D0u, 0u);                             /* 0x0AC506 */
    wr8(m, 0x4000D1u, 0x80u);                          /* 0x0AC50E */

    push_long(m, r, 0x000AC51Au);                      /* 0x0AC516 */
    if (sub_0B0C68(m, r) < 0)
        return -1;

    r->d[0] = rd32(m, a4 + 0x60u);                     /* 0x0AC51A */
    if (r->d[0] < rd32(m, a4 + 0x68u))                 /* 0x0AC51E..0x0AC522 (no capture reaches 0x0AC524 yet) */
        return -1;

    wr32(m, a4 + 0x68u, rd32(m, a4 + 0x68u) + 1u);     /* 0x0AC544 */
    r->a[7] += 4u;                                     /* 0x0AC548 */
    return 0;
}
