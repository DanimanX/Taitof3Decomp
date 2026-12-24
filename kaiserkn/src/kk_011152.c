/* ROM 0x011152: init fighter projectile move 0x4B (d6=2, SFX 0x36), loop Kk_0066DE spawning projectile task 0x1A via Kk_000C3E when A4+6 != 0 and playing SFX 0x92 at frame 0x11, exiting to 0x0103D4. */
#include "kk_auto.h"

int Kk_011152(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    if (r->pc != 0x011152u) {
        return -1;
    }

    r->d[6] = 2u;                                                  /* 0x011152 moveq #$2, d6 */
    wr16(m, a2 + 0x5Au, 0x004Bu);                                  /* 0x011154 move.w #$4b, $5a(a2) */
    r->pc = 0x01116Eu;                                             /* 0x01115A bra.b $1116e: the part shared with 0x011166, which holds the resume entries */
    return Kk_011166(m, r);
}
