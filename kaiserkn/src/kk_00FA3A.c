/* ROM 0x00FA3A: start fighter move 0x49 (table 0x00EE60 entry 46, D6=0), clear velocities, face
 * opponent, and step 0x0066DE until it yields at 0x006906. */
#include "kk_auto.h"

int Kk_00FA3A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    r->d[6] = 0u;                                       /* 0x00FA3A moveq #$0, d6 */
    wr16(m, a2 + 0x5Au, 0x0049u);                       /* 0x00FA3C move.w #$49, $5a(a2) */

    r->pc = 0x00FA6Au;                                  /* 0x00FA42 bra.b $fa6a: the part shared with 0x00FA4E */
    if (Kk_00FA4E(m, r) < 0) return -1;
    if (r->pc == 0x00FB24u) return Kk_00FB24(m, r);
    return 0;                                           /* yielded: Kk_00FA4E holds the resume entries */
}
