/* ROM 0x03348C: same sprite-record builder as 0x033298 but with 3-entry
 * groups: 28 records of 8 bytes walking A0 down, each a command word from the
 * inline immediates plus one word read with -(A4); every group advances A4 by
 * 0xC (+6 first). Ends by ORing 0x900 into D5, storing it as the last command
 * and appending a long D1, a word D4 and one more table word.
 * A4 ends at entry+0x18, A0 at entry-0xF0. */
#include "gl_auto.h"

int Gl_03348C(const f3mem_t *m, f3regs_t *r)
{
    static const uint16_t cmd[5][3] = {
        { 0x7500, 0x7D00, 0xCD00 },                /* 0x033490 0x03349A 0x0334A4 */
        { 0x7D00, 0x7D00, 0xCD00 },                /* 0x0334B2 0x0334BC 0x0334C6 */
        { 0x7D00, 0x7D00, 0xCD00 },                /* 0x0334D4 0x0334DE 0x0334E8 */
        { 0x7D00, 0x7D00, 0xCD00 },                /* 0x0334F6 0x033500 0x03350A */
        { 0x7D00, 0x7D00, 0x0000 }                 /* 0x033518 0x033522 */
    };
    uint32_t a0 = r->a[0];
    uint32_t a4 = r->a[4];
    int b, i, n;

    a4 += 6u;                                      /* 0x03348C addq.l #6,a4 */

    for (b = 0; b < 5; b++) {
        n = (b == 4) ? 2 : 3;                      /* 0x03352A goes to the tail */
        for (i = 0; i < n; i++) {
            a0 -= 8u;                              /* subq.l #8,a0 */
            wr16(m, a0, cmd[b][i]);                /* move.w #imm,(a0) */
            a0 -= 8u;                              /* subq.l #8,a0 */
            a4 -= 2u;                              /* move.w -(a4),(a0) */
            wr16(m, a0, rd16(m, a4));
        }
        if (b < 4)                                 /* lea 0xc(a4),a4 */
            a4 += 0xCu;                            /* 0x0334AC 0x0334CE 0x0334F0 0x033512 */
    }

    a0 -= 8u;                                      /* 0x03352A subq.l #8,a0 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) |
              ((r->d[5] & 0xFFFFu) | 0x900u);      /* 0x03352C ori.w #$900,d5 */
    wr16(m, a0, (uint16_t)r->d[5]);                /* 0x033530 move.w d5,(a0) */
    a0 -= 4u;                                      /* 0x033532 move.l d1,-(a0) */
    wr32(m, a0, r->d[1]);
    a0 -= 2u;                                      /* 0x033534 move.w d4,-(a0) */
    wr16(m, a0, (uint16_t)r->d[4]);
    a4 -= 2u;                                      /* 0x033536 move.w -(a4),-(a0) */
    a0 -= 2u;
    wr16(m, a0, rd16(m, a4));

    r->a[0] = a0;
    r->a[4] = a4;
    r->a[7] += 4u;                                 /* 0x033538 rts */
    return 0;
}
