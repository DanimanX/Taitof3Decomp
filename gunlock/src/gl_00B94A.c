/* ROM 0x00B94A: compute a word index from D2/D3, fetch a byte at A0+index+1, and return it times 8 in D1. */
#include "gl_auto.h"

int Gl_00B94A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t d2 = r->d[2], d3 = r->d[3];
    uint16_t w;
    uint32_t idx;

    /* 0x00B94A  addq.w #$4,d2 */
    w = (uint16_t)(d2 + 4u);
    d2 = (d2 & 0xFFFF0000u) | w;

    /* 0x00B94C  addq.w #$4,d3 */
    w = (uint16_t)(d3 + 4u);
    d3 = (d3 & 0xFFFF0000u) | w;

    /* 0x00B94E  lsl.w #$4,d3 */
    w = (uint16_t)((w << 4) & 0xFFFFu);
    d3 = (d3 & 0xFFFF0000u) | w;

    /* 0x00B950  andi.w #$ff80,d3 */
    w = (uint16_t)(w & 0xFF80u);
    d3 = (d3 & 0xFFFF0000u) | w;

    /* 0x00B954  lsr.w #$2,d2 */
    w = (uint16_t)((d2 & 0xFFFFu) >> 2);
    d2 = (d2 & 0xFFFF0000u) | w;

    /* 0x00B956  andi.w #$fffe,d2 */
    w = (uint16_t)(w & 0xFFFEu);
    d2 = (d2 & 0xFFFF0000u) | w;

    /* 0x00B95A  add.w d3,d2 */
    w = (uint16_t)((d2 & 0xFFFFu) + (d3 & 0xFFFFu));
    d2 = (d2 & 0xFFFF0000u) | w;
    r->d[2] = d2;
    r->d[3] = d3;

    /* 0x00B95C  moveq #$0,d1 */
    r->d[1] = 0u;

    /* 0x00B95E  move.b $1(a0,d2.w),d1 */
    idx = d2 & 0xFFFFu;
    if (idx & 0x8000u) idx |= 0xFFFF0000u;
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, a0 + idx + 1u);

    /* 0x00B962  add.w d1,d1 */
    w = (uint16_t)(r->d[1] + r->d[1]);
    /* 0x00B964  add.w d1,d1 */
    w = (uint16_t)(w + w);
    /* 0x00B966  add.w d1,d1 */
    w = (uint16_t)(w + w);
    r->d[1] = (r->d[1] & 0xFFFF0000u) | w;

    /* 0x00B968  rts */
    r->a[7] = r->a[7] + 4u;
    return 0;
}
