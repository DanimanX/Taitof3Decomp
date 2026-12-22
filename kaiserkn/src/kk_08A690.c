/* ROM 0x08A690: find first free 16-byte slot in 0x41CD50..0x41CDC0 ((slot) < 0) and store (A1-4, 0, D2.w, D3.w, D1.w, D5.w, D4.w). */
#include "kk_auto.h"

int Kk_08A690(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w = 7u;                                             /* 0x08A690 moveq #$7,d0 */
    uint32_t a0 = 0x0041CD50u;                                     /* 0x08A692 lea.l $41cd50.l,a0 */

    r->d[0] = 7u;
    for (;;) {
        if ((int8_t)rd8(m, a0) < 0) {                              /* 0x08A698..0x08A69A tst.b (a0) ; bmi.b $8a6a6 */
            uint32_t a1 = r->a[1] - 4u;                            /* 0x08A6BA subq.l #$4,a1 */
            wr16(m, a0 + 6u, (uint16_t)r->d[2]);                   /* 0x08A6A6 move.w d2,$6(a0) */
            wr16(m, a0 + 8u, (uint16_t)r->d[3]);                   /* 0x08A6AA move.w d3,$8(a0) */
            wr16(m, a0 + 10u, (uint16_t)r->d[1]);                  /* 0x08A6AE move.w d1,$a(a0) */
            wr16(m, a0 + 14u, (uint16_t)r->d[4]);                  /* 0x08A6B2 move.w d4,$e(a0) */
            wr16(m, a0 + 12u, (uint16_t)r->d[5]);                  /* 0x08A6B6 move.w d5,$c(a0) */
            wr32(m, a0, a1);                                       /* 0x08A6BC move.l a1,(a0) */
            wr16(m, a0 + 4u, 0u);                                  /* 0x08A6BE clr.w $4(a0) */
            r->a[1] = a1;
            break;
        }
        a0 += 0x10u;                                               /* 0x08A69C lea.l $10(a0),a0 */
        d0w = (uint16_t)(d0w - 1u);                                /* 0x08A6A0 dbra d0,$8a698 */
        r->d[0] = set_word(r->d[0], d0w);
        if (d0w == 0xFFFFu) {
            r->a[0] = a0;                                          /* all eight slots busy */
            r->a[7] += 4u;                                         /* 0x08A6A4 rts */
            return 0;
        }
    }

    r->a[0] = a0;
    r->a[7] += 4u;                                                 /* 0x08A6C2 rts */
    return 0;
}
