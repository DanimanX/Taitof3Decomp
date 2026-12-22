/* ROM 0x002CD8: populate DMA slot at A0 (caller tail with saved A0/A1/D1 on stack), assign sequence ID via 0x002CAE, and return to caller's caller. */
#include "kk_auto.h"

/* ROM 0x002CAE: advance A0 by 4 and assign next non-zero sequence ID from A5-0x16C. */
static int sKk_002CAE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d1w = (uint16_t)(rd16(m, a5 - 0x016Cu) + 1u);         /* 0x002CB0..0x002CB4 move.w -$16c(a5),d1 ; addq.w #$1,d1 */

    r->a[0] += 4u;                                                 /* 0x002CAE addq.l #$4,a0 */
    if (d1w == 0u) {                                               /* 0x002CB6 bne.b $2cba */
        r->d[1] = 1u;                                              /* 0x002CB8 moveq #$1,d1 */
        d1w = 1u;
    } else {
        r->d[1] = set_word(r->d[1], d1w);
    }
    wr16(m, a5 - 0x016Cu, d1w);                                    /* 0x002CBA move.w d1,-$16c(a5) */
    wr16(m, r->a[0], d1w);                                         /* 0x002CBE move.w d1,(a0) */
    r->a[7] += 4u;                                                 /* 0x002CC0 rts */
    return 0;
}

int Kk_002CD8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    wr32(m, r->a[0] + 6u, r->d[0]);                                /* 0x002CD8 move.l d0,$6(a0) */
    wr32(m, r->a[0] + 0x0Au, rd32(m, sp + 8u));                    /* 0x002CDC move.l $8(a7),$a(a0) */
    wr32(m, r->a[0] + 0x0Eu, rd32(m, sp + 4u));                    /* 0x002CE2 move.l $4(a7),$e(a0) */

    push_long(m, r, 0x00002CEAu);                                  /* 0x002CE8 bsr.b $2cae */
    sKk_002CAE(m, r);

    wr32(m, r->a[0] - 4u, r->a[1]);                                /* 0x002CEA move.l a1,-$4(a0) */
    r->sr = (r->sr & 0xFFF0u) | 0x0004u;                           /* 0x002CEE cmp.w d1,d1 (Z=1: queued) */
    r->a[7] = sp + 4u;                                             /* 0x002CF0 addq.l #$4,a7 */
    r->a[1] = rd32(m, r->a[7]);                                    /* 0x002CF2 movea.l (a7)+,a1 */
    r->a[7] += 4u;
    r->d[1] = rd32(m, r->a[7]);                                    /* 0x002CF4 movem.l (a7)+,d1 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                                 /* 0x002CF8 rts */
    return 0;
}
