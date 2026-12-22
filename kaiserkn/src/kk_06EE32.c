/* ROM 0x06EE32: check the 3 bytes at A0 against the null-terminated table of banned 4-byte words at 0x06EE6C ("SEX", "KKK");
 * D0.b = 0 if one matches, 0xFF otherwise. */
#include "kk_auto.h"

int Kk_06EE32(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1;
    uint8_t d0b, d1b, d2b;

    r->a[7] -= 12u;                                                /* 0x06EE32 movem.l a0-a2,-(a7) */
    wr32(m, r->a[7] + 0u, r->a[0]);
    wr32(m, r->a[7] + 4u, r->a[1]);
    wr32(m, r->a[7] + 8u, r->a[2]);

    a1 = 0x0006EE6Cu;                                              /* 0x06EE36 lea.l $6ee6c(pc),a1 */
    d0b = rd8(m, r->a[0]);                                         /* 0x06EE3A move.b (a0),d0 */
    d1b = rd8(m, r->a[0] + 1u);                                    /* 0x06EE3C move.b $1(a0),d1 */
    d2b = rd8(m, r->a[0] + 2u);                                    /* 0x06EE40 move.b $2(a0),d2 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1b;
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | d2b;

    for (;;) {
        if (rd32(m, a1) == 0u) {                                   /* 0x06EE44..0x06EE46 tst.l (a1) ; beq.b $6ee62 */
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0xFFu;             /* 0x06EE62 move.b #$ff,d0 */
            break;
        }
        if (rd8(m, a1) == d0b && rd8(m, a1 + 1u) == d1b && rd8(m, a1 + 2u) == d2b) { /* 0x06EE48..0x06EE56 */
            r->d[0] &= 0xFFFFFF00u;                                /* 0x06EE58 clr.b d0 */
            break;                                                 /* 0x06EE5A bra.b $6ee66 */
        }
        a1 += 4u;                                                  /* 0x06EE5C addq.w #$4,a1 ; 0x06EE5E bra.w $6ee44 */
    }

    r->a[0] = rd32(m, r->a[7] + 0u);                               /* 0x06EE66 movem.l (a7)+,a0-a2 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[2] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    r->a[7] += 4u;                                                 /* 0x06EE6A rts */
    return 0;
}
