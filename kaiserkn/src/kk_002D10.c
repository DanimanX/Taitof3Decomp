/* ROM 0x002D10: allocate a free 0x12-byte DMA slot at A5-0x28C (via 0x002C92) for handler 0x002DBA and fill it via Kk_002CD8. */
#include "kk_auto.h"

/* ROM 0x002C92: save A0-A1 on stack and scan 16 slots of 0x12 bytes at A5-0x28C for a zero long; returns Z=1 if found, Z=0 if full. */
static int sKk_002C92(const f3mem_t *m, f3regs_t *r)
{
    uint32_t ret = rd32(m, r->a[7]);               /* 0x002C92 move.l (a7)+,d1 */
    uint32_t a0 = r->a[5] - 0x028Cu;               /* 0x002C9A lea.l -$28c(a5),a0 */
    uint16_t cnt = 0x000Fu;                        /* 0x002C9E moveq #$f,d1 */
    int found = 0;

    r->a[7] += 4u;
    r->d[1] = ret;
    push_long(m, r, r->a[1]);                      /* 0x002C94 movem.l a0-a1,-(a7) */
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[1]);                      /* 0x002C98 move.l d1,-(a7) */

    r->d[1] = cnt;
    for (;;) {
        if (rd32(m, a0) == 0u) {                   /* 0x002CA0..0x002CA2 tst.l (a0) ; beq.b $2cac */
            found = 1;
            break;
        }
        a0 += 0x12u;                               /* 0x002CA4 lea.l $12(a0),a0 */
        cnt = (uint16_t)(cnt - 1u);                /* 0x002CA8 dbra d1,$2ca0 */
        r->d[1] = set_word(r->d[1], cnt);
        if (cnt == 0xFFFFu) {
            break;
        }
    }

    r->a[0] = a0;
    r->sr = (uint16_t)((r->sr & ~0x0004u) | (found ? 0x0004u : 0u));
    r->a[7] += 4u;                                 /* 0x002CAC rts */
    return found;
}

int Kk_002D10(const f3mem_t *m, f3regs_t *r)
{
    int found;

    push_long(m, r, r->d[1]);                      /* 0x002D10 move.l d1,-(a7) */
    push_long(m, r, 0x00002D16u);                  /* 0x002D12 jsr $2c92(pc) */
    found = sKk_002C92(m, r);
    if (!found) {                                  /* 0x002D16 bne.b $2cfa */
        r->a[0] = rd32(m, r->a[7]);                /* 0x002CFA movem.l (a7)+,a0-a1 */
        r->a[7] += 4u;
        r->a[1] = rd32(m, r->a[7]);
        r->a[7] += 4u;
        r->d[1] = rd32(m, r->a[7]);                /* 0x002CFE movem.l (a7)+,d1 */
        r->a[7] += 4u;
        r->a[7] += 4u;                             /* 0x002D02 rts */
        return 0;
    }

    r->a[1] = 0x00002DBAu;                         /* 0x002D18 lea.l $2dba(pc),a1 */
    return Kk_002CD8(m, r);                        /* 0x002D1C bra.b $2cd8 */
}
