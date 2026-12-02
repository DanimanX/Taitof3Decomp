/* ROM 0x04B744: finish raster setup and generate 224 line-scroll offsets. */
#include "bb_auto.h"

int Bb_04B744(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a4 = r->a[4];

    r->a[7] += 4u;                            /* 0x04B744 discard Line-A arguments */
    wr32(m, a4 + 0x12u, r->d[0]);              /* 0x04B748 store line buffer */
    wr16(m, a5 + 0x1A8u, 1u);                  /* 0x04B74C select update state */
    r->a[4] = a4 = a5 + 0x2288u;               /* 0x04B752 */
    uint16_t phase = rd16(m, a4);              /* 0x04B756 */
    phase = (uint16_t)(phase + rd16(m, a4 + 2u)); /* 0x04B758 */
    wr16(m, a4, phase);                        /* 0x04B75C */
    r->d[7] = set_word(r->d[7], 0xDFu);        /* 0x04B75E */
    r->a[0] = rd32(m, a4 + 0x12u);             /* 0x04B762 */
    r->d[6] = rd32(m, a4 + 6u);                /* 0x04B766 */
    do {
        unsigned index = phase >> 8;          /* 0x04B76A-0x04B76C */
        int16_t wave = (int16_t)rd16(m, 0x005D16u + 2u * index); /* 0x04B76E */
        r->d[5] = r->d[6] >> 16;               /* 0x04B776 */
        uint32_t product = (uint32_t)(wave * (int16_t)r->d[5]); /* 0x04B77A */
        r->d[1] = (product << 16) | (product >> 16); /* 0x04B77C */
        r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] << 6)); /* 0x04B77E */
        wr16(m, r->a[0], (uint16_t)r->d[1]);    /* 0x04B780 */
        r->a[0] += 2u;
        phase = (uint16_t)(phase + rd16(m, a4 + 4u)); /* 0x04B782 */
        r->d[6] += rd32(m, a4 + 0xAu);         /* 0x04B786 */
        r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u)); /* 0x04B78A */
    } while ((uint16_t)r->d[7] != 0xFFFFu);
    r->d[0] = set_word(r->d[0], phase);        /* 0x04B756-0x04B782 word operations */
    r->a[7] += 4u;                             /* 0x04B78E rts */
    return 0;
}
