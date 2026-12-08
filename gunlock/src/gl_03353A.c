/* ROM 0x03353A: sprite-record builder with 2-entry groups (the last group has
 * one): 18 records of 8 bytes walking A0 down, command word + one table word
 * read with -(A4); A4 starts at +4 and advances +8 after every group. Ends
 * with D5 |= 0x900 stored as the last command, then long D1, word D4 and one
 * more table word. A4 ends at entry+0x10, A0 at entry-0xA0. */
#include "gl_auto.h"

int Gl_03353A(const f3mem_t *m, f3regs_t *r)
{
    static const uint16_t cmd[5][2] = {
        { 0x7500, 0xCD00 },                        /* 0x03353E 0x033548 */
        { 0x7D00, 0xCD00 },                        /* 0x033554 0x03355E */
        { 0x7D00, 0xCD00 },                        /* 0x03356A 0x033574 */
        { 0x7D00, 0xCD00 },                        /* 0x033580 0x03358A */
        { 0x7D00, 0x0000 }                         /* 0x033596 */
    };
    uint32_t a0 = r->a[0];
    uint32_t a4 = r->a[4];
    int b, i, n;

    a4 += 4u;                                      /* 0x03353A addq.l #4,a4 */

    for (b = 0; b < 5; b++) {
        n = (b == 4) ? 1 : 2;                      /* 0x03359E goes to the tail */
        for (i = 0; i < n; i++) {
            a0 -= 8u;                              /* subq.l #8,a0 */
            wr16(m, a0, cmd[b][i]);                /* move.w #imm,(a0) */
            a0 -= 8u;                              /* subq.l #8,a0 */
            a4 -= 2u;                              /* move.w -(a4),(a0) */
            wr16(m, a0, rd16(m, a4));
        }
        if (b < 4)                                 /* addq.l #8,a4 */
            a4 += 8u;                              /* 0x033550 0x033566 0x03357C 0x033592 */
    }

    a0 -= 8u;                                      /* 0x03359E subq.l #8,a0 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) |
              ((r->d[5] & 0xFFFFu) | 0x900u);      /* 0x0335A0 ori.w #$900,d5 */
    wr16(m, a0, (uint16_t)r->d[5]);                /* 0x0335A4 move.w d5,(a0) */
    a0 -= 4u;                                      /* 0x0335A6 move.l d1,-(a0) */
    wr32(m, a0, r->d[1]);
    a0 -= 2u;                                      /* 0x0335A8 move.w d4,-(a0) */
    wr16(m, a0, (uint16_t)r->d[4]);
    a4 -= 2u;                                      /* 0x0335AA move.w -(a4),-(a0) */
    a0 -= 2u;
    wr16(m, a0, rd16(m, a4));

    r->a[0] = a0;
    r->a[4] = a4;
    r->a[7] += 4u;                                 /* 0x0335AC rts */
    return 0;
}
