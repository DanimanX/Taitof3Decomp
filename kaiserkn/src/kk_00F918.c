/* ROM 0x00F918, 0x00F92C: move of the character with the table at 0x00EE64, numbers 0x27 and 0x28: animations 0x12 and 0x13 for the shared part 0x00605A. */
#include "kk_auto.h"

int Kk_00F918(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x00F92Cu: goto L_00F92C;
    default: goto L_00F918;
    }
L_00F918:
    wr32(m, a2 + 0xB8u, 0u);                                           /* 0x00F918 clr.l $b8(a2) */
    wr16(m, a2 + 0x5Au, 0x0012u);                                      /* 0x00F91C move.w #$12, $5a(a2) */
    wr16(m, a2 + 0x10u, 0x000Au);                                      /* 0x00F922..0x00F928 move.w #$a, $10(a2) ; jmp $605a.w */
    r->pc = 0x00605Au; return 0;
L_00F92C:
    wr32(m, a2 + 0xB8u, 0u);                                           /* 0x00F92C clr.l $b8(a2) */
    wr16(m, a2 + 0x5Au, 0x0013u);                                      /* 0x00F930 move.w #$13, $5a(a2) */
    wr16(m, a2 + 0x10u, 0x000Au);                                      /* 0x00F936..0x00F93C move.w #$a, $10(a2) ; jmp $605a.w */
    r->pc = 0x00605Au; return 0;
}
