/* ROM 0x000FE0: Pack both players' inputs and latch active-low button edges. */
#include "gl_auto.h"

int Gl_000FE0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t p = r->a[5] - 0x7F68u;
    wr8(m, p, rd8(m, p+1));                                  /* 0x000FE0 */
    wr8(m, p+2, rd8(m, p+3));                                /* 0x000FE6 */
    unsigned start = rd8(m, 0x4A0002u);                      /* 0x000FEC..0x000FF2 */
    unsigned first = (start << 3) & 0x80u;                   /* 0x000FF4..0x000FF6 */
    unsigned second = (start << 2) & 0x80u;                  /* 0x000FFA..0x000FFC */
    first |= (rd8(m, 0x4A0003u) << 4) & 0x70u;              /* 0x001000..0x00100C */
    first |= rd8(m, 0x4A0007u) & 15u;                        /* 0x00100E..0x001018 */
    wr8(m, p+1, first);                                      /* 0x00101A */
    second |= rd8(m, 0x4A0003u) & 0x70u;                     /* 0x00101E..0x001028 */
    unsigned high = rd8(m, 0x4A0007u) >> 4;                  /* 0x00102A..0x001032 */
    r->d[7] = (r->d[7] & ~255u) | high;
    second |= high;                                          /* 0x001036 */
    r->d[1] = (r->d[1] & ~255u) | second;
    wr8(m, p+3, second);                                     /* 0x001038 */
    first |= (uint8_t)~rd8(m, p);                            /* 0x00103C..0x001042 */
    wr8(m, p+4, first);                                      /* 0x001046 */
    second |= (uint8_t)~rd8(m, p+2);                         /* 0x00104A..0x001050 */
    r->d[0] = (r->d[0] & ~255u) | second;
    wr8(m, p+5, second);                                     /* 0x001054 */
    r->pc = rd32(m, r->a[7]);
    r->a[7] += 4u;                                           /* 0x001058 */
    return 0;
}
