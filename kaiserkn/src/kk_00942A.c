/* ROM 0x00942A: clear a (w+3)x(h+5) tilemap box ending at A0 where (w,h) are words at (A1), preserving A0-A1. */
#include "kk_auto.h"

int Kk_00942A(const f3mem_t *m, f3regs_t *r)
{
    uint16_t w, h;

    push_long(m, r, r->a[1]);                                      /* 0x00942A movem.l a0-a1,-(a7) */
    push_long(m, r, r->a[0]);

    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[1]);        /* 0x00942E movem.w (a1),d0-d1 */
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[1] + 2u);

    w = (uint16_t)((r->d[0] & 0xFFFFu) + 3u);                      /* 0x009432 addq.w #$3,d0 */
    h = (uint16_t)((r->d[1] & 0xFFFFu) + 5u);                      /* 0x009434 addq.w #$5,d1 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | h;

    push_long(m, r, 0x0000943Cu);                                  /* 0x009436 jsr $1fd2.l */
    Kk_001FD2(m, r);

    r->a[0] = rd32(m, r->a[7]); r->a[7] += 4u;                     /* 0x00943C movem.l (a7)+,a0-a1 */
    r->a[1] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[7] += 4u;                                                 /* 0x009440 rts */
    return 0;
}
