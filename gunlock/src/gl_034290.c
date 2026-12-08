/* ROM 0x034290: sprite-record builder reading upwards: A4 starts at -0xA, the
 * two 5-entry groups are followed by lea -0x14(A4), the last group has 4
 * entries; 14 records of 8 bytes are emitted walking A0 down. Ends with
 * D5 |= 0xA00 as the last command, then long D1, word D4 and a word read at
 * (A4) without advancing. A4 ends at entry-0x16, A0 at entry-0xF0. */
#include "gl_auto.h"

int Gl_034290(const f3mem_t *m, f3regs_t *r)
{
    static const uint16_t cmd[3][5] = {
        { 0x7600, 0x7E00, 0x7E00, 0x7E00, 0xCE00 },  /* 0x034296..0x0342BE */
        { 0x7E00, 0x7E00, 0x7E00, 0x7E00, 0xCE00 },  /* 0x0342CC..0x0342F4 */
        { 0x7E00, 0x7E00, 0x7E00, 0x7E00, 0x0000 }   /* 0x034302..0x034320 */
    };
    uint32_t a0 = r->a[0];
    uint32_t a4 = r->a[4] - 0xAu;                  /* 0x034290 lea -0xa(a4),a4 */
    int b, i, n;

    for (b = 0; b < 3; b++) {                      /* 0x034294 .. 0x034326 */
        n = (b == 2) ? 4 : 5;
        for (i = 0; i < n; i++) {
            a0 -= 8u;                              /* subq.l #8,a0 */
            wr16(m, a0, cmd[b][i]);                /* move.w #imm,(a0) */
            a0 -= 8u;                              /* subq.l #8,a0 */
            wr16(m, a0, rd16(m, a4));              /* move.w (a4)+,(a0) */
            a4 += 2u;
        }
        if (b < 2)                                 /* lea -0x14(a4),a4 */
            a4 -= 0x14u;                           /* 0x0342C6 0x0342FC */
    }

    a0 -= 8u;                                      /* 0x034328 subq.l #8,a0 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) |
              ((r->d[5] & 0xFFFFu) | 0xA00u);      /* 0x03432A ori.w #$a00,d5 */
    wr16(m, a0, (uint16_t)r->d[5]);                /* 0x03432E move.w d5,(a0) */
    a0 -= 4u;                                      /* 0x034330 move.l d1,-(a0) */
    wr32(m, a0, r->d[1]);
    a0 -= 2u;                                      /* 0x034332 move.w d4,-(a0) */
    wr16(m, a0, (uint16_t)r->d[4]);
    a0 -= 2u;                                      /* 0x034334 move.w (a4),-(a0) */
    wr16(m, a0, rd16(m, a4));

    r->a[0] = a0;
    r->a[4] = a4;
    r->a[7] += 4u;                                 /* 0x034336 rts */
    return 0;
}
