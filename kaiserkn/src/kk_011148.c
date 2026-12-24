/* ROM 0x011148: init fighter projectile move 0x4A (d6=1, SFX 0x36), loop Kk_0066DE spawning projectile task 0x1A via Kk_000C3E when A4+6 != 0 and playing SFX 0x92 at frame 0x11, yielding at 0x000A86 or exiting to 0x0103D4. */
#include "kk_auto.h"

int Kk_011148(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    r->d[6] = 1u;                                                  /* 0x011148 moveq #$1, d6 */
    wr16(m, a2 + 0x5Au, 0x004Au);                                  /* 0x01114A move.w #$4a, $5a(a2) */
    r->pc = 0x01116Eu;                                             /* 0x011150 bra.b $1116e: the part shared with 0x011166, which holds the resume entries */
    return Kk_011166(m, r);
}
