/* ROM 0x014A40: start fighter state 0x49 (D6=0, SFX 0x13, clear velocities/timers, state 0x5C=1, prio 0x0B, face opponent); spawn child task 0x1C if A4+6!=0 (SFX 0x87) and advance Kk_0066DE until yield at 0x000A86, or clear state and exit to 0x013A98 if A2+0x5E!=0. */
#include "kk_auto.h"

/* 0x03C558 keeps D0 as a long; Kk_0066DE's static copy truncates it to a word, so redo the high
 * halves of the hitbox entries and of D0 (same fix as kk_014A68). hi = D0's high word before. */
static void s_fix_03c558_014A40(const f3mem_t *m, f3regs_t *r, uint32_t hi)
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
    }
    r->d[0] = hi | (r->d[0] & 0xFFFFu);
}

int Kk_014A40(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t sp, hi;

    if (r->pc != 0x014A40u) {
        return -1;
    }

    r->d[6] = 0u;                                                  /* 0x014A40 moveq #$0, d6 */
    wr16(m, a2 + 0x5Au, 0x0049u);                                  /* 0x014A42 move.w #$49, $5a(a2) */
    /* 0x014A48 bra.b $14a70 */

    push_long(m, r, 0x00014A74u);                                  /* 0x014A70 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) {
        return -1;
    }

    push_long(m, r, r->d[0]);                                      /* 0x014A74 movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], 0x0013u);                          /* 0x014A78 move.w #$13, d0 */
    push_long(m, r, 0x00014A82u);                                  /* 0x014A7C jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x014A82 movem.l (a7)+, d0 */
    r->a[7] += 4u;

    wr32(m, a2 + 0x34u, 0u);                                       /* 0x014A86 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                       /* 0x014A8A clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                       /* 0x014A8E clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                       /* 0x014A92 clr.l $40(a2) */
    wr16(m, a2 + 0x62u, 0u);                                       /* 0x014A96 clr.w $62(a2) */
    wr16(m, a2 + 0x9Au, 0u);                                       /* 0x014A9A clr.w $9a(a2) */
    wr16(m, a2 + 0x5Cu, 1u);                                       /* 0x014A9E move.w #$1, $5c(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                  /* 0x014AA4 move.w #$b, $10(a2) */

    push_long(m, r, 0x00014AAEu);                                  /* 0x014AAA jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) {
        return -1;
    }

    for (;;) {
        if (rd16(m, a2 + 0x5Eu) != 0u) {                           /* 0x014AAE tst.w $5e(a2) / 0x014AB2 bne.b $14b32 */
            /* 0x014B32 (no capture reaches it yet, not counted) */
            wr8(m, a2 + 2u, (uint8_t)(rd8(m, a2 + 2u) & ~0x08u));  /* 0x014B32 bclr.b #$3, $2(a2) */
            wr16(m, a2 + 0x5Cu, 0u);                               /* 0x014B38 clr.w $5c(a2) */
            wr16(m, a2 + 0x5Eu, 0u);                               /* 0x014B3C clr.w $5e(a2) */
            r->pc = 0x00013A98u;
            return 0;                                              /* 0x014B40 bra.w $13a98 (stack untouched) */
        }

        if ((rd8(m, a2 + 2u) & 0x08u) == 0u &&                     /* 0x014AB4 btst.b #$3, $2(a2) / 0x014ABA bne.b $14b22 */
            rd8(m, r->a[4] + 6u) != 0u) {                          /* 0x014ABC tst.b $6(a4) / 0x014AC0 beq.b $14b22 */
            /* 0x014AC2 (no capture reaches it yet, not counted) */
            uint32_t a0 = rd32(m, a2 + 0x2Cu);                     /* 0x014AC2 movea.l $2c(a2), a0 */
            r->a[0] = a0;
            wr32(m, a0 + 0x2Cu, a2);                               /* 0x014AC6 move.l a2, $2c(a0) */
            wr8(m, a0 + 1u, 0x80u);                                /* 0x014ACA move.b #$80, $1(a0) */
            if (rd16(m, a2 + 0x14u) != 6u) {                       /* 0x014AD0 cmpi.w #$6, $14(a2) / 0x014AD6 beq.b $14ade */
                wr8(m, a0 + 1u, (uint8_t)(rd8(m, a0 + 1u) | 0x40u)); /* 0x014AD8 bset.b #$6, $1(a0) */
            }
            wr16(m, a0 + 4u, rd16(m, a2 + 4u));                    /* 0x014ADE move.w $4(a2), $4(a0) */
            wr16(m, a0 + 0x0Cu, rd16(m, a2 + 0x0Cu));              /* 0x014AE4 move.w $c(a2), $c(a0) */
            wr16(m, a0 + 0x12u, rd16(m, a2 + 0x12u));              /* 0x014AEA move.w $12(a2), $12(a0) */
            wr16(m, a0 + 0x56u, (uint16_t)r->d[6]);                /* 0x014AF0 move.w d6, $56(a0) */
            wr16(m, a0 + 0x14u, 0x001Cu);                          /* 0x014AF4 move.w #$1c, $14(a0) */
            wr16(m, a0 + 0x1Au, 0u);                               /* 0x014AFA clr.w $1a(a0) */

            push_long(m, r, a0);                                   /* 0x014AFE move.l a0, -(a7) */
            push_word(m, r, 0x001Cu);                              /* 0x014B00 move.w #$1c, -(a7) */
            push_long(m, r, 0x00014B08u);                          /* 0x014B04 jsr $c3e.w */
            if (Kk_000C3E(m, r) < 0) {
                return -1;
            }
            r->a[7] += 6u;                                         /* 0x014B08 addq.l #$6, a7 */
            wr8(m, a2 + 2u, (uint8_t)(rd8(m, a2 + 2u) | 0x08u));   /* 0x014B0A bset.b #$3, $2(a2) */

            push_long(m, r, r->d[0]);                              /* 0x014B10 movem.l d0, -(a7) */
            r->d[0] = set_word(r->d[0], 0x0087u);                  /* 0x014B14 move.w #$87, d0 */
            push_long(m, r, 0x00014B1Eu);                          /* 0x014B18 jsr $7c16.l */
            if (Kk_007C16(m, r) < 0) {
                return -1;
            }
            r->d[0] = rd32(m, r->a[7]);                            /* 0x014B1E movem.l (a7)+, d0 */
            r->a[7] += 4u;
        }

        push_long(m, r, r->d[6]);                                  /* 0x014B22 movem.l d6, -(a7) */
        sp = r->a[7];
        hi = r->d[0] & 0xFFFF0000u;
        push_long(m, r, 0x00014B2Au);                              /* 0x014B26 jsr $66de.w */
        if (Kk_0066DE(m, r) < 0) {
            if (r->a[7] != sp - 4u) {
                return -1;
            }
            s_fix_03c558_014A40(m, r, hi);
            push_word(m, r, 1u);                                   /* 0x006902 move.w #$1, -(a7) */
            push_long(m, r, 0x0000690Au);                          /* 0x006906 jsr $a86.w */
            r->pc = 0x00000A86u;
            return 0;
        }
        r->d[6] = rd32(m, r->a[7]);                                /* 0x014B2A movem.l (a7)+, d6 */
        r->a[7] += 4u;
    }
}
