/* ROM 0x05FD8E: (0x05FD8E is mid-instruction displacement word of 0x05FD8C bcc.w $5feae in 0x05FD84..0x05FDC6): decrement timer 0x41F84C, play sound 0x18 via Pb_003D04, decrement 0x41F84B, reset stage timers/state 0x0B and call 0x060412 on underflow, then branch to 0x05FEA6/0x05FEAE (segment-captured via injection). */
#include "pb_auto.h"

int Pb_05FD8E(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    switch (r->pc) {
    case 0x0005FD84u: goto L_05FD84;
    case 0x0005FDC2u: goto L_05FDC2;
    default: break;
    }

L_05FD84:
    {
        uint8_t v = rd8(m, 0x0041F84Cu);            /* 0x05FD84 subi.b #$1, $41f84c.l */
        wr8(m, 0x0041F84Cu, (uint8_t)(v - 1u));
        /* 0x05FD8E is mid-instruction (displacement word) of 0x05FD8C bcc.w $5feae */
        if (v != 0u) {                              /* 0x05FD8C bcc.w $5feae */
            r->pc = 0x0005FEAEu;
            return 0;
        }
    }

    push_word(m, r, 0x0018u);                       /* 0x05FD90 move.w #$18, -(a7) */
    push_long(m, r, 0x0005FD9Au);                   /* 0x05FD94 jsr $3d04.l */
    if ((rc = Pb_003D04(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 2u;                                  /* 0x05FD9A lea.l $2(a7), a7 */

    {
        uint8_t v = rd8(m, 0x0041F84Bu);            /* 0x05FD9E subi.b #$1, $41f84b.l */
        wr8(m, 0x0041F84Bu, (uint8_t)(v - 1u));
        if (v != 0u) {                              /* 0x05FDA6 bcc.w $5fea6 */
            r->pc = 0x0005FEA6u;
            return 0;
        }
    }

    wr16(m, 0x0041F7DAu, 0u);                       /* 0x05FDAA clr.w $41f7da.l */
    wr16(m, 0x0041F774u, 0u);                       /* 0x05FDB0 clr.w $41f774.l */
    wr16(m, 0x0041F772u, 0x000Bu);                  /* 0x05FDB6 move.w #$b, $41f772.l */
    push_long(m, r, 0x0005FDC2u);                   /* 0x05FDBE bsr.w $60412 */
    r->pc = 0x00060412u;
    return 0;

L_05FDC2:
    r->pc = 0x0005FEA6u;                            /* 0x05FDC2 bra.w $5fea6 */
    return 0;
}
