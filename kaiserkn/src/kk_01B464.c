/* ROM 0x01B464: fighter code, one entry per move (A2+0x58 = move number, reached with jmp through a word table); table
 * 0x01A0F8: 0x01B464 (move 38), 0x01B474 (move 39), 0x01B484 (move 3A), 0x01B494 (move 3B). */
#include "kk_auto.h"

int Kk_01B464(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x01B474u: goto L_01B474;
    case 0x01B484u: goto L_01B484;
    case 0x01B494u: goto L_01B494;
    default: goto L_01B464;
    }
L_01B464:
    wr16(m, a2 + 0x5Au, 0x0058u);                                      /* 0x01B464 move.w #$58, $5a(a2) */
    wr32(m, a2 + 0x34u, 0x40000u);                                     /* 0x01B46A..0x01B472 move.l #$40000, $34(a2) ; bra.b $1b4b2 */
    r->pc = 0x01B4B2u; return 0;
L_01B474:
    wr16(m, a2 + 0x5Au, 0x0059u);                                      /* 0x01B474 move.w #$59, $5a(a2) */
    wr32(m, a2 + 0x34u, 0x48000u);                                     /* 0x01B47A..0x01B482 move.l #$48000, $34(a2) ; bra.b $1b4b2 */
    r->pc = 0x01B4B2u; return 0;
L_01B484:
    wr16(m, a2 + 0x5Au, 0x005Au);                                      /* 0x01B484 move.w #$5a, $5a(a2) */
    wr32(m, a2 + 0x34u, 0x50000u);                                     /* 0x01B48A..0x01B492 move.l #$50000, $34(a2) ; bra.b $1b4b2 */
    r->pc = 0x01B4B2u; return 0;
L_01B494:
    wr16(m, a2 + 0x5Au, 0x005Bu);                                      /* 0x01B494 move.w #$5b, $5a(a2) */
    wr32(m, a2 + 0x34u, 0x58000u);                                     /* 0x01B49A..0x01B4A2 move.l #$58000, $34(a2) ; bra.b $1b4b2 */
    r->pc = 0x01B4B2u; return 0;
}
