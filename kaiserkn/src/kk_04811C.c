/* ROM 0x04811C: look up tile word for ASCII char in D0.w and push long onto A0. */
#include "kk_auto.h"

int Kk_04811C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d1 = r->a[1];                                         /* 0x04811C move.l a1,d1 */
    uint16_t d0w = (uint16_t)((uint16_t)r->d[0] - 0x0020u);        /* 0x04811E subi.w #$20,d0 */
    uint32_t a1;
    uint32_t d0;

    d0w &= 0x007Fu;                                                /* 0x048122 andi.w #$7f,d0 */
    d0w = (uint16_t)((d0w & 0xFF00u) | rd8(m, 0x00048012u + (uint32_t)(int32_t)(int16_t)d0w)); /* 0x048126 move.b $feea(pc,d0.w),d0 */
    a1 = 0x001066A4u + (uint32_t)(int32_t)(int16_t)d0w;            /* 0x04812C..0x048132 lea.l $1066a4.l,a1 ; adda.w d0,a1 */
    d0w = rd16(m, a1);                                             /* 0x048134 move.w (a1),d0 */
    d0 = set_word(r->d[0], d0w);
    r->a[0] -= 4u;                                                 /* 0x048136 move.l d0,-(a0) */
    wr32(m, r->a[0], d0);
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[1] = d1;                                                  /* 0x048138 movea.l d1,a1 */
    r->a[7] += 4u;                                                 /* 0x04813A rts */
    return 0;
}
