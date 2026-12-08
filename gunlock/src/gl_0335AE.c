/* ROM 0x0335AE: sprite-record builder with 5-entry groups: 24 records of
 * 8 bytes walking A0 down, a command word from the inline immediates plus one
 * word read with -(A4); A4 starts at +0xA and advances +0x14 between the four
 * groups. Ends with D5 |= 0x900 as the last command, then long D1, word D4 and
 * one more table word. A4 ends at entry+0x1E, A0 at entry-0x140. */
#include "gl_auto.h"

int Gl_0335AE(const f3mem_t *m, f3regs_t *r)
{
    static const uint16_t cmd[4][5] = {
        { 0x7500, 0x7D00, 0x7D00, 0x7D00, 0xCD00 },  /* 0x0335B4..0x0335DC */
        { 0x7D00, 0x7D00, 0x7D00, 0x7D00, 0xCD00 },  /* 0x0335EA..0x033612 */
        { 0x7D00, 0x7D00, 0x7D00, 0x7D00, 0xCD00 },  /* 0x033620..0x033648 */
        { 0x7D00, 0x7D00, 0x7D00, 0x7D00, 0x0000 }   /* 0x033656..0x033674 */
    };
    uint32_t a0 = r->a[0];
    uint32_t a4 = r->a[4];
    int b, i, n;

    a4 += 0xAu;                                    /* 0x0335AE lea 0xa(a4),a4 */

    for (b = 0; b < 4; b++) {
        n = (b == 3) ? 4 : 5;                      /* 0x03367C goes to the tail */
        for (i = 0; i < n; i++) {
            a0 -= 8u;                              /* subq.l #8,a0 */
            wr16(m, a0, cmd[b][i]);                /* move.w #imm,(a0) */
            a0 -= 8u;                              /* subq.l #8,a0 */
            a4 -= 2u;                              /* move.w -(a4),(a0) */
            wr16(m, a0, rd16(m, a4));
        }
        if (b < 3)                                 /* lea 0x14(a4),a4 */
            a4 += 0x14u;                           /* 0x0335E4 0x03361A 0x033650 */
    }

    a0 -= 8u;                                      /* 0x03367C subq.l #8,a0 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) |
              ((r->d[5] & 0xFFFFu) | 0x900u);      /* 0x03367E ori.w #$900,d5 */
    wr16(m, a0, (uint16_t)r->d[5]);                /* 0x033682 move.w d5,(a0) */
    a0 -= 4u;                                      /* 0x033684 move.l d1,-(a0) */
    wr32(m, a0, r->d[1]);
    a0 -= 2u;                                      /* 0x033686 move.w d4,-(a0) */
    wr16(m, a0, (uint16_t)r->d[4]);
    a4 -= 2u;                                      /* 0x033688 move.w -(a4),-(a0) */
    a0 -= 2u;
    wr16(m, a0, rd16(m, a4));

    r->a[0] = a0;
    r->a[4] = a4;
    r->a[7] += 4u;                                 /* 0x03368A rts */
    return 0;
}
