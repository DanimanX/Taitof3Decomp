/* ROM 0x01EDCA: initialize fighter/special anim 0x4C (d7=0), loop Kk_0066DE until A4+6 != 0, play SFX 0xAD/0x68, set velocities from table 0x01EDBE[d7], loop Kk_0066DE until A2+8 <= 0, and exit via 0x005A74. */
#include "kk_auto.h"

int Kk_01EDCA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    wr16(m, a2 + 0x5Au, 0x004Cu);                                  /* 0x01EDCA move.w #$4c, $5a(a2) */
    r->d[7] = 0u;                                                  /* 0x01EDD0 moveq #$0, d7 */
                                                                   /* 0x01EDD2 bra.b $1ede6 */
    r->pc = 0x01EDE6u;                                             /* 0x01EDD2 bra.b $1ede6: the part shared with 0x01EDDE, which holds the resume entries */
    return Kk_01EDDE(m, r);
}
