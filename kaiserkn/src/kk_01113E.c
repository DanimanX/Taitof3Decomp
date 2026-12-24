/* ROM 0x01113E: start fighter move 0x49 (table 0x0103E2 entry 46, D6=0), play SFX 0x36, clear
 * velocities, face opponent, and step 0x0066DE until it yields at 0x006906. */
#include "kk_auto.h"

int Kk_01113E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    r->d[6] = 0u;                                       /* 0x01113E moveq #$0, d6 */
    wr16(m, a2 + 0x5Au, 0x0049u);                       /* 0x011140 move.w #$49, $5a(a2) */

    r->pc = 0x01116Eu;                                             /* 0x011146 bra.b $1116e: the part shared with 0x011166, which holds the resume entries */
    return Kk_011166(m, r);
}
