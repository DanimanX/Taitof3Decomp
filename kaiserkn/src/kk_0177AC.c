/* ROM 0x0177AC: fighter move code reached through the jump table at 0x016B4C: one entry per handler: 0x0177AC,
 * 0x0177B0, 0x0177B4 (animation 0x10), 0x0177CC (animation 0x11), 0x0177E0 (animation 0x12), 0x0177F4 (animation
 * 0x13). */
#include "kk_auto.h"

int Kk_0177AC(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x0177B0u: goto L_0177B0;
    case 0x0177B4u: goto L_0177B4;
    case 0x0177CCu: goto L_0177CC;
    case 0x0177E0u: goto L_0177E0;
    case 0x0177F4u: goto L_0177F4;
    default: goto L_0177AC;
    }
L_0177AC:
    r->pc = 0x005FA4u; return 0;                                       /* 0x0177AC jmp $5fa4.w */
L_0177B0:
    r->pc = 0x005FA4u; return 0;                                       /* 0x0177B0 jmp $5fa4.w */
L_0177B4:
    wr32(m, a2 + 0xB8u, 0x17808u);                                     /* 0x0177B4 move.l #$17808, $b8(a2) */
    wr16(m, a2 + 0x5Au, 0x0010u);                                      /* 0x0177BC move.w #$10, $5a(a2) */
    wr16(m, a2 + 0x10u, 0x000Cu);                                      /* 0x0177C2..0x0177C8 move.w #$c, $10(a2) ; jmp $605a.w */
    r->pc = 0x00605Au; return 0;
L_0177CC:
    wr32(m, a2 + 0xB8u, 0u);                                           /* 0x0177CC clr.l $b8(a2) */
    wr16(m, a2 + 0x5Au, 0x0011u);                                      /* 0x0177D0 move.w #$11, $5a(a2) */
    wr16(m, a2 + 0x10u, 0x000Cu);                                      /* 0x0177D6..0x0177DC move.w #$c, $10(a2) ; jmp $605a.w */
    r->pc = 0x00605Au; return 0;
L_0177E0:
    wr32(m, a2 + 0xB8u, 0u);                                           /* 0x0177E0 clr.l $b8(a2) */
    wr16(m, a2 + 0x5Au, 0x0012u);                                      /* 0x0177E4 move.w #$12, $5a(a2) */
    wr16(m, a2 + 0x10u, 0x000Au);                                      /* 0x0177EA..0x0177F0 move.w #$a, $10(a2) ; jmp $605a.w */
    r->pc = 0x00605Au; return 0;
L_0177F4:
    wr32(m, a2 + 0xB8u, 0u);                                           /* 0x0177F4 clr.l $b8(a2) */
    wr16(m, a2 + 0x5Au, 0x0013u);                                      /* 0x0177F8 move.w #$13, $5a(a2) */
    wr16(m, a2 + 0x10u, 0x000Au);                                      /* 0x0177FE..0x017804 move.w #$a, $10(a2) ; jmp $605a.w */
    r->pc = 0x00605Au; return 0;
}
