/* ROM 0x033FA0: sprite-record builder over 2-entry groups: A4 starts at -4 and
 * steps back 8 bytes after each group, so 9 records of 8 bytes are emitted
 * walking A0 down (last group 1 entry, no step). Ends with D5 |= 0xA00 as the
 * last command, then long D1, word D4 and a word read at (A4) without
 * advancing. A4 ends at entry-0x12, A0 at entry-0xA0. */
#include "gl_auto.h"

int Gl_033FA0(const f3mem_t *m, f3regs_t *r)
{
    static const uint16_t cmd[5][2] = {
        { 0x7600, 0xCE00 },                        /* 0x033FA4 0x033FAE */
        { 0x7E00, 0xCE00 },                        /* 0x033FBA 0x033FC4 */
        { 0x7E00, 0xCE00 },                        /* 0x033FD0 0x033FDA */
        { 0x7E00, 0xCE00 },                        /* 0x033FE6 0x033FF0 */
        { 0x7E00, 0x0000 }                         /* 0x033FFC */
    };
    uint32_t a0 = r->a[0];
    uint32_t a4 = r->a[4] - 4u;                    /* 0x033FA0 subq.l #4,a4 */
    int b, i, n;

    for (b = 0; b < 5; b++) {                      /* 0x033FA2 .. 0x034002 */
        n = (b == 4) ? 1 : 2;
        for (i = 0; i < n; i++) {
            a0 -= 8u;                              /* subq.l #8,a0 */
            wr16(m, a0, cmd[b][i]);                /* move.w #imm,(a0) */
            a0 -= 8u;                              /* subq.l #8,a0 */
            wr16(m, a0, rd16(m, a4));              /* move.w (a4)+,(a0) */
            a4 += 2u;
        }
        if (b < 4)                                 /* 0x033FB6 0x033FCC 0x033FE2 0x033FF8 */
            a4 -= 8u;                              /* subq.l #8,a4 */
    }

    a0 -= 8u;                                      /* 0x034004 subq.l #8,a0 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) |
              ((r->d[5] & 0xFFFFu) | 0xA00u);      /* 0x034006 ori.w #$a00,d5 */
    wr16(m, a0, (uint16_t)r->d[5]);                /* 0x03400A move.w d5,(a0) */
    a0 -= 4u;                                      /* 0x03400C move.l d1,-(a0) */
    wr32(m, a0, r->d[1]);
    a0 -= 2u;                                      /* 0x03400E move.w d4,-(a0) */
    wr16(m, a0, (uint16_t)r->d[4]);
    a0 -= 2u;                                      /* 0x034010 move.w (a4),-(a0) */
    wr16(m, a0, rd16(m, a4));

    r->a[0] = a0;
    r->a[4] = a4;
    r->a[7] += 4u;                                 /* 0x034012 rts */
    return 0;
}
