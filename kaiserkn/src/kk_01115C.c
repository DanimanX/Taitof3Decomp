/* ROM 0x01115C: init fighter projectile move 0x4C (d6=3, SFX 0x36), loop Kk_0066DE spawning projectile task 0x1A via Kk_000C3E when A4+6 != 0 and playing SFX 0x92 at frame 0x11, exiting to 0x0103D4. */
#include "kk_auto.h"

/* 0x03C558 keeps D0 as a long; Kk_0066DE's static copy truncates it to a word, so redo the high
 * halves of the hitbox entries and of D0 (same fix as kk_011166). */
static void s_fix_03c558_01115C(const f3mem_t *m, f3regs_t *r, uint32_t hi)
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

static int s_play_sfx_01115C(const f3mem_t *m, f3regs_t *r, uint16_t sfx, uint32_t ret_pc)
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

static int s_step_66de_01115C(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc)
{
    uint32_t sp;
    uint32_t hi;

    push_long(m, r, ret_pc);                                       /* 0x01122E jsr $66de.w */
    sp = r->a[7];
    hi = r->d[0] & 0xFFFF0000u;
    if (Kk_0066DE(m, r) < 0) {
        if (r->a[7] != sp) {
            return -1;
        }
        s_fix_03c558_01115C(m, r, hi);
        push_word(m, r, 1u);                                       /* 0x006902 move.w #$1, -(a7) */
        push_long(m, r, 0x0000690Au);                              /* 0x006906 jsr $a86.w */
        r->pc = 0x00000A86u;
        return 1;
    }
    return 0;
}

int Kk_01115C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a0;
    int rc;

    if (r->pc != 0x01115Cu) {
        return -1;
    }

    r->d[6] = 3u;                                                  /* 0x01115C moveq #$3, d6 */
    wr16(m, a2 + 0x5Au, 0x004Cu);                                  /* 0x01115E move.w #$4c, $5a(a2) */
    /* 0x011164 bra.b $1116e */
    push_long(m, r, 0x00011172u);                                  /* 0x01116E jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) {
        return -1;
    }
    if (s_play_sfx_01115C(m, r, 0x0036u, 0x00011180u) < 0) {       /* 0x011172..0x011180 */
        return -1;
    }
    wr32(m, a2 + 0x34u, 0u);                                       /* 0x011184 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                       /* 0x011188 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                       /* 0x01118C clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                       /* 0x011190 clr.l $40(a2) */
    wr16(m, a2 + 0x5Cu, 0x0001u);                                  /* 0x011194 move.w #$1, $5c(a2) */
    wr16(m, a2 + 0x62u, 0u);                                       /* 0x01119A clr.w $62(a2) */
    wr16(m, a2 + 0x9Au, 0u);                                       /* 0x01119E clr.w $9a(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                  /* 0x0111A2 move.w #$b, $10(a2) */
    push_long(m, r, 0x000111ACu);                                  /* 0x0111A8 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) {
        return -1;
    }

    for (;;) {
        if (rd16(m, a2 + 0x5Eu) != 0u) {                           /* 0x0111AC..0x0111B0 tst.w $5e(a2) ; bne.w $1123a */
            /* 0x01123A (no capture reaches it yet, not counted) */
            wr8(m, a2 + 2u, (uint8_t)(rd8(m, a2 + 2u) & ~0x08u));  /* 0x01123A bclr.b #$3, $2(a2) */
            wr16(m, a2 + 0x5Cu, 0u);                               /* 0x011240 clr.w $5c(a2) */
            wr16(m, a2 + 0x5Eu, 0u);                               /* 0x011244 clr.w $5e(a2) */
            r->pc = 0x000103D4u;                                   /* 0x011248 bra.w $103d4 */
            return 0;
        }
        if ((rd8(m, a2 + 2u) & 0x08u) == 0u &&                     /* 0x0111B4..0x0111BA btst.b #$3, $2(a2) ; bne.b $11210 */
            rd8(m, r->a[4] + 6u) != 0u) {                          /* 0x0111BC..0x0111C0 tst.b $6(a4) ; beq.b $11210 */
            /* 0x0111C2 (no capture reaches it yet, not counted) */
            a0 = rd32(m, a2 + 0x2Cu);                              /* 0x0111C2 movea.l $2c(a2), a0 */
            r->a[0] = a0;
            wr32(m, a0 + 0x2Cu, a2);                               /* 0x0111C6 move.l a2, $2c(a0) */
            wr8(m, a0 + 1u, 0x80u);                                /* 0x0111CA move.b #$80, $1(a0) */
            if (rd16(m, a2 + 0x14u) != 6u) {                       /* 0x0111D0..0x0111D6 cmpi.w #$6, $14(a2) ; beq.b $111de */
                wr8(m, a0 + 1u, (uint8_t)(rd8(m, a0 + 1u) | 0x40u)); /* 0x0111D8 bset.b #$6, $1(a0) */
            }
            wr16(m, a0 + 4u, rd16(m, a2 + 4u));                    /* 0x0111DE move.w $4(a2), $4(a0) */
            wr16(m, a0 + 0x0Cu, rd16(m, a2 + 0x0Cu));              /* 0x0111E4 move.w $c(a2), $c(a0) */
            wr16(m, a0 + 0x12u, rd16(m, a2 + 0x12u));              /* 0x0111EA move.w $12(a2), $12(a0) */
            wr16(m, a0 + 0x56u, (uint16_t)r->d[6]);                /* 0x0111F0 move.w d6, $56(a0) */
            wr16(m, a0 + 0x14u, 0x001Au);                          /* 0x0111F4 move.w #$1a, $14(a0) */
            wr16(m, a0 + 0x1Au, 0u);                               /* 0x0111FA clr.w $1a(a0) */
            push_long(m, r, a0);                                   /* 0x0111FE move.l a0, -(a7) */
            push_word(m, r, 0x001Au);                              /* 0x011200 move.w #$1a, -(a7) */
            push_long(m, r, 0x00011208u);                          /* 0x011204 jsr $c3e.w */
            if (Kk_000C3E(m, r) < 0) {
                return -1;
            }
            r->a[7] += 6u;                                         /* 0x011208 addq.l #$6, a7 */
            wr8(m, a2 + 2u, (uint8_t)(rd8(m, a2 + 2u) | 0x08u));   /* 0x01120A bset.b #$3, $2(a2) */
        }
        if (rd16(m, a2 + 0x62u) == 0x0011u) {                      /* 0x011210..0x011216 cmpi.w #$11, $62(a2) ; bne.b $1122a */
            /* 0x011218 (no capture reaches it yet, not counted) */
            if (s_play_sfx_01115C(m, r, 0x0092u, 0x00011226u) < 0) { /* 0x011218..0x011226 */
                return -1;
            }
        }
        push_long(m, r, r->d[6]);                                  /* 0x01122A movem.l d6, -(a7) */
        rc = s_step_66de_01115C(m, r, 0x00011232u);                /* 0x01122E jsr $66de.w */
        if (rc != 0) {
            return (rc > 0) ? 0 : -1;
        }
        r->d[6] = rd32(m, r->a[7]);                                /* 0x011232 movem.l (a7)+, d6 */
        r->a[7] += 4u;
    }
}
