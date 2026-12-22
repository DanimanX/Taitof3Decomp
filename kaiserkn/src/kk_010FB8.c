/* ROM 0x010FB8: follow-up actions 0x12 (0x010FB8) and 0x13 (0x010FCC): no script chain, priority 0xA, shared runner 0x00605A */
#include "kk_auto.h"

int Kk_010FB8(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x010FCCu: goto L_010FCC;
    default: goto L_010FB8;
    }
L_010FB8:
    wr32(m, a2 + 0xB8u, 0u);                                           /* 0x010FB8 clr.l $b8(a2) */
    wr16(m, a2 + 0x5Au, 0x0012u);                                      /* 0x010FBC move.w #$12, $5a(a2) */
    wr16(m, a2 + 0x10u, 0x000Au);                                      /* 0x010FC2..0x010FC8 move.w #$a, $10(a2) ; jmp $605a.w */
    r->pc = 0x00605Au; return 0;
L_010FCC:
    wr32(m, a2 + 0xB8u, 0u);                                           /* 0x010FCC clr.l $b8(a2) */
    wr16(m, a2 + 0x5Au, 0x0013u);                                      /* 0x010FD0 move.w #$13, $5a(a2) */
    wr16(m, a2 + 0x10u, 0x000Au);                                      /* 0x010FD6..0x010FDC move.w #$a, $10(a2) ; jmp $605a.w */
    r->pc = 0x00605Au; return 0;
}
