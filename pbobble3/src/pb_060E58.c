/* ROM 0x060E58: UNVERIFIED (dead code in unver_ok.tsv, inj.py gives 0 pairs; calls mid-instruction 0x000D4A): link frame, load stack args into A0/D0-D2 and A1=0x060ED6, call 0x000D4A, and return A0 in D0. */
#include "pb_auto.h"

int Pb_060E58(const f3mem_t *m, f3regs_t *r)
{
    uint32_t save_sp;
    uint32_t a6;

    push_long(m, r, r->a[6]);                           /* 0x060E58 link.w a6, #$0 */
    a6 = r->a[7];
    r->a[6] = a6;

    save_sp = r->a[7] - 16u;                            /* 0x060E5C movem.l d1-d2/a0-a1, -(a7) */
    r->a[7] = save_sp;
    wr32(m, save_sp + 0u, r->d[1]);
    wr32(m, save_sp + 4u, r->d[2]);
    wr32(m, save_sp + 8u, r->a[0]);
    wr32(m, save_sp + 12u, r->a[1]);

    r->a[0] = rd32(m, a6 + 0x08u);                      /* 0x060E60 movea.l $8(a6), a0 */
    r->d[0] = rd32(m, a6 + 0x0Cu);                      /* 0x060E64 move.l $c(a6), d0 */
    r->d[1] = rd32(m, a6 + 0x10u);                      /* 0x060E68 move.l $10(a6), d1 */
    r->d[2] = rd32(m, a6 + 0x14u);                      /* 0x060E6C move.l $14(a6), d2 */
    r->a[1] = 0x00060ED6u;                              /* 0x060E70 lea.l $60ed6(pc), a1 */

    push_long(m, r, 0x00060E78u);                       /* 0x060E74 jsr $d4a.w */
    r->pc = 0x00000D4Au;                                /* 0x000D4A is mid-instruction ($8801) of 0x000D48 lea.l $1(a0, a0.l), a0 */
    return 0;

    r->d[0] = r->a[0];                                  /* 0x060E78 move.l a0, d0 */

    r->d[1] = rd32(m, r->a[7] + 0u);                    /* 0x060E7A movem.l (a7)+, d1-d2/a0-a1 */
    r->d[2] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[1] = rd32(m, r->a[7] + 12u);
    r->a[7] += 16u;

    r->a[7] = r->a[6];                                  /* 0x060E7E unlk a6 */
    r->a[6] = rd32(m, r->a[7]);
    r->a[7] += 4u;

    r->a[7] += 4u;                                      /* 0x060E80 rts */
    return 0;
}
