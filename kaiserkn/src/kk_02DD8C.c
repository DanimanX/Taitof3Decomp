/* ROM 0x02DD8C: CPU fighter decision and action handlers. */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_02DD8C(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0002DDBCu: goto L_02DDBC;
    default: goto L_02DD8C;
    }

L_02DD8C:
    if ((int16_t)rd16(m, rd32(m, r->a[3] + 0x2Cu) + 1u) >= 0) {        /* 0x02DD8C tst.w ([$2c, a3], $1); 0x02DD94 bmi.b $2dda2 */
        if ((int16_t)rd16(m, rd32(m, r->a[3] + 0x30u) + 1u) >= 0) return leave(r, 0x0002D4D8u); /* 0x02DD96 tst.w ([$30, a3], $1); 0x02DD9E bpl.w $2d4d8 */
    }
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, r->a[2] + 1u);          /* 0x02DDA2 move.b $1(a2), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(r->d[0] & 3u);       /* 0x02DDA6 andi.b #$3, d0 */
    if ((uint8_t)r->d[0] != 0u) {                                      /* 0x02DDAA beq.b $2ddb0 */
        wr16(m, r->a[2] + 0x58u, 0u);                                  /* 0x02DDAC clr.w $58(a2) */
    }
    wr8(m, r->a[2] + 0x67u, 0xFFu);                                    /* 0x02DDB0 move.b #$ff, $67(a2) */
    push_long(m, r, 0x0002DDBCu);                                        /* 0x02DDB6 jsr $2a8a2.l */
    return leave(r, 0x0002A8A2u);
L_02DDBC:
    goto L_02DD8C;                                                     /* 0x02DDBC bra.b $2dd8c */
}
