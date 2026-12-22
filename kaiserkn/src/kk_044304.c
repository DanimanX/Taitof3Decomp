/* ROM 0x044304: load sprite params from A6+6..12 and timer A6+14, call Kk_04419A to draw, decrement timer A6+14 by 0x10, and return while non-negative. */
#include "kk_auto.h"

int Kk_044304(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint16_t timer;
    int rc;

    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a6 + 0x06u);    /* 0x044304 movem.w $6(a6),d0/d2-d3/d5 */
    r->d[2] = (uint32_t)(int32_t)(int16_t)rd16(m, a6 + 0x08u);
    r->d[3] = (uint32_t)(int32_t)(int16_t)rd16(m, a6 + 0x0Au);
    r->d[5] = (uint32_t)(int32_t)(int16_t)rd16(m, a6 + 0x0Cu);

    timer = rd16(m, a6 + 0x0Eu);                                   /* 0x04430A move.w $e(a6),d4 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | timer;

    push_long(m, r, 0x00044312u);                                  /* 0x04430E jsr $4419a(pc) */
    rc = Kk_04419A(m, r);
    if (rc < 0) {
        return rc;
    }

    timer = rd16(m, a6 + 0x0Eu);                                   /* 0x044312 subi.w #$10,$e(a6) */
    wr16(m, a6 + 0x0Eu, (uint16_t)(timer - 0x0010u));
    if (timer >= 0x0010u) {                                        /* 0x044318 bcc.b $442e4 */
        r->a[7] += 4u;                                             /* 0x0442E4 rts */
        return 0;
    }

    wr32(m, a6, 0x00044324u);                                      /* 0x04431A move.l #$44324,(a6) */
    wr16(m, a6 + 0x0Eu, 0u);                                       /* 0x044320 clr.w $e(a6) */
    return Kk_044324(m, r);                                        /* falls into 0x44324 */
}
