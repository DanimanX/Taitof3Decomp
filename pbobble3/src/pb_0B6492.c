/* ROM 0x0B6492: copy 80-byte default high-score table from 0x0B64BC to (A0) and fill 0x41F570..0x41F6F5 with 0x9999. */
#include "pb_auto.h"

int Pb_0B6492(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = 0x000B64BCu;                      /* 0x0B6492 lea.l $b64bc.l, a1 */
    uint32_t a0 = r->a[0];
    uint16_t d0w = 4u;                              /* 0x0B6498 move.w #$4, d0 */

    for (;;) {
        wr32(m, a0, rd32(m, a1));                   /* 0x0B649C move.l (a1)+, (a0)+ */
        a1 += 4u; a0 += 4u;
        wr32(m, a0, rd32(m, a1));                   /* 0x0B649E move.l (a1)+, (a0)+ */
        a1 += 4u; a0 += 4u;
        wr32(m, a0, rd32(m, a1));                   /* 0x0B64A0 move.l (a1)+, (a0)+ */
        a1 += 4u; a0 += 4u;
        wr32(m, a0, rd32(m, a1));                   /* 0x0B64A2 move.l (a1)+, (a0)+ */
        a1 += 4u; a0 += 4u;
        d0w--;                                      /* 0x0B64A4 dbra d0, $b649c */
        if (d0w == 0xFFFFu) {
            break;
        }
    }

    a0 = 0x0041F570u;                               /* 0x0B64A8 lea.l $41f570.l, a0 */
    d0w = 0x00C2u;                                  /* 0x0B64AE move.w #$c2, d0 */
    for (;;) {
        wr16(m, a0, 0x9999u);                       /* 0x0B64B2 move.w #$9999, (a0)+ */
        a0 += 2u;
        d0w--;                                      /* 0x0B64B6 dbra d0, $b64b2 */
        if (d0w == 0xFFFFu) {
            break;
        }
    }

    r->d[0] = set_word(r->d[0], d0w);
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;                                  /* 0x0B64BA rts */
    return 0;
}
