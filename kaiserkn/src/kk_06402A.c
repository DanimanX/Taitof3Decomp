/* ROM 0x06402A: allocate palette fade slot via 0x0028AA for ROM table 0x000A2780. */
#include "kk_auto.h"

int Kk_06402A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    r->a[7] = sp - 12u;                                            /* 0x06402A movem.l d0-d1/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->a[0]);

    r->d[0] = 0x03C0001Fu;                                         /* 0x06402E move.l #$3c0001f,d0 */
    r->d[1] = 0x300C0010u;                                         /* 0x064034 move.l #$300c0010,d1 */
    r->a[0] = 0x000A2000u + 0x0780u;                               /* 0x06403A..0x064040 lea.l $a2000.l,a0 ; adda.w #$780,a0 */

    push_long(m, r, 0x0006404Au);                                  /* 0x064044 jsr $28aa.l */
    if (Kk_0028AA(m, r) < 0) {
        return -1;
    }

    r->d[0] = rd32(m, r->a[7] + 0u);                               /* 0x06404A movem.l (a7)+,d0-d1/a0 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[7] = sp + 4u;                                             /* 0x06404E rts */
    return 0;
}
