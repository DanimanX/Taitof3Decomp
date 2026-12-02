/* ROM 0x00B616: look up (round +0xF6, sub-stage +0xF8) in the 6-byte ROM
 * table at 0x0AA2D8 and store its byte +5 into A5+0x209 (clearing +0x208/+0x209
 * first). */
#include "bb_auto.h"

int Bb_00B616(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = 0x000AA2D8u;                  /* 0x00B616 lea $aa2d8.l,a0 */
    uint16_t d0 = rd16(m, a5 + 0x0F6u);         /* 0x00B61C move.w $f6(a5),d0 */
    uint16_t d1 = rd16(m, a5 + 0x0F8u);         /* 0x00B620 move.w $f8(a5),d1 */
    uint16_t d2;

    wr8(m, a5 + 0x209u, 0u);                    /* 0x00B624 clr.b $209(a5) */
    wr8(m, a5 + 0x208u, 0u);                    /* 0x00B628 clr.b $208(a5) */

    for (;;) {
        d2 = rd16(m, a0);                       /* 0x00B62C move.w (a0),d2 */
        if (d2 == 0u)                           /* 0x00B62E beq.b $b648 */
            break;
        if (d2 == d0 && rd16(m, a0 + 2u) == d1) { /* 0x00B630-0x00B638 cmp.w d2,d0 ; cmp.w 2(a0),d1 */
            wr8(m, a5 + 0x209u, rd8(m, a0 + 5u)); /* 0x00B63A move.b 5(a0),$209(a5) */
            break;                              /* 0x00B640 bra.b $b648 */
        }
        a0 += 6u;                               /* 0x00B642 adda.w #6,a0 */
    }

    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
    r->a[0] = a0;
    r->a[7] += 4u;                              /* 0x00B648 rts */
    return 0;
}
