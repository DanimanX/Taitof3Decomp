/* ROM 0x045AB2: next entry of the demo/tune script *(A5+0x494) (index word
 * A5+0x20C2, post-incremented): byte (2i) to A5+0x21DA and byte (2i+1) to
 * A5+0x21DB. */
#include "bb_auto.h"

int Bb_045AB2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a0 = rd32(m, a5 + 0x494u);
    uint16_t d0 = rd16(m, a5 + 0x20C2u);       /* 0x045AB2 */
    uint32_t o = (uint32_t)(int32_t)(int16_t)d0 * 2u;

    wr16(m, a5 + 0x20C2u, (uint16_t)(d0 + 1u)); /* 0x045AB6 */
    wr8(m, a5 + 0x21DAu, rd8(m, a0 + o));      /* 0x045ABE (a0,d0.w*2) */
    wr8(m, a5 + 0x21DBu, rd8(m, a0 + 1u + o)); /* 0x045AC4 1(a0,d0.w*2) */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->a[0] = a0;
    r->a[7] += 4u;                             /* 0x045ACA rts */
    return 0;
}
