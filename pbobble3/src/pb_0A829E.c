/* ROM 0x0A829E: save player/game state snapshot from A0=0x413510 into backup RAM 0x41F680..0x41F857 */
#include "pb_auto.h"

int Pb_0A829E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0;

    r->a[0] = 0x00413510u;                          /* 0x0A829E */
    r->a[3] = 0x004193D0u;                          /* 0x0A82A4 */
    r->a[4] = 0x004148D0u;                          /* 0x0A82AA */
    a0 = r->a[0];

    wr8(m, 0x0041F831u, rd8(m, 0x00407958u));       /* 0x0A82B0 */
    wr8(m, 0x0041F832u, rd8(m, 0x00407959u));       /* 0x0A82BA */
    if (rd8(m, 0x0040AFE4u) != 0u) {                /* 0x0A82C4..0x0A82CA */
        wr8(m, 0x0041F831u, rd8(m, 0x0040AFE1u));   /* 0x0A82CC */
        wr8(m, 0x0041F832u, rd8(m, 0x0040AFE2u));   /* 0x0A82D6 */
    }
    if (rd16(m, 0x0041F76Cu) == 3u &&               /* 0x0A82E0..0x0A82E8 */
        rd8(m, 0x0041F85Eu) == 1u) {                /* 0x0A82EA..0x0A82F2 */
        wr8(m, 0x0041F831u, 0u);                    /* 0x0A82F4 */
        wr8(m, 0x0041F832u, 0u);                    /* 0x0A82FC */
    }

    wr8(m, 0x0041F838u, rd8(m, 0x0041F837u));       /* 0x0A8304 */
    wr8(m, 0x0041F83Bu, rd8(m, 0x0041F83Au));       /* 0x0A830E */
    wr8(m, 0x0041F83Eu, rd8(m, 0x0041F83Du));       /* 0x0A8318 */
    wr8(m, 0x0041F841u, rd8(m, 0x0041F840u));       /* 0x0A8322 */
    wr8(m, 0x0041F844u, rd8(m, 0x0041F843u));       /* 0x0A832C */
    wr8(m, 0x0041F847u, rd8(m, 0x0041F846u));       /* 0x0A8336 */

    wr8(m, 0x0041F83Eu, (uint8_t)(rd8(m, 0x0041F83Eu) | 0x80u)); /* 0x0A8340 */
    wr8(m, 0x0041F83Bu, (uint8_t)(rd8(m, 0x0041F83Bu) | 0x01u)); /* 0x0A8348 */

    wr16(m, 0x0041F784u, rd16(m, a0 + 0x30u));      /* 0x0A8350 */
    wr16(m, 0x0041F7B2u, rd16(m, a0 + 0x32u));      /* 0x0A8358 */
    wr16(m, 0x0041F7B8u, rd16(m, a0 + 0x34u));      /* 0x0A8360 */
    wr16(m, 0x0041F7BAu, rd16(m, a0 + 0x36u));      /* 0x0A8368 */
    wr16(m, 0x0041F7B6u, rd16(m, a0 + 0x38u));      /* 0x0A8370 */
    wr32(m, 0x0041F768u, rd32(m, a0 + 0xE0u));      /* 0x0A8378 */
    wr32(m, 0x0041F684u, rd32(m, a0 + 0x40u));      /* 0x0A8380 */
    wr32(m, 0x0041F68Cu, rd32(m, a0 + 0x44u));      /* 0x0A8388 */
    wr32(m, 0x0041F690u, rd32(m, a0 + 0x48u));      /* 0x0A8390 */
    wr8(m, 0x0041F82Eu, rd8(m, a0 + 0x4Cu));        /* 0x0A8398 */
    wr8(m, 0x0041F82Fu, rd8(m, a0 + 0x4Du));        /* 0x0A83A0 */
    wr8(m, 0x0041F849u, rd8(m, a0 + 0x4Eu));        /* 0x0A83A8 */
    wr8(m, 0x0041F84Au, rd8(m, a0 + 0x4Fu));        /* 0x0A83B0 */
    wr32(m, 0x0041F680u, rd32(m, a0 + 0x60u));      /* 0x0A83B8 */
    wr16(m, 0x0041F78Cu, rd16(m, a0 + 0x64u));      /* 0x0A83C0 */
    wr8(m, 0x0041F824u, rd8(m, a0 + 0x66u));        /* 0x0A83C8 */
    wr8(m, 0x0041F82Eu, rd8(m, a0 + 0x67u));        /* 0x0A83D0 */
    wr16(m, 0x0041F7AEu, rd16(m, a0 + 0x68u));      /* 0x0A83D8 */
    wr16(m, 0x0041F7B0u, rd16(m, a0 + 0x6Au));      /* 0x0A83E0 */
    wr8(m, 0x0041F82Au, rd8(m, a0 + 0x6Cu));        /* 0x0A83E8 */
    wr8(m, 0x0041F82Bu, rd8(m, a0 + 0x6Du));        /* 0x0A83F0 */
    wr8(m, 0x0041F855u, rd8(m, a0 + 0x6Eu));        /* 0x0A83F8 */
    wr8(m, 0x0041F849u, rd8(m, a0 + 0x6Fu));        /* 0x0A8400 */
    wr32(m, 0x0041F694u, rd32(m, a0 + 0x70u));      /* 0x0A8408 */
    wr8(m, 0x0041F857u, rd8(m, a0 + 0x74u));        /* 0x0A8410 */
    wr8(m, 0x0041F855u, rd8(m, a0 + 0x75u));        /* 0x0A8418 */
    wr8(m, 0x0041F856u, rd8(m, a0 + 0x76u));        /* 0x0A8420 */

    r->a[7] += 4u;                                  /* 0x0A8428 rts */
    return 0;
}
