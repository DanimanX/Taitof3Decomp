/* ROM 0x033E14: sprite-record builder reading the table upwards (move.w
 * (A4)+,(A0)) and rewinding A4 by 0x10 after each of four 4-entry groups; the
 * last group has 3 entries and no rewind. Ends with D5 |= 0xA00 as the last
 * command, then long D1, word D4 and a word read at (A4) without advancing.
 * A4 ends at entry-0x1A, A0 at entry-0x140. */
#include "gl_auto.h"

int Gl_033E14(const f3mem_t *m, f3regs_t *r)
{
    static const uint16_t cmd[5][4] = {
        { 0x7600, 0x7E00, 0x7E00, 0xCE00 },        /* 0x033E16 0x033E20 0x033E2A 0x033E34 */
        { 0x7E00, 0x7E00, 0x7E00, 0xCE00 },        /* 0x033E42 0x033E4C 0x033E56 0x033E60 */
        { 0x7E00, 0x7E00, 0x7E00, 0xCE00 },        /* 0x033E6E 0x033E78 0x033E82 0x033E8C */
        { 0x7E00, 0x7E00, 0x7E00, 0xCE00 },        /* 0x033E9A 0x033EA4 0x033EAE 0x033EB8 */
        { 0x7E00, 0x7E00, 0x7E00, 0x0000 }         /* 0x033EC6 0x033ED0 0x033EDA */
    };
    uint32_t a0 = r->a[0];
    uint32_t a4 = r->a[4];
    int b, i, n;

    for (b = 0; b < 5; b++) {                      /* 0x033E14 .. 0x033EE0 */
        n = (b == 4) ? 3 : 4;
        for (i = 0; i < n; i++) {
            a0 -= 8u;                              /* subq.l #8,a0 */
            wr16(m, a0, cmd[b][i]);                /* move.w #imm,(a0) */
            a0 -= 8u;                              /* subq.l #8,a0 */
            wr16(m, a0, rd16(m, a4));              /* move.w (a4)+,(a0) */
            a4 += 2u;
        }
        if (b < 4)                                 /* lea -0x10(a4),a4 */
            a4 -= 0x10u;                           /* 0x033E3C 0x033E68 0x033E94 0x033EC0 */
    }

    a0 -= 8u;                                      /* 0x033EE2 subq.l #8,a0 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) |
              ((r->d[5] & 0xFFFFu) | 0xA00u);      /* 0x033EE4 ori.w #$a00,d5 */
    wr16(m, a0, (uint16_t)r->d[5]);                /* 0x033EE8 move.w d5,(a0) */
    a0 -= 4u;                                      /* 0x033EEA move.l d1,-(a0) */
    wr32(m, a0, r->d[1]);
    a0 -= 2u;                                      /* 0x033EEC move.w d4,-(a0) */
    wr16(m, a0, (uint16_t)r->d[4]);
    a0 -= 2u;                                      /* 0x033EEE move.w (a4),-(a0) */
    wr16(m, a0, rd16(m, a4));

    r->a[0] = a0;
    r->a[4] = a4;
    r->a[7] += 4u;                                 /* 0x033EF0 rts */
    return 0;
}
