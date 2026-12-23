/* ROM 0x00265E: fill the first and the last 8 words of 28 rows of the map at 0x61C050 with tile 2. Nothing known calls it.
 * Entries: 0x00265E, 0x00268C (a second rts that nothing reaches) */
#include "kk_auto.h"

static int rts(const f3mem_t *m, f3regs_t *r)
{
    r->pc = rd32(m, r->a[7]);
    r->a[7] += 4u;
    return 0;
}

int Kk_00265E(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc == 0x00268Cu)
        return rts(m, r);                                            /* 0x00268C rts */
    r->a[0] = 0x61C050u;                                             /* 0x00265E lea.l $61c050.l, a0 */
    r->d[0] = 0x1Bu;                                                 /* 0x002664 moveq #$1b, d0 */
    r->d[1] = 0x20002u;                                              /* 0x002666 move.l #$20002, d1 */
    do {
        r->a[1] = r->a[0];                                           /* 0x00266C lea.l (a0), a1 */
        wr32(m, r->a[1], r->d[1]);                                   /* 0x00266E move.l d1, (a1)+ */
        wr32(m, r->a[1] + 4u, r->d[1]);                              /* 0x002670 move.l d1, (a1)+ */
        wr32(m, r->a[1] + 8u, r->d[1]);                              /* 0x002672 move.l d1, (a1)+ */
        wr32(m, r->a[1] + 12u, r->d[1]);                             /* 0x002674 move.l d1, (a1)+ */
        r->a[1] = r->a[0] + 0x30u - 16u;                             /* 0x002676 lea.l $30(a0), a1 */
        wr32(m, r->a[1] + 12u, r->d[1]);                             /* 0x00267A move.l d1, -(a1) */
        wr32(m, r->a[1] + 8u, r->d[1]);                              /* 0x00267C move.l d1, -(a1) */
        wr32(m, r->a[1] + 4u, r->d[1]);                              /* 0x00267E move.l d1, -(a1) */
        wr32(m, r->a[1], r->d[1]);                                   /* 0x002680 move.l d1, -(a1) */
        r->a[0] += 0x80u;                                            /* 0x002682 lea.l $80(a0), a0 */
        r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));       /* 0x002686 dbra d0, $266c */
    } while ((uint16_t)r->d[0] != 0xFFFFu);
    return rts(m, r);                                                /* 0x00268A rts */
}
