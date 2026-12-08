/* ROM 0x095A74: feed the four 8-byte records at A4+0xA0 to the 0x0258D8 helper
 * (D0 = record+0, D1 = record+4).  The helper restores D7, so the capture shows
 * D7 unchanged across the whole routine; the loop count is kept in a local. */
#include "gl_auto.h"

int Gl_095A74(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[4] + 0x00A0u;   /* 0x095A74 lea.l $a0(a4),a3 */
    uint32_t d7 = r->d[7];
    int i;

    r->d[7] = 3u;                      /* 0x095A78 move.w #$3,d7 */

    for (i = 0; i < 4; i++) {
        r->d[0] = rd32(m, a3);         /* 0x095A7C move.l (a3),d0 */
        r->d[1] = rd32(m, a3 + 4u);    /* 0x095A7E move.l $4(a3),d1 */
        push_long(m, r, 0x095A88u);    /* 0x095A82 jsr $258d8.l */
        Gl_0258D8(m, r);
        a3 += 8u;                      /* 0x095A88 lea.l $8(a3),a3 */
        r->a[3] = a3;
    }

    r->d[7] = d7;                      /* D7 is preserved across the whole routine */
    r->a[7] = r->a[7] + 4u;            /* 0x095A90 rts */
    return 0;
}
