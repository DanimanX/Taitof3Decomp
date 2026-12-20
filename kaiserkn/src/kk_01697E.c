/* ROM 0x01697E: set projectile/attack velocities (0x10000, 0x90000) and anim 0x61, play SFX 0x28 and 0x90, initialize motion/facing, negate X-vel if facing bit 0 set, and loop Kk_0066DE until A2+8 == 0 (switching gravity to -0x8000 when A2+0x3C < 0), exiting via 0x005A74. */
#include "kk_auto.h"

/* 0x03C558 keeps D0 as a long; Kk_0066DE's static copy truncates it to a word, so redo the high
 * halves of the hitbox entries and of D0 (same fix as kk_00D7BC / kk_014F62). */
static void s_fix_03c558_01697E(const f3mem_t *m, f3regs_t *r, uint32_t hi)
{
    uint32_t a2 = r->a[2], hb, e, n, i;
    if (rd8(m, a2) & 0x04u) return;                                /* 0x0068DE: not called */
    hb = rd32(m, r->a[4] + 8u);
    if (hb == 0u) return;                                          /* 0x03C56C */
    if (!(rd8(m, a2 + 0x0Cu) & 0x01u)) {                           /* 0x03C5A8..0x03C5BC */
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

static int s_play_sfx_01697E(const f3mem_t *m, f3regs_t *r, uint16_t sfx, uint32_t ret_pc)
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

int Kk_01697E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t d6 = 0x00010000u;                                     /* 0x01697E move.l #$10000, d6 */
    uint32_t d7 = 0x00090000u;                                     /* 0x016984 move.l #$90000, d7 */
    uint32_t sp;
    uint32_t hi;

    r->d[6] = d6;
    r->d[7] = d7;
    wr16(m, a2 + 0x5Au, 0x0061u);                                  /* 0x01698A move.w #$61, $5a(a2) */
    push_long(m, r, 0x000169BCu);                                  /* 0x016990 bra.b $169b8 ; 0x0169B8 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) {
        return -1;
    }
    if (s_play_sfx_01697E(m, r, 0x0028u, 0x000169CAu) < 0) {       /* 0x0169BC..0x0169CA */
        return -1;
    }
    if (s_play_sfx_01697E(m, r, 0x0090u, 0x000169DCu) < 0) {       /* 0x0169CE..0x0169DC */
        return -1;
    }
    wr16(m, a2 + 0x08u, 0x0001u);                                  /* 0x0169E0 move.w #$1, $8(a2) */
    wr32(m, a2 + 0x34u, d6);                                       /* 0x0169E6 move.l d6, $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                       /* 0x0169EA clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, d7);                                       /* 0x0169EE move.l d7, $3c(a2) */
    wr32(m, a2 + 0x40u, 0xFFFFA000u);                              /* 0x0169F2 move.l #$ffffa000, $40(a2) */
    wr16(m, a2 + 0x5Cu, 0x0002u);                                  /* 0x0169FA move.w #$2, $5c(a2) */
    wr16(m, a2 + 0x62u, 0u);                                       /* 0x016A00 clr.w $62(a2) */
    wr16(m, a2 + 0x9Au, 0u);                                       /* 0x016A04 clr.w $9a(a2) */
    wr16(m, a2 + 0x54u, 0u);                                       /* 0x016A08 clr.w $54(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                  /* 0x016A0C move.w #$b, $10(a2) */
    push_long(m, r, 0x00016A16u);                                  /* 0x016A12 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) {
        return -1;
    }
    r->d[7] = 0u;                                                  /* 0x016A16 moveq #$0, d7 */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) != 0u) {                      /* 0x016A18..0x016A1E btst.b #$0, $c(a2) ; beq.b $16a24 */
        wr32(m, a2 + 0x34u, (uint32_t)(0u - rd32(m, a2 + 0x34u))); /* 0x016A20 neg.l $34(a2) */
    }

    for (;;) {
        if (rd32(m, a2 + 0x08u) == 0u) {                           /* 0x016A24..0x016A28 tst.l $8(a2) ; beq.b $16a44 */
            /* 0x016A44 (no capture reaches it yet, not counted) */
            wr16(m, a2 + 0x5Cu, 0u);                               /* 0x016A44 clr.w $5c(a2) */
            r->pc = 0x00005A74u;
            return 0;                                              /* 0x016A48 jmp $5a74.w */
        }
        if ((uint16_t)r->d[7] == 0u &&                             /* 0x016A2A..0x016A2C tst.w d7 ; bne.b $16a3e */
            (int32_t)rd32(m, a2 + 0x3Cu) < 0) {                    /* 0x016A2E..0x016A32 tst.l $3c(a2) ; bpl.b $16a3e */
            wr32(m, a2 + 0x40u, 0xFFFF8000u);                      /* 0x016A34 move.l #$ffff8000, $40(a2) */
            r->d[7] = 0xFFFFFFFFu;                                 /* 0x016A3C moveq #$ff, d7 */
        }
        sp = r->a[7];
        hi = r->d[0] & 0xFFFF0000u;
        push_long(m, r, 0x00016A42u);                              /* 0x016A3E jsr $66de.w */
        if (Kk_0066DE(m, r) < 0) {
            if (r->a[7] != sp - 4u) {
                return -1;
            }
            s_fix_03c558_01697E(m, r, hi);
            push_word(m, r, 1u);                                   /* 0x006902 move.w #$1, -(a7) */
            push_long(m, r, 0x0000690Au);                          /* 0x006906 jsr $a86.w */
            r->pc = 0x00000A86u;
            return 0;
        }
    }
}
