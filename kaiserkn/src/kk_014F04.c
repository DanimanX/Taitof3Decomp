/* ROM 0x014F04: fighter move code reached through the jump table at 0x013AA6: one entry per handler: 0x014F04
 * (animation 0x5D), 0x014F1C (animation 0x5E), 0x014F34 (animation 0x5F), 0x014F4C (animation 0x60). */
#include "kk_auto.h"

int Kk_014F04(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x014F1Cu: goto L_014F1C;
    case 0x014F34u: goto L_014F34;
    case 0x014F4Cu: goto L_014F4C;
    default: goto L_014F04;
    }
L_014F04:
    wr32(m, a2 + 0x34u, 0x10000u);                                     /* 0x014F04 move.l #$10000, $34(a2) */
    wr32(m, a2 + 0x3Cu, 0xA0000u);                                     /* 0x014F0C move.l #$a0000, $3c(a2) */
    wr16(m, a2 + 0x5Au, 0x005Du);                                      /* 0x014F14..0x014F1A move.w #$5d, $5a(a2) ; bra.b $14f62 */
    r->pc = 0x014F62u; return 0;
L_014F1C:
    wr32(m, a2 + 0x34u, 0x10000u);                                     /* 0x014F1C move.l #$10000, $34(a2) */
    wr32(m, a2 + 0x3Cu, 0xC0000u);                                     /* 0x014F24 move.l #$c0000, $3c(a2) */
    wr16(m, a2 + 0x5Au, 0x005Eu);                                      /* 0x014F2C..0x014F32 move.w #$5e, $5a(a2) ; bra.b $14f62 */
    r->pc = 0x014F62u; return 0;
L_014F34:
    wr32(m, a2 + 0x34u, 0x20000u);                                     /* 0x014F34 move.l #$20000, $34(a2) */
    wr32(m, a2 + 0x3Cu, 0x80000u);                                     /* 0x014F3C move.l #$80000, $3c(a2) */
    wr16(m, a2 + 0x5Au, 0x005Fu);                                      /* 0x014F44..0x014F4A move.w #$5f, $5a(a2) ; bra.b $14f62 */
    r->pc = 0x014F62u; return 0;
L_014F4C:
    wr32(m, a2 + 0x34u, 0x20000u);                                     /* 0x014F4C move.l #$20000, $34(a2) */
    wr32(m, a2 + 0x3Cu, 0xA0000u);                                     /* 0x014F54 move.l #$a0000, $3c(a2) */
    wr16(m, a2 + 0x5Au, 0x0060u);                                      /* 0x014F5C move.w #$60, $5a(a2) */
    r->pc = 0x014F62u; return 0;
}
