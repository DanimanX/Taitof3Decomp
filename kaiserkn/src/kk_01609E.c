/* ROM 0x01609E: fighter move code reached through the jump table at 0x0153B2: one entry per handler: 0x01609E
 * (animation 0x12), 0x0160B2 (animation 0x13). */
#include "kk_auto.h"

int Kk_01609E(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x0160B2u: goto L_0160B2;
    default: goto L_01609E;
    }
L_01609E:
    wr32(m, a2 + 0xB8u, 0u);                                           /* 0x01609E clr.l $b8(a2) */
    wr16(m, a2 + 0x10u, 0x000Au);                                      /* 0x0160A2 move.w #$a, $10(a2) */
    wr16(m, a2 + 0x5Au, 0x0012u);                                      /* 0x0160A8..0x0160AE move.w #$12, $5a(a2) ; jmp $605a.w */
    r->pc = 0x00605Au; return 0;
L_0160B2:
    wr32(m, a2 + 0xB8u, 0u);                                           /* 0x0160B2 clr.l $b8(a2) */
    wr16(m, a2 + 0x10u, 0x000Au);                                      /* 0x0160B6 move.w #$a, $10(a2) */
    wr16(m, a2 + 0x5Au, 0x0013u);                                      /* 0x0160BC..0x0160C2 move.w #$13, $5a(a2) ; jmp $605a.w */
    r->pc = 0x00605Au; return 0;
}
