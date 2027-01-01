/* ROM 0x092048: draw sprite 0x017E24 at (104, 100) via Pb_002A70 and, if A5+0x2FD0 == 0, draw sprite list 0x09208E via Pb_08A93C. */
#include "pb_auto.h"

int Pb_092048(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    push_word(m, r, 0u);                            /* 0x092048 move.w #$0, -(a7) */
    push_word(m, r, 0x01A9u);                       /* 0x09204C move.w #$1a9, -(a7) */
    push_word(m, r, 0x0064u);                       /* 0x092050 move.w #$64, -(a7) */
    push_word(m, r, 0x0068u);                       /* 0x092054 move.w #$68, -(a7) */
    push_word(m, r, 0u);                            /* 0x092058 move.w #$0, -(a7) */
    push_long(m, r, 0x00017E24u);                   /* 0x09205C move.l #$17e24, -(a7) */
    push_long(m, r, 0x00092068u);                   /* 0x092062 jsr $2a70.l */
    if ((rc = Pb_002A70(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 0x0Eu;                               /* 0x092068 lea.l $e(a7), a7 */

    if (rd8(m, r->a[5] + 0x2FD0u) == 0u) {          /* 0x09206C tst.b $2fd0(a5) ; 0x092070 bne.w $9208c */
        push_word(m, r, 0u);                        /* 0x092074 move.w #$0, -(a7) */
        push_word(m, r, 0u);                        /* 0x092078 move.w #$0, -(a7) */
        push_long(m, r, 0x0009208Eu);               /* 0x09207C move.l #$9208e, -(a7) */
        push_long(m, r, 0x00092088u);               /* 0x092082 jsr $8a93c.l */
        if ((rc = Pb_08A93C(m, r)) < 0) {
            return rc;
        }
        r->a[7] += 8u;                              /* 0x092088 lea.l $8(a7), a7 */
    }

    r->a[7] += 4u;                                  /* 0x09208C rts */
    return 0;
}
