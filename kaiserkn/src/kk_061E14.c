/* ROM 0x061E14: step and draw animated UI/HUD sprite slots 1 and 2 via 0x05FB8A. */
#include "kk_auto.h"

int Kk_061E14(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp;

    push_long(m, r, r->d[1]);                                      /* 0x061E14 movem.l d1,-(a7) */
    r->d[0] = 0x80010008u;                                         /* 0x061E18 move.l #$80010008,d0 */
    r->d[4] = 1u;                                                  /* 0x061E1E moveq #$1,d4 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0xFFu;                     /* 0x061E20 move.b #$ff,d1 */
    push_long(m, r, 0x00061E2Au);                                  /* 0x061E24 jsr $5fb8a.l */
    if (Kk_05FB8A(m, r) < 0) {
        return -1;
    }

    r->d[0] = 0x80020009u;                                         /* 0x061E2A move.l #$80020009,d0 */
    push_long(m, r, 0x00061E36u);                                  /* 0x061E30 jsr $5fb8a.l */
    if (Kk_05FB8A(m, r) < 0) {
        return -1;
    }

    sp = r->a[7];                                                  /* 0x061E36 movem.l (a7)+,d1 */
    r->d[1] = rd32(m, sp);
    r->a[7] = sp + 4u;
    r->a[7] += 4u;                                                 /* 0x061E3A rts */
    return 0;
}
