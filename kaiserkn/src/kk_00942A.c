/* ROM 0x00942A: clear a (w+3)x(h+5) tilemap box ending at A0 where (w,h) are words at (A1), preserving A0-A1. */
#include "kk_auto.h"

/* ROM 0x001FD2: clear D1 rows of D0 words backwards from A0, stepping A0 by -0x80 per row. */
static int sKk_001FD2(const f3mem_t *m, f3regs_t *r)
{
    uint16_t saved_d7 = (uint16_t)(r->d[7] & 0xFFFFu);
    uint16_t d0w = (uint16_t)((r->d[0] & 0xFFFFu) - 1u);
    uint16_t d1w = (uint16_t)((r->d[1] & 0xFFFFu) - 1u);
    uint32_t a0 = r->a[0];

    push_word(m, r, saved_d7);                                     /* 0x001FD2 move.w d7,-(a7) */
    r->d[7] &= 0xFFFF0000u;                                        /* 0x001FD4 clr.w d7 */

    for (;;) {
        push_long(m, r, a0);                                       /* 0x001FDA move.l a0,-(a7) */
        push_word(m, r, d0w);                                      /* 0x001FDC move.w d0,-(a7) */
        for (;;) {
            a0 -= 2u;                                              /* 0x001FDE move.w d7,-(a0) */
            wr16(m, a0, 0u);
            d0w = (uint16_t)(d0w - 1u);                            /* 0x001FE0 dbra d0,$1fde */
            if (d0w == 0xFFFFu) {
                break;
            }
        }
        d0w = rd16(m, r->a[7]); r->a[7] += 2u;                     /* 0x001FE4 move.w (a7)+,d0 */
        a0 = rd32(m, r->a[7]); r->a[7] += 4u;                      /* 0x001FE6 movea.l (a7)+,a0 */
        a0 -= 0x80u;                                               /* 0x001FE8 lea.l -$80(a0),a0 */
        d1w = (uint16_t)(d1w - 1u);                                /* 0x001FEC dbra d1,$1fda */
        if (d1w == 0xFFFFu) {
            break;
        }
    }

    r->d[7] = (r->d[7] & 0xFFFF0000u) | rd16(m, r->a[7]);          /* 0x001FF0 move.w (a7)+,d7 */
    r->a[7] += 2u;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0xFFFFu;
    r->a[0] = a0;
    r->a[7] += 4u;                                                 /* 0x001FF2 rts */
    return 0;
}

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
    sKk_001FD2(m, r);

    r->a[0] = rd32(m, r->a[7]); r->a[7] += 4u;                     /* 0x00943C movem.l (a7)+,a0-a1 */
    r->a[1] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[7] += 4u;                                                 /* 0x009440 rts */
    return 0;
}
