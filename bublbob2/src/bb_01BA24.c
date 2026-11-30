/* ROM 0x01BA24: run the script step (0x01B34E) of each of the 16 enemies at
 * A5-0x3EB8 (0x80 apart) that is alive (bit 7) and not frozen (bit 4 of +2);
 * while A5+0x1F9 is set only those not hit (+0x3E == 0). d0/a0 are saved
 * and restored; d1 ends at 0xFFFF. */
#include "bb_auto.h"

int Bb_01BA24(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp = r->a[7], a0 = a5 - 0x3EB8u;
    uint32_t sv0 = r->d[0], sva0 = r->a[0];
    int i;

    wr32(m, sp - 8u, sv0); wr32(m, sp - 4u, sva0); /* 0x01BA24 movem.l d0/a0,-(a7) */
    r->a[7] = sp - 8u;
    for (i = 0x0F; i >= 0; i--) {              /* 0x01BA2C move.w #$f,d1 ... dbra */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)i;
        if ((rd8(m, a0) & 0x80u) && !(rd8(m, a0 + 2u) & 0x10u) && /* 0x01BA30 / 0x01BA36 */
            (rd8(m, a5 + 0x1F9u) == 0u || rd16(m, a0 + 0x3Eu) == 0u)) { /* 0x01BA3E / 0x01BA44 */
            r->a[0] = a0;
            r->a[7] -= 4u; wr32(m, r->a[7], a0); /* 0x01BA4A pea (a0) */
            push_long(m, r, 0x0001BA52u);      /* 0x01BA4C jsr 0x01B34E */
            Bb_01B34E(m, r);
            r->a[7] += 4u;                     /* 0x01BA52 */
        }
        a0 += 0x80u;                           /* 0x01BA56 */
    }
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0xFFFFu;
    r->d[0] = sv0; r->a[0] = sva0;             /* 0x01BA5E movem.l (a7)+ */
    r->a[7] = sp + 4u;                         /* 0x01BA62 rts */
    return 0;
}
