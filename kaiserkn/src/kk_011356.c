/* ROM 0x011356: fighter move code reached through the jump table at 0x0103E2: one entry per handler: 0x011356
 * (animation 0x54), 0x011364 (animation 0x55). */
#include "kk_auto.h"

int Kk_011356(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x011364u: goto L_011364;
    default: goto L_011356;
    }
L_011356:
    wr16(m, a2 + 0x5Au, 0x0054u);                                      /* 0x011356 move.w #$54, $5a(a2) */
    r->d[0] = 0xFFFC0000u;                                             /* 0x01135C..0x011362 move.l #$fffc0000, d0 ; bra.b $1138c */
    r->pc = 0x01138Cu; return 0;
L_011364:
    wr16(m, a2 + 0x5Au, 0x0055u);                                      /* 0x011364 move.w #$55, $5a(a2) */
    r->d[0] = 0xFFFC0000u;                                             /* 0x01136A..0x011370 move.l #$fffc0000, d0 ; bra.b $1138c */
    r->pc = 0x01138Cu; return 0;
}
