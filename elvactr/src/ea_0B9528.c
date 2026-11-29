/* ROM 0x0B9528: bring up the mover block at (A2) with direction +1 (0x8000 in
 * +0x10 selects that variant), then join the shared arming body at 0x0B95E0:
 * the value is negated when the A5-0xAC4 flag is clear, stored as the speed in
 * +0x14, +0x18 is cleared, the position +0x04/+0x08 is seeded from A5-0xAC2 and
 * A5-0xAC0-0x10, and the 0x0B961A tick is hung on (A2). If the A5-0x85E lock
 * word is set, only D0 and +0x10 are written and the routine returns. */
#include "ea_auto.h"

int Ea_0B9528(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a2 = r->a[2];
    uint32_t sp = r->a[7];
    uint32_t d0;

    d0 = 1u;                                        /* 0x0B9528 moveq #$1,D0 */
    r->d[0] = d0;
    wr32(m, a2 + 0x10u, 0x00008000u);               /* 0x0B952A move.l #$8000,$10(A2) */
    /* 0x0B9532 bra.w $b95e0 -> shared body below */

    if (rd16(m, a5 - 0x085Eu) != 0u) {              /* 0x0B95E0 tst.w -$85e(A5) */
        r->a[7] = sp + 4u;                          /* 0x0B95E4 beq.b / 0x0B95E6 rts */
        return 0;
    }

    if (rd16(m, a5 - 0x0AC4u) == 0u)                /* 0x0B95E8 tst.w -$ac4(A5) */
        d0 = 0u - d0;                               /* 0x0B95EC bne.b / 0x0B95EE neg.l D0 */
    r->d[0] = d0;

    wr32(m, a2 + 0x14u, d0);                        /* 0x0B95F0 move.l D0,$14(A2) */
    wr16(m, a2 + 0x18u, 0u);                        /* 0x0B95F4 clr.w  $18(A2) */
    wr32(m, a2 + 0x04u, 0u);                        /* 0x0B95F8 clr.l  $4(A2) */
    wr32(m, a2 + 0x08u, 0u);                        /* 0x0B95FC clr.l  $8(A2) */
    wr16(m, a2 + 0x04u, rd16(m, a5 - 0x0AC2u));     /* 0x0B9600 move.w -$ac2(A5),$4(A2) */
    wr16(m, a2 + 0x08u, rd16(m, a5 - 0x0AC0u));     /* 0x0B9606 move.w -$ac0(A5),$8(A2) */
    wr16(m, a2 + 0x08u,                            /* 0x0B960C subi.w #$10,$8(A2) */
         (uint16_t)(rd16(m, a2 + 0x08u) - 0x10u));

    r->a[6] = 0x0B961Au;                            /* 0x0B9612 lea.l $b961a(pc),A6 */
    wr32(m, a2 + 0x00u, r->a[6]);                   /* 0x0B9616 move.l A6,(A2) */

    r->a[7] = sp + 4u;                              /* 0x0B9618 rts pops the return PC */
    return 0;
}
