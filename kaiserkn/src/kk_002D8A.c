/* ROM 0x002D8A: shared routine (was private in 3 files) */
#include "kk_auto.h"

/* ROM 0x002C92: save A0-A1 on caller stack and find a free DMA slot at A5-0x28C. */
static int sKk_002C92(const f3mem_t *m, f3regs_t *r)
{
    uint32_t ret = rd32(m, r->a[7]);                               /* 0x002C92 move.l (a7)+,d1 */
    uint32_t a0 = r->a[5] - 0x028Cu;                               /* 0x002C9A lea.l -$28c(a5),a0 */
    uint16_t cnt = 15u;                                            /* 0x002C9E moveq #$f,d1 */
    int found = 0;

    r->a[7] -= 4u;                                                 /* 0x002C94 movem.l a0-a1,-(a7) */
    wr32(m, r->a[7] + 0u, r->a[0]);
    wr32(m, r->a[7] + 4u, r->a[1]);
    push_long(m, r, ret);                                          /* 0x002C98 move.l d1,-(a7) */

    do {
        if (rd32(m, a0) == 0u) {                                   /* 0x002CA0 tst.l (a0) ; 0x002CA2 beq.b $2cac */
            found = 1;
            break;
        }
        a0 += 0x12u;                                               /* 0x002CA4 lea.l $12(a0),a0 */
    } while (cnt-- != 0u);                                         /* 0x002CA8 dbra d1,$2ca0 */

    r->a[0] = a0;
    r->d[1] = cnt;                                                 /* moveq #$f,d1 cleared the high word */
    r->a[7] += 4u;                                                 /* 0x002CAC rts */
    return found ? 0 : 1;
}

/* ROM 0x002D8A: queue an unpacked-RGB palette upload (handler 0x002EF4) from A0 to A1, count D0; returns 0 on success (Z=1). */
int Kk_002D8A(const f3mem_t *m, f3regs_t *r)
{
    int z_neq;
    push_long(m, r, 0x00002D8Eu);                                  /* 0x002D8A jsr $2c92(pc) */
    z_neq = sKk_002C92(m, r);
    if (z_neq != 0) {                                              /* 0x002D8E bne.w $2c8c */
        /* 0x002C8C */
        r->a[0] = rd32(m, r->a[7] + 0u);
        r->a[1] = rd32(m, r->a[7] + 4u);
        r->a[7] += 12u;
        return 1;
    }
    r->a[1] = 0x00002EF4u;                                         /* 0x002D92 lea.l $2ef4(pc),a1 ; 0x002D96 bra.w $2c70 */
    wr32(m, r->a[0] + 6u, r->d[0]);                                /* 0x002C70 move.l d0,$6(a0) */
    wr32(m, r->a[0] + 0xAu, rd32(m, r->a[7] + 0u));                /* 0x002C74 move.l (a7),$a(a0) */
    wr32(m, r->a[0] + 0xEu, rd32(m, r->a[7] + 4u));                /* 0x002C78 move.l $4(a7),$e(a0) */
    push_long(m, r, 0x00002C80u);                                  /* 0x002C7E bsr.b $2cae */
    Kk_002CAE(m, r);
    wr32(m, r->a[0] - 4u, r->a[1]);                                /* 0x002C80 move.l a1,-$4(a0) */
    r->d[1] = 0u;                                                  /* 0x002C84 moveq #$0,d1 */
    r->a[1] = rd32(m, r->a[7] + 4u);                               /* 0x002C86..0x002C88 */
    r->a[7] += 12u;                                                /* 0x002C8A rts */
    return 0;
}
