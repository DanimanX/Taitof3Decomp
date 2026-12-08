/* ROM 0x034014: sprite-record builder reading the table upwards: A4 starts at
 * -0xA and each 5-entry group is followed by lea -0x14(A4), so 19 records of
 * 8 bytes are emitted walking A0 down (last group 4 entries). Ends with
 * D5 |= 0xA00 as the last command, then long D1, word D4 and a word read at
 * (A4) without advancing. A4 ends at entry-0x20, A0 at entry-0x140. */
#include "gl_auto.h"

int Gl_034014(const f3mem_t *m, f3regs_t *r)
{
    static const uint16_t cmd[4][5] = {
        { 0x7600, 0x7E00, 0x7E00, 0x7E00, 0xCE00 },  /* 0x03401A..0x034042 */
        { 0x7E00, 0x7E00, 0x7E00, 0x7E00, 0xCE00 },  /* 0x034050..0x034078 */
        { 0x7E00, 0x7E00, 0x7E00, 0x7E00, 0xCE00 },  /* 0x034086..0x0340AE */
        { 0x7E00, 0x7E00, 0x7E00, 0x7E00, 0x0000 }   /* 0x0340BC..0x0340DA */
    };
    uint32_t a0 = r->a[0];
    uint32_t a4 = r->a[4] - 0xAu;                  /* 0x034014 lea -0xa(a4),a4 */
    int b, i, n;

    for (b = 0; b < 4; b++) {                      /* 0x034018 .. 0x0340E0 */
        n = (b == 3) ? 4 : 5;
        for (i = 0; i < n; i++) {
            a0 -= 8u;                              /* subq.l #8,a0 */
            wr16(m, a0, cmd[b][i]);                /* move.w #imm,(a0) */
            a0 -= 8u;                              /* subq.l #8,a0 */
            wr16(m, a0, rd16(m, a4));              /* move.w (a4)+,(a0) */
            a4 += 2u;
        }
        if (b < 3)                                 /* lea -0x14(a4),a4 */
            a4 -= 0x14u;                           /* 0x03404A 0x034080 0x0340B6 */
    }

    a0 -= 8u;                                      /* 0x0340E2 subq.l #8,a0 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) |
              ((r->d[5] & 0xFFFFu) | 0xA00u);      /* 0x0340E4 ori.w #$a00,d5 */
    wr16(m, a0, (uint16_t)r->d[5]);                /* 0x0340E8 move.w d5,(a0) */
    a0 -= 4u;                                      /* 0x0340EA move.l d1,-(a0) */
    wr32(m, a0, r->d[1]);
    a0 -= 2u;                                      /* 0x0340EC move.w d4,-(a0) */
    wr16(m, a0, (uint16_t)r->d[4]);
    a0 -= 2u;                                      /* 0x0340EE move.w (a4),-(a0) */
    wr16(m, a0, rd16(m, a4));

    r->a[0] = a0;
    r->a[4] = a4;
    r->a[7] += 4u;                                 /* 0x0340F0 rts */
    return 0;
}
