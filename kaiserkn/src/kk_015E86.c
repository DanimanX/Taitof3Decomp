/* ROM 0x015E86: fighter A2 slides forward (3 pixels per frame, 0x2000 less each frame) until the script marks the stop at A4+6
 * (sound 0x96), then waits with 0x0066DE for the end of the animation (+0x5E) and leaves to the dispatcher 0x0153A4. */
#include "kk_auto.h"

/* movem.l d0,-(a7) ; move.w #sound,d0 ; jsr $7c16.l ; movem.l (a7)+,d0 */
static int play_sound(const f3mem_t *m, f3regs_t *r, uint16_t sound, uint32_t ret)
{
    push_long(m, r, r->d[0]);
    r->d[0] = set_word(r->d[0], sound);
    push_long(m, r, ret);
    if (Kk_007C16(m, r) < 0) return -1;
    r->d[0] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    return 0;
}

int Kk_015E86(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x015F04u: goto L_015F04;
    default: goto L_015E86;
    }
L_015E86:
    push_long(m, r, 0x015E8Au);                                        /* 0x015E86 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    wr32(m, a2 + 0x34u, 0x30000u);                                     /* 0x015E8A move.l #$30000, $34(a2) */
    wr32(m, a2 + 0x38u, 0xFFFFE000u);                                  /* 0x015E92 move.l #$ffffe000, $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x015E9A clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x015E9E clr.l $40(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                      /* 0x015EA2 move.w #$b, $10(a2) */
    wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x20u));                          /* 0x015EA8 move.w $20(a2), $1e(a2) */
    wr16(m, a2 + 0xA8u, 0x0030u);                                      /* 0x015EAE move.w #$30, $a8(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x015EB4 clr.w $62(a2) */
    wr16(m, a2 + 0x54u, 0u);                                           /* 0x015EB8 clr.w $54(a2) */
    push_long(m, r, 0x015EC0u);                                        /* 0x015EBC jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) == 0u) goto L_015ED0;             /* 0x015EC0..0x015EC6 btst.b #$0, $c(a2) ; beq.b $15ed0 */
    wr32(m, a2 + 0x34u, 0u - rd32(m, a2 + 0x34u));                     /* 0x015EC8 neg.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u - rd32(m, a2 + 0x38u));                     /* 0x015ECC neg.l $38(a2) */
L_015ED0:
    if (rd16(m, a2 + 0x5Eu) != 0u) goto L_015F06;                      /* 0x015ED0..0x015ED4 tst.w $5e(a2) ; bne.b $15f06 */
    if (rd32(m, a2 + 0x34u) == 0u) goto L_015F00;                      /* 0x015ED6..0x015EDA tst.l $34(a2) ; beq.b $15f00 */
    if (rd8(m, r->a[4] + 0x06u) == 0u) goto L_015F00;                  /* 0x015EDC..0x015EE0 tst.b $6(a4) ; beq.b $15f00 */
    wr16(m, a2 + 0xA8u, 0u);                                           /* 0x015EE2 clr.w $a8(a2) */
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x015EE6 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x015EEA clr.l $38(a2) */
    if (play_sound(m, r, 0x96u, 0x015EFCu) < 0) return -1;             /* 0x015EEE..0x015EFC jsr $7c16.l, sound 0x96 */
L_015F00:
    push_long(m, r, 0x015F04u);                                        /* 0x015F00 jsr $66de.w (yields inside) */
    r->pc = 0x0066DEu;
    return 0;
L_015F04:
    goto L_015ED0;                                                     /* 0x015F04 bra.b $15ed0 */
L_015F06:
    wr16(m, a2 + 0x5Eu, 0u);                                           /* 0x015F06..0x015F0A clr.w $5e(a2) ; bra.w $153a4 */
    r->pc = 0x0153A4u; return 0;
}
