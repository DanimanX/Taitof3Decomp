/* ROM 0x011380: start fighter move 0x57 (lookup script A4, SFX 0x37/0x94, orient facing from X vel, set dash velocity -0x60000 in A2+0x34, advance 0x0066DE until yield at 0x000A86). */
#include "kk_auto.h"

/* 0x03C558 keeps D0 as a long; Kk_0066DE's static copy truncates it to a word, so redo the high
 * halves of the hitbox entries and of D0 (same fix as kk_01113E). hi = D0's high word before. */
static void s_fix_03c558(const f3mem_t *m, f3regs_t *r, uint32_t hi)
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

int Kk_011380(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    int32_t vx;
    uint32_t sp, hi;

    wr16(m, a2 + 0x5Au, 0x0057u);                                  /* 0x011380 move.w #$57, $5a(a2) */
    r->d[0] = 0xFFFA0000u;                                         /* 0x011386 move.l #$fffa0000, d0 */

    push_long(m, r, 0x00011390u);                                  /* 0x01138C jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;

    push_long(m, r, r->d[0]);                                      /* 0x011390 movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], 0x0037u);                          /* 0x011394 move.w #$37, d0 */
    push_long(m, r, 0x0001139Eu);                                  /* 0x011398 jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) return -1;
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x01139E movem.l (a7)+, d0 */
    r->a[7] += 4u;

    push_long(m, r, r->d[0]);                                      /* 0x0113A2 movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], 0x0094u);                          /* 0x0113A6 move.w #$94, d0 */
    push_long(m, r, 0x000113B0u);                                  /* 0x0113AA jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) return -1;
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x0113B0 movem.l (a7)+, d0 */
    r->a[7] += 4u;

    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) & ~0x04u));    /* 0x0113B4 bclr.b #$2, $3(a2) */

    vx = (int32_t)rd32(m, a2 + 0x34u);                             /* 0x0113BA tst.l $34(a2) */
    if (vx > 0) {                                                  /* 0x0113BE..0x0113C0 beq/bmi */
        if ((rd8(m, a2 + 0x0Cu) & 0x01u) != 0u) {                  /* 0x0113C2..0x0113C8 btst.b #$0, $c(a2) ; beq.b $113e0 */
            wr16(m, a2 + 0x0Cu, (uint16_t)(rd16(m, a2 + 0x0Cu) ^ 0x0100u)); /* 0x0113CA eori.w #$100, $c(a2) */
        }
    } else if (vx < 0) {
        if ((rd8(m, a2 + 0x0Cu) & 0x01u) == 0u) {                  /* 0x0113D2..0x0113D8 btst.b #$0, $c(a2) ; bne.b $113e0 */
            wr16(m, a2 + 0x0Cu, (uint16_t)(rd16(m, a2 + 0x0Cu) ^ 0x0100u)); /* 0x0113DA eori.w #$100, $c(a2) */
        }
    }

    wr32(m, a2 + 0x3Cu, 0u);                                       /* 0x0113E0 clr.l $3c(a2) */
    wr16(m, a2 + 0xA8u, 0x0030u);                                  /* 0x0113E4 move.w #$30, $a8(a2) */
    r->d[7] = 1u;                                                  /* 0x0113EA moveq #$1, d7 */
    wr32(m, a2 + 0x34u, r->d[0]);                                  /* 0x0113EC move.l d0, $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                       /* 0x0113F0 clr.l $38(a2) */
    wr32(m, a2 + 0x40u, 0u);                                       /* 0x0113F4 clr.l $40(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                  /* 0x0113F8 move.w #$b, $10(a2) */
    wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x20u));                      /* 0x0113FE move.w $20(a2), $1e(a2) */
    wr16(m, a2 + 0x62u, 0u);                                       /* 0x011404 clr.w $62(a2) */
    wr16(m, a2 + 0x54u, 0u);                                       /* 0x011408 clr.w $54(a2) */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) == 0u) {                      /* 0x01140C..0x011412 btst.b #$0, $c(a2) ; bne.b $11418 */
        wr32(m, a2 + 0x34u, (uint32_t)(-(int32_t)rd32(m, a2 + 0x34u))); /* 0x011414 neg.l $34(a2) */
    }

    if (rd8(m, r->a[4] + 0x06u) == 2u) {                           /* 0x011448..0x01144E cmpi.b #$2, $6(a4) ; bne.b $1146e (no capture reaches it yet) */
        wr32(m, a2 + 0x38u, 0x00002000u);                          /* 0x011450 */
        wr32(m, a2 + 0x40u, 0xFFFFA000u);                          /* 0x011458 */
        r->d[7] = 2u;                                              /* 0x011460 */
        if ((rd8(m, a2 + 0x0Cu) & 0x01u) == 0u) {                  /* 0x011462..0x011468 */
            wr32(m, a2 + 0x38u, (uint32_t)(-(int32_t)rd32(m, a2 + 0x38u))); /* 0x01146A */
        }
    }

    sp = r->a[7];
    hi = r->d[0] & 0xFFFF0000u;
    push_long(m, r, 0x00011472u);                                  /* 0x01146E jsr $66de.w */
    if (Kk_0066DE(m, r) < 0) {
        if (r->a[7] != sp - 4u) return -1;
        s_fix_03c558(m, r, hi);
        push_word(m, r, 1u);                                       /* 0x006902 move.w #$1, -(a7) */
        push_long(m, r, 0x0000690Au);                              /* 0x006906 jsr $a86.w */
        r->pc = 0x000A86u;
        return 0;
    }

    /* 0x011418..0x011472 (post-yield loop; no capture reaches it yet, not counted) */
    return -1;
}
