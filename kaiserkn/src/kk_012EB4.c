/* ROM 0x012EB4: fighter move code reached through the jump table at 0x012392: one entry per handler: 0x012EB4
 * (animation 0x12), 0x012EC8 (animation 0x13). */
#include "kk_auto.h"

int Kk_012EB4(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x012EC8u: goto L_012EC8;
    default: goto L_012EB4;
    }
L_012EB4:
    wr32(m, a2 + 0xB8u, 0u);                                           /* 0x012EB4 clr.l $b8(a2) */
    wr16(m, a2 + 0x5Au, 0x0012u);                                      /* 0x012EB8 move.w #$12, $5a(a2) */
    wr16(m, a2 + 0x10u, 0x000Au);                                      /* 0x012EBE..0x012EC4 move.w #$a, $10(a2) ; jmp $605a.w */
    r->pc = 0x00605Au; return 0;
L_012EC8:
    wr32(m, a2 + 0xB8u, 0u);                                           /* 0x012EC8 clr.l $b8(a2) */
    wr16(m, a2 + 0x5Au, 0x0013u);                                      /* 0x012ECC move.w #$13, $5a(a2) */
    wr16(m, a2 + 0x10u, 0x000Au);                                      /* 0x012ED2..0x012ED8 move.w #$a, $10(a2) ; jmp $605a.w */
    r->pc = 0x00605Au; return 0;
}
