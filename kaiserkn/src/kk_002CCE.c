/* ROM 0x002CCE: shared routine (was private in 14 files) */
#include "kk_auto.h"

/* ROM 0x002C92: save A0-A1 below return address and find a free slot in A5-0x28C (returns 1 if found). */
static int sKk_002C92(const f3mem_t *m, f3regs_t *r)
{
    uint32_t ret = rd32(m, r->a[7]);                               /* 0x002C92 move.l (a7)+,d1 */
    uint32_t a0;
    uint16_t cnt;

    r->a[7] += 4u;
    r->a[7] -= 8u;                                                 /* 0x002C94 movem.l a0-a1,-(a7) */
    wr32(m, r->a[7] + 0u, r->a[0]);
    wr32(m, r->a[7] + 4u, r->a[1]);
    push_long(m, r, ret);                                          /* 0x002C98 move.l d1,-(a7) */

    a0 = r->a[5] - 0x028Cu;                                        /* 0x002C9A lea.l -$28c(a5),a0 */
    cnt = 0x000Fu;                                                 /* 0x002C9E moveq #$f,d1 */

    for (;;) {
        if (rd32(m, a0) == 0u) {                                   /* 0x002CA0 tst.l (a0) ; 0x002CA2 beq.b $2cac */
            r->a[0] = a0;
            r->d[1] = cnt;
            r->a[7] += 4u;                                         /* 0x002CAC rts */
            return 1;
        }
        a0 += 0x12u;                                               /* 0x002CA4 lea.l $12(a0),a0 */
        cnt = (uint16_t)(cnt - 1u);                                /* 0x002CA8 dbra d1,$2ca0 */
        if (cnt == 0xFFFFu) {
            break;
        }
    }

    r->a[0] = a0;
    r->d[1] = cnt;
    r->a[7] += 4u;                                                 /* 0x002CAC rts */
    return 0;
}

/* ROM 0x002CCE: queue DMA slot into A5-0x28C with handler 0x002DE2. */
int Kk_002CCE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    push_long(m, r, r->d[1]);                                      /* 0x002CCE move.l d1,-(a7) */
    push_long(m, r, 0x00002CD2u);                                  /* 0x002CD0 bsr.b $2c92 */
    if (!sKk_002C92(m, r)) {                                       /* 0x002CD2 bne.b $2cfa */
        /* 0x002CFA */
        r->a[0] = rd32(m, r->a[7] + 0u);
        r->a[1] = rd32(m, r->a[7] + 4u);
        r->d[1] = rd32(m, r->a[7] + 8u);
        r->a[7] = sp + 4u;
        return 0;
    }

    r->a[1] = 0x00002DE2u;                                         /* 0x002CD4 lea.l $2de2(pc),a1 */
    wr32(m, r->a[0] + 6u, r->d[0]);                                /* 0x002CD8 move.l d0,$6(a0) */
    wr32(m, r->a[0] + 0x0Au, rd32(m, r->a[7] + 8u));               /* 0x002CDC move.l $8(a7),$a(a0) */
    wr32(m, r->a[0] + 0x0Eu, rd32(m, r->a[7] + 4u));               /* 0x002CE2 move.l $4(a7),$e(a0) */
    push_long(m, r, 0x00002CEAu);                                  /* 0x002CE8 bsr.b $2cae */
    Kk_002CAE(m, r);
    wr32(m, r->a[0] - 4u, r->a[1]);                                /* 0x002CEA move.l a1,-$4(a0) */
    r->a[7] += 4u;                                                 /* 0x002CF0 addq.l #$4,a7 */
    r->a[1] = rd32(m, r->a[7]);                                    /* 0x002CF2 movea.l (a7)+,a1 */
    r->d[1] = rd32(m, r->a[7] + 4u);                               /* 0x002CF4 movem.l (a7)+,d1 */
    r->a[7] = sp + 4u;                                             /* 0x002CF8 rts */
    return 0;
}
