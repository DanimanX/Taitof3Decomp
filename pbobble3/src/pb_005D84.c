/* ROM 0x005D84: test-menu main loop; yield at trap #5, draw window via Pb_005F96, navigate menu via Pb_006088, and dispatch via Pb_005DC2. */
#include "pb_auto.h"

int Pb_005D84(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0;
    uint32_t d0;
    int rc;

    switch (r->pc) {
    case 0x00005D84u: goto L_005D84;
    case 0x00005D86u: goto L_005D86;
    default: return -1;
    }

L_005D84:
    r->pc = 0x00005D84u;                            /* 0x005D84 trap #$5 */
    return 0;

L_005D86:
    a0 = rd32(m, a5 - 0x0562u);                     /* 0x005D86 movea.l -$562(a5), a0 */
    r->a[0] = a0;

    push_long(m, r, a0);                            /* 0x005D8A move.l a0, -(a7) */
    push_word(m, r, 0x0006u);                       /* 0x005D8C move.w #$6, -(a7) */
    push_word(m, r, 0x0009u);                       /* 0x005D90 move.w #$9, -(a7) */
    push_word(m, r, 0x000Fu);                       /* 0x005D94 move.w #$f, -(a7) */
    push_long(m, r, 0x00005D9Eu);                   /* 0x005D98 jsr $5f96.l */
    if ((rc = Pb_005F96(m, r)) < 0) return rc;
    r->a[7] += 10u;                                 /* 0x005D9E lea.l $a(a7), a7 */

    push_long(m, r, 0x00007532u);                   /* 0x005DA2 move.l #$7532, -(a7) */
    push_long(m, r, a0);                            /* 0x005DA8 move.l a0, -(a7) */
    push_word(m, r, 0x0005u);                       /* 0x005DAA move.w #$5, -(a7) */
    push_word(m, r, 0x0008u);                       /* 0x005DAE move.w #$8, -(a7) */
    push_word(m, r, 0x0007u);                       /* 0x005DB2 move.w #$7, -(a7) */
    push_long(m, r, 0x00005DBCu);                   /* 0x005DB6 jsr $6088.l */
    if ((rc = Pb_006088(m, r)) < 0) return rc;
    r->a[7] += 14u;                                 /* 0x005DBC lea.l $e(a7), a7 */

    d0 = r->d[0];                                   /* 0x005DC0 tst.l d0 */
    r->sr &= ~0x000Fu;
    if ((int32_t)d0 < 0) {
        r->sr |= 0x0008u;
    } else if (d0 == 0u) {
        r->sr |= 0x0004u;
    }

    if ((rc = Pb_005DC2(m, r)) < 0) return rc;      /* 0x005DC2 fall through into Pb_005DC2 */
    if ((int32_t)d0 >= 0) {
        r->pc = 0x00005D84u;                        /* Pb_005DC2 loops back to 0x005D84 trap #$5 */
    }
    return 0;
}
