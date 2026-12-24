/* ROM 0x00FA44: start fighter move 0x4A (table 0x00EE60 entry 47, D6=1), clear velocities, face
 * opponent, and step 0x0066DE until it yields at 0x006906. */
#include "kk_auto.h"

int Kk_00FA44(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    r->d[6] = 1u;                                       /* 0x00FA44 moveq #$1, d6 */
    wr16(m, a2 + 0x5Au, 0x004Au);                       /* 0x00FA46 move.w #$4a, $5a(a2) */

    r->pc = 0x00FA6Au;                                  /* 0x00FA4C bra.b $fa6a: the part shared with 0x00FA4E */
    if (Kk_00FA4E(m, r) < 0) return -1;
    if (r->pc == 0x00FB24u) return Kk_00FB24(m, r);
    return 0;                                           /* yielded: Kk_00FA4E holds the resume entries */
}
