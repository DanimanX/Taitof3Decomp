/* ROM 0x0167B2: initialize attack/move anim 0x53 on fighter A2 with velocity (0x40000, 0x50000), play SFX 0x27, face opponent, wait until A4+6 != 0, then launch projectile SFX 0xAE/0x26 and loop until landing (exiting via 0x000A86 inside Kk_0066DE). */
#include "kk_auto.h"

static int s_play_sfx_0167B2(const f3mem_t *m, f3regs_t *r, uint16_t sfx, uint32_t ret_pc)
{
    push_long(m, r, r->d[0]);                                      /* movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], sfx);                              /* move.w #sfx, d0 */
    push_long(m, r, ret_pc);                                       /* jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* movem.l (a7)+, d0 */
    r->a[7] += 4u;
    return 0;
}

int Kk_0167B2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    const int resume = r->pc == 0x016922u || r->pc == 0x016942u;

    if (r->pc == 0x016922u) goto finish_motion;
    if (r->pc == 0x016942u) goto wait_done;                        /* 0x016942 bra.b $16938 */
    r->d[6] = 0x00040000u;                                         /* 0x0167B2 move.l #$40000, d6 */
    r->d[7] = 0x00050000u;                                         /* 0x0167B8 move.l #$50000, d7 */
    wr16(m, a2 + 0x5Au, 0x0053u);                                  /* 0x0167BE move.w #$53, $5a(a2) */
    r->pc = 0x016814u;                                             /* 0x0167C4 bra.b $16814 */
    if (Kk_0167DA(m, r) < 0) return -1;
    if (r->pc != 0x016922u) return 0;                              /* yielded inside the shared part */
finish_motion:
    wr16(m, a2 + 0x62u, 0u);                                       /* 0x016922 clr.w $62(a2) */
    if (s_play_sfx_0167B2(m, r, 0x0096u, 0x00016934u) < 0) {       /* 0x016926..0x016934 */
        return -1;
    }
wait_done:
    if (rd16(m, a2 + 0x5Eu) == 0u) {                               /* 0x016938..0x01693C tst.w $5e(a2) ; bne.b $16944 */
        push_long(m, r, 0x016942u);                                /* 0x01693E jsr $66de.w */
        r->pc = 0x0066DEu;
        if (resume) return 0;                                      /* resume entries hand over at 0x0066DE */
        if (Kk_0066DE(m, r) < 0) return -1;
        if (r->pc == 0x000A86u) return 0;                          /* yielded: the task resumes at 0x016942 */
        goto wait_done;
    }
    wr16(m, a2 + 0x5Cu, 0u);                                       /* 0x016944 clr.w $5c(a2) */
    wr16(m, a2 + 0x5Eu, 0u);                                       /* 0x016948 clr.w $5e(a2) */
    wr16(m, a2 + 0x1Cu, rd16(m, a2 + 0xBCu));                      /* 0x01694C move.w $bc(a2), $1c(a2) */
    r->pc = 0x000153A4u;                                           /* 0x016952 bra.w $153a4 */
    return 0;
}
