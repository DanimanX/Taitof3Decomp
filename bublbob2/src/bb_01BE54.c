/* ROM 0x01BE54: set enemy mode SP+4 (word) of object SP+6: +0x36/+0x3A =
 * (*(+0x32))[mode], +0x3E = mode, the action *(0x01BE98+2*mode) through
 * 0x01B308 and, unless -1, the hit box *(0x01BEA2+2*mode) into +0x16.
 * d0/a0/a6 saved and restored. */
#include "bb_auto.h"

int Bb_01BE54(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6 = rd32(m, sp + 6u), a0;
    uint16_t d0 = rd16(m, sp + 4u), h;
    uint32_t sv0 = r->d[0], sva0 = r->a[0], sva6 = r->a[6];

    wr32(m, sp - 12u, sv0); wr32(m, sp - 8u, sva0); wr32(m, sp - 4u, sva6); /* 0x01BE54 movem.l d0/a0/a6,-(a7) */
    r->a[7] = sp - 12u;
    a0 = rd32(m, a6 + 0x32u);                  /* 0x01BE60 */
    wr32(m, a6 + 0x36u, rd32(m, a0 + (uint32_t)(int32_t)(int16_t)d0 * 4u)); /* 0x01BE64 */
    wr32(m, a6 + 0x3Au, rd32(m, a6 + 0x36u));  /* 0x01BE6A */
    wr16(m, a6 + 0x3Eu, d0);                   /* 0x01BE70 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0; r->a[0] = a0; r->a[6] = a6;
    r->a[7] -= 4u; wr32(m, r->a[7], a6);       /* 0x01BE74 pea (a6) */
    r->a[7] -= 2u; wr16(m, r->a[7], rd16(m, 0x0001BE98u + (uint32_t)(int32_t)(int16_t)d0 * 2u)); /* 0x01BE76 */
    push_long(m, r, 0x0001BE80u);              /* 0x01BE7A jsr 0x01B308 */
    Bb_01B308(m, r);
    r->a[7] += 6u;                             /* 0x01BE80 */
    h = rd16(m, 0x0001BEA2u + (uint32_t)(int32_t)(int16_t)d0 * 2u); /* 0x01BE84 */
    if (h != 0xFFFFu)                          /* 0x01BE88 */
        wr16(m, a6 + 0x16u, h);                /* 0x01BE8E */
    r->d[0] = sv0; r->a[0] = sva0; r->a[6] = sva6; /* 0x01BE92 movem.l (a7)+ */
    r->a[7] = sp + 4u;                         /* 0x01BE96 rts */
    return 0;
}
