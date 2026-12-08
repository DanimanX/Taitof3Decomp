/* ROM 0x034918: sprite-record builder reading the table upwards only (no lea
 * rewinds): five 3-entry groups, the last with 2, so 14 records of 8 bytes are
 * emitted walking A0 down; the first command 0x7700 is stored at the entry A0
 * with no subq. Ends with D5 |= 0xB00 as the last command, then long D1, word
 * D4 and a word read at (A4) without advancing. A4 ends at entry+0x1C, A0 at
 * entry-0xE8. */
#include "gl_auto.h"

int Gl_034918(const f3mem_t *m, f3regs_t *r)
{
    static const uint16_t cmd[5][3] = {
        { 0x7700, 0x7F00, 0xCF00 },                /* 0x034918 0x034922 0x03492C */
        { 0x7F00, 0x7F00, 0xCF00 },                /* 0x034936 0x034940 0x03494A */
        { 0x7F00, 0x7F00, 0xCF00 },                /* 0x034954 0x03495E 0x034968 */
        { 0x7F00, 0x7F00, 0xCF00 },                /* 0x034972 0x03497C 0x034986 */
        { 0x7F00, 0x7F00, 0x0000 }                 /* 0x034990 0x03499A */
    };
    uint32_t a0 = r->a[0];
    uint32_t a4 = r->a[4];
    int b, i, n;

    for (b = 0; b < 5; b++) {
        n = (b == 4) ? 2 : 3;
        for (i = 0; i < n; i++) {
            if (b != 0 || i != 0)                  /* 0x03491C: no subq on the first */
                a0 -= 8u;                          /* subq.l #8,a0 */
            wr16(m, a0, cmd[b][i]);                /* move.w #imm,(a0) */
            a0 -= 8u;                              /* subq.l #8,a0 */
            wr16(m, a0, rd16(m, a4));              /* move.w (a4)+,(a0) */
            a4 += 2u;
        }
    }

    a0 -= 8u;                                      /* 0x0349A2 subq.l #8,a0 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) |
              ((r->d[5] & 0xFFFFu) | 0xB00u);      /* 0x0349A4 ori.w #$b00,d5 */
    wr16(m, a0, (uint16_t)r->d[5]);                /* 0x0349A8 move.w d5,(a0) */
    a0 -= 4u;                                      /* 0x0349AA move.l d1,-(a0) */
    wr32(m, a0, r->d[1]);
    a0 -= 2u;                                      /* 0x0349AC move.w d4,-(a0) */
    wr16(m, a0, (uint16_t)r->d[4]);
    a0 -= 2u;                                      /* 0x0349AE move.w (a4),-(a0) */
    wr16(m, a0, rd16(m, a4));

    r->a[0] = a0;
    r->a[4] = a4;
    r->a[7] += 4u;                                 /* 0x0349B0 rts */
    return 0;
}
