/* ROM 0x014BA2: also translated in this file (lines with its addresses) */
/* ROM 0x014B5E: start fighter state 0x4F (D5=0x20000, D6=0xFFFFF000,
 * D7=0x60000, A2+0x5A=0x4F), load animation script via Kk_0066D0, play SFX
 * 0x15 and 0xAD, clear bit 2 of A2+0x03 and velocities/timers, set
 * A2+0x5C=2 and A2+0x10=0x0B, call Kk_0076F0, then advance Kk_0066DE until
 * yield at 0x000A86. */
#include "kk_auto.h"

/* 0x03C558 keeps D0 as a long; Kk_0066DE's static copy truncates it to a word,
 * so redo the high halves of the hitbox entries and of D0 (same fix as
 * kk_014A68). hi = D0's high word before. */
static void s_fix_03c558_014B5E(const f3mem_t *m, f3regs_t *r, uint32_t hi)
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

int Kk_014B5E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t sp, hi;

    r->d[5] = 0x00020000u;                                         /* 0x014B5E move.l #$20000, d5 */
    r->d[6] = 0xFFFFF000u;                                         /* 0x014B64 move.l #$fffff000, d6 */
    r->d[7] = 0x00060000u;                                         /* 0x014B6A move.l #$60000, d7 */
    wr16(m, a2 + 0x5Au, 0x004Fu);                                  /* 0x014B70 move.w #$4f, $5a(a2) */

    push_long(m, r, 0x00014BC8u);                                  /* 0x014B76..0x014BC4 bra.b $14bc4 ; jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) {
        return -1;
    }

    push_long(m, r, r->d[0]);                                      /* 0x014BC8 movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], 0x0015u);                          /* 0x014BCC move.w #$15, d0 */
    push_long(m, r, 0x00014BD6u);                                  /* 0x014BD0 jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x014BD6 movem.l (a7)+, d0 */
    r->a[7] += 4u;

    push_long(m, r, r->d[0]);                                      /* 0x014BDA movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], 0x00ADu);                          /* 0x014BDE move.w #$ad, d0 */
    push_long(m, r, 0x00014BE8u);                                  /* 0x014BE2 jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x014BE8 movem.l (a7)+, d0 */
    r->a[7] += 4u;

    wr8(m, a2 + 3u, (uint8_t)(rd8(m, a2 + 3u) & ~0x04u));          /* 0x014BEC bclr.b #$2, $3(a2) */
    wr32(m, a2 + 0x34u, 0u);                                       /* 0x014BF2 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                       /* 0x014BF6 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                       /* 0x014BFA clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                       /* 0x014BFE clr.l $40(a2) */
    wr16(m, a2 + 0x5Cu, 2u);                                       /* 0x014C02 move.w #$2, $5c(a2) */
    wr16(m, a2 + 0x62u, 0u);                                       /* 0x014C08 clr.w $62(a2) */
    wr16(m, a2 + 0x9Au, 0u);                                       /* 0x014C0C clr.w $9a(a2) */
    wr16(m, a2 + 0x54u, 0u);                                       /* 0x014C10 clr.w $54(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                  /* 0x014C14 move.w #$b, $10(a2) */

    push_long(m, r, 0x00014C1Eu);                                  /* 0x014C1A jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) {
        return -1;
    }

    for (;;) {
        if (rd8(m, r->a[4] + 6u) != 0u) {                          /* 0x014C1E tst.b $6(a4) / 0x014C22 bne.b $14c32 */
            /* 0x014C32..0x014CD6 (no capture reaches it yet, not counted) */
            return -1;
        }
        push_long(m, r, r->d[6]);                                  /* 0x014C24 movem.l d5-d6, -(a7) */
        push_long(m, r, r->d[5]);
        sp = r->a[7];
        hi = r->d[0] & 0xFFFF0000u;
        push_long(m, r, 0x00014C2Cu);                              /* 0x014C28 jsr $66de.w */
        if (Kk_0066DE(m, r) < 0) {
            if (r->a[7] != sp - 4u) {
                return -1;
            }
            s_fix_03c558_014B5E(m, r, hi);
            push_word(m, r, 1u);                                   /* 0x006902 move.w #$1, -(a7) */
            push_long(m, r, 0x0000690Au);                          /* 0x006906 jsr $a86.w */
            r->pc = 0x00000A86u;
            return 0;
        }
        r->d[5] = rd32(m, r->a[7]);                                /* 0x014C2C movem.l (a7)+, d5-d6 */
        r->d[6] = rd32(m, r->a[7] + 4u);
        r->a[7] += 8u;
    }
}
