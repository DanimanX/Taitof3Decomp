/* ROM 0x033EF2: sprite-record builder over 3-entry groups: A4 starts at -6,
 * every group reads three words with (A4)+ and rewinds 0xC, so 14 records of
 * 8 bytes are emitted walking A0 down (last group 2 entries). Ends with
 * D5 |= 0xA00 as the last command, then long D1, word D4 and a word read at
 * (A4) without advancing. A4 ends at entry-0x1A, A0 at entry-0xF0. */
#include "gl_auto.h"

int Gl_033EF2(const f3mem_t *m, f3regs_t *r)
{
    static const uint16_t cmd[5][3] = {
        { 0x7600, 0x7E00, 0xCE00 },                /* 0x033EF6 0x033F00 0x033F0A */
        { 0x7E00, 0x7E00, 0xCE00 },                /* 0x033F18 0x033F22 0x033F2C */
        { 0x7E00, 0x7E00, 0xCE00 },                /* 0x033F3A 0x033F44 0x033F4E */
        { 0x7E00, 0x7E00, 0xCE00 },                /* 0x033F5C 0x033F66 0x033F70 */
        { 0x7E00, 0x7E00, 0x0000 }                 /* 0x033F7E 0x033F88 */
    };
    uint32_t a0 = r->a[0];
    uint32_t a4 = r->a[4] - 6u;                    /* 0x033EF2 subq.l #6,a4 */
    int b, i, n;

    for (b = 0; b < 5; b++) {                      /* 0x033EF4 .. 0x033F8E */
        n = (b == 4) ? 2 : 3;
        for (i = 0; i < n; i++) {
            a0 -= 8u;                              /* subq.l #8,a0 */
            wr16(m, a0, cmd[b][i]);                /* move.w #imm,(a0) */
            a0 -= 8u;                              /* subq.l #8,a0 */
            wr16(m, a0, rd16(m, a4));              /* move.w (a4)+,(a0) */
            a4 += 2u;
        }
        if (b < 4)                                 /* lea -0xc(a4),a4 */
            a4 -= 0xCu;                            /* 0x033F12 0x033F34 0x033F56 0x033F78 */
    }

    a0 -= 8u;                                      /* 0x033F90 subq.l #8,a0 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) |
              ((r->d[5] & 0xFFFFu) | 0xA00u);      /* 0x033F92 ori.w #$a00,d5 */
    wr16(m, a0, (uint16_t)r->d[5]);                /* 0x033F96 move.w d5,(a0) */
    a0 -= 4u;                                      /* 0x033F98 move.l d1,-(a0) */
    wr32(m, a0, r->d[1]);
    a0 -= 2u;                                      /* 0x033F9A move.w d4,-(a0) */
    wr16(m, a0, (uint16_t)r->d[4]);
    a0 -= 2u;                                      /* 0x033F9C move.w (a4),-(a0) */
    wr16(m, a0, rd16(m, a4));

    r->a[0] = a0;
    r->a[4] = a4;
    r->a[7] += 4u;                                 /* 0x033F9E rts */
    return 0;
}
