/* ROM 0x0167B2: initialize attack/move anim 0x53 on fighter A2 with velocity (0x40000, 0x50000), play SFX 0x27, face opponent, wait until A4+6 != 0, then launch projectile SFX 0xAE/0x26 and loop until landing (exiting via 0x000A86 inside Kk_0066DE). */
#include "kk_auto.h"

/* 0x03C558 keeps D0 as a long; Kk_0066DE's static copy truncates it to a word, so redo the high
 * halves of the hitbox entries and of D0 (same fix as kk_0167DA). */
static void s_fix_03c558_0167B2(const f3mem_t *m, f3regs_t *r, uint32_t hi)
{
    uint32_t a2 = r->a[2], hb, e, n, i;
    if (rd8(m, a2) & 0x04u) return;
    hb = rd32(m, r->a[4] + 8u);
    if (hb == 0u) return;
    if (!(rd8(m, a2 + 0x0Cu) & 0x01u)) {
        n = (uint32_t)rd16(m, hb) + 1u;
        e = rd32(m, r->a[5] + 0x40F8u) - n * 8u;
        for (i = 0; i < n; i++) {
            uint16_t x = (uint16_t)(rd16(m, a2 + 4u) - rd16(m, hb + 2u + i * 8u) - rd16(m, hb + 4u + i * 8u));
            wr16(m, e + i * 8u, x);
            hi = (uint32_t)x << 16;
        }
        r->d[0] = (r->d[0] & 0x0000FFFFu) | hi;
    }
}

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

static int s_yield_0066de_0167B2(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc)
{
    uint32_t sp = r->a[7];
    uint32_t hi = r->d[0] & 0xFFFF0000u;
    push_long(m, r, ret_pc);                                       /* jsr $66de.w */
    if (Kk_0066DE(m, r) < 0) {
        if (r->a[7] != sp - 4u) {
            return -1;
        }
        s_fix_03c558_0167B2(m, r, hi);
        push_word(m, r, 1u);                                       /* 0x006902 move.w #$1, -(a7) */
        push_long(m, r, 0x0000690Au);                              /* 0x006906 jsr $a86.w */
        r->pc = 0x00000A86u;
        return 1;
    }
    return 0;
}

int Kk_0167B2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t d6 = 0x00040000u;                                     /* 0x0167B2 move.l #$40000, d6 */
    uint32_t d7 = 0x00050000u;                                     /* 0x0167B8 move.l #$50000, d7 */
    uint32_t a3;
    int rc;

    const int resume = r->pc == 0x016922u || r->pc == 0x016942u;
    if (r->pc == 0x016922u) goto finish_motion;
    if (r->pc == 0x016942u) goto wait_done;                        /* 0x016942 bra.b $16938 */
    r->d[6] = d6;
    r->d[7] = d7;
    wr16(m, a2 + 0x5Au, 0x0053u);                                  /* 0x0167BE move.w #$53, $5a(a2) */
    push_long(m, r, 0x00016818u);                                  /* 0x0167C4 bra.b $16814 ; 0x016814 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) {
        return -1;
    }
    if (s_play_sfx_0167B2(m, r, 0x0027u, 0x00016826u) < 0) {       /* 0x016818..0x016826 */
        return -1;
    }
    wr32(m, a2 + 0x34u, 0u);                                       /* 0x01682A clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                       /* 0x01682E clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                       /* 0x016832 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                       /* 0x016836 clr.l $40(a2) */
    wr16(m, a2 + 0x5Cu, 0x0008u);                                  /* 0x01683A move.w #$8, $5c(a2) */
    wr16(m, a2 + 0x62u, 0u);                                       /* 0x016840 clr.w $62(a2) */
    wr16(m, a2 + 0x9Au, 0u);                                       /* 0x016844 clr.w $9a(a2) */
    push_long(m, r, 0x0001684Cu);                                  /* 0x016848 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) {
        return -1;
    }

    while (rd8(m, r->a[4] + 6u) == 0u) {                           /* 0x01684C..0x016850 tst.b $6(a4) ; bne.b $16860 */
        push_long(m, r, r->d[6]);                                  /* 0x016852 movem.l d6, -(a7) */
        rc = s_yield_0066de_0167B2(m, r, 0x0001685Au);             /* 0x016856 jsr $66de.w */
        if (rc != 0) {
            return (rc > 0) ? 0 : -1;
        }
        r->d[6] = rd32(m, r->a[7]);                                /* 0x01685A movem.l (a7)+, d6 */
        r->a[7] += 4u;
    }

    if (s_play_sfx_0167B2(m, r, 0x00AEu, 0x0001686Eu) < 0) {       /* 0x016860..0x01686E */
        return -1;
    }
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x04u));              /* 0x016872 move.w $4(a2), d0 */
    push_long(m, r, r->d[0]);                                      /* 0x016876 move.l d0, -(a7) */
    push_word(m, r, 0x0026u);                                      /* 0x016878 move.w #$26, -(a7) */
    push_long(m, r, 0x00016880u);                                  /* 0x01687C jsr $cc4.w */
    if (Kk_000CC4(m, r) < 0) {
        return -1;
    }
    r->a[7] += 6u;                                                 /* 0x016880 addq.l #$6, a7 */
    wr16(m, a2 + 0x08u, 0x0001u);                                  /* 0x016882 move.w #$1, $8(a2) */
    wr32(m, a2 + 0x34u, r->d[6]);                                  /* 0x016888 move.l d6, $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                       /* 0x01688C clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, r->d[7]);                                  /* 0x016890 move.l d7, $3c(a2) */
    wr32(m, a2 + 0x40u, 0xFFFF8000u);                              /* 0x016894 move.l #$ffff8000, $40(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                  /* 0x01689C move.w #$b, $10(a2) */
    wr16(m, a2 + 0x1Eu, 0x0044u);                                  /* 0x0168A2 move.w #$44, $1e(a2) */
    wr16(m, a2 + 0xA8u, 0x0030u);                                  /* 0x0168A8 move.w #$30, $a8(a2) */
    wr16(m, a2 + 0x62u, 0u);                                       /* 0x0168AE clr.w $62(a2) */
    wr16(m, a2 + 0x54u, 0u);                                       /* 0x0168B2 clr.w $54(a2) */
    a3 = 0x000168E8u;                                              /* 0x0168B6 lea.l $168e8(pc), a3 */
    r->a[3] = a3;
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) != 0u) {                      /* 0x0168BA..0x0168C0 btst.b #$0, $c(a2) ; beq.b $168c6 */
        wr32(m, a2 + 0x34u, (uint32_t)(0u - rd32(m, a2 + 0x34u))); /* 0x0168C2 neg.l $34(a2) */
    }
    while (rd32(m, a2 + 0x08u) != 0u) {                            /* 0x0168C6..0x0168CA tst.l $8(a2) ; beq.b $168f8 */
        uint32_t d0 = rd32(m, a2 + 0x3Cu);                         /* 0x0168CC move.l $3c(a2), d0 */
        r->d[0] = d0;
        if (d0 == rd32(m, a3)) {                                   /* 0x0168D0..0x0168D2 cmp.l (a3), d0 ; bne.b $168da (0x0168D4..0x0168D8: no capture reaches it yet, not counted) */
            r->a[4] += 0x1Au;                                      /* 0x0168D4 lea.l $1a(a4), a4 */
            a3 += 4u;                                              /* 0x0168D8 addq.l #$4, a3 */
            r->a[3] = a3;
        }
        push_long(m, r, a3);                                       /* 0x0168DA movem.l a3, -(a7) */
        rc = s_yield_0066de_0167B2(m, r, 0x000168E2u);             /* 0x0168DE jsr $66de.w */
        if (rc != 0) {
            return (rc > 0) ? 0 : -1;
        }
        a3 = rd32(m, r->a[7]);                                     /* 0x0168E2 movem.l (a7)+, a3 */
        r->a[3] = a3;
        r->a[7] += 4u;
    }

    /* 0x0168F8..0x01691E (no capture reaches it yet, not counted) */
    r->a[4] += 0x1Au;                                              /* 0x0168F8 lea.l $1a(a4), a4 */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x04u));              /* 0x0168FC move.w $4(a2), d0 */
    push_long(m, r, r->d[0]);                                      /* 0x016900 move.l d0, -(a7) */
    push_word(m, r, 0x0026u);                                      /* 0x016902 move.w #$26, -(a7) */
    push_long(m, r, 0x0001690Au);                                  /* 0x016906 jsr $cc4.w */
    if (Kk_000CC4(m, r) < 0) {
        return -1;
    }
    r->a[7] += 6u;                                                 /* 0x01690A addq.l #$6, a7 */
    wr32(m, a2 + 0x34u, 0u);                                       /* 0x01690C clr.l $34(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                       /* 0x016910 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                       /* 0x016914 clr.l $40(a2) */
    wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x20u));                      /* 0x016918 move.w $20(a2), $1e(a2) */
    wr16(m, a2 + 0xA8u, 0u);                                       /* 0x01691E clr.w $a8(a2) */
finish_motion:
    wr16(m, a2 + 0x62u, 0u);                                       /* 0x016922 clr.w $62(a2) */
    if (s_play_sfx_0167B2(m, r, 0x0096u, 0x00016934u) < 0) {       /* 0x016926..0x016934 */
        return -1;
    }
wait_done:
    while (rd16(m, a2 + 0x5Eu) == 0u) {                            /* 0x016938..0x01693C tst.w $5e(a2) ; bne.b $16944 */
        if (resume) {
            push_long(m, r, 0x016942u);                              /* 0x01693E jsr $66de.w */
            r->pc = 0x0066DEu;
            return 0;
        }
        rc = s_yield_0066de_0167B2(m, r, 0x00016942u);             /* 0x01693E jsr $66de.w */
        if (rc != 0) {
            return (rc > 0) ? 0 : -1;
        }
    }
    wr16(m, a2 + 0x5Cu, 0u);                                       /* 0x016944 clr.w $5c(a2) */
    wr16(m, a2 + 0x5Eu, 0u);                                       /* 0x016948 clr.w $5e(a2) */
    wr16(m, a2 + 0x1Cu, rd16(m, a2 + 0xBCu));                      /* 0x01694C move.w $bc(a2), $1c(a2) */
    r->pc = 0x000153A4u;                                           /* 0x016952 bra.w $153a4 */
    return 0;
}
