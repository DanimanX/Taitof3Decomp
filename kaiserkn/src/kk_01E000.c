/* ROM 0x01E000: fighter animation state: set state 0xB, play sounds 0xAE and 0x73 via Kk_007C16, flip X velocity when facing left, select animation frame/offset, run Kk_0066DE loop until A2+0x5E is non-zero, then clear A2+0x5E and branch to 0x01CC12. */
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

int Kk_01E000(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x01E080u: goto L_01E080;
    default: goto L_01E000;
    }
L_01E000:
    wr16(m, a2 + 0x10u, 0x000Bu);                                      /* 0x01E000 move.w #$b, $10(a2) */
    if (play_sound(m, r, 0xAEu, 0x01E014u) < 0) return -1;             /* 0x01E006..0x01E014 jsr $7c16.l, sound 0xAE */
    if (play_sound(m, r, 0x73u, 0x01E026u) < 0) return -1;             /* 0x01E018..0x01E026 jsr $7c16.l, sound 0x73 */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) == 0u) goto L_01E036;             /* 0x01E02A..0x01E030 btst.b #$0, $c(a2) ; beq.b $1e036 */
    wr32(m, a2 + 0x34u, 0u - rd32(m, a2 + 0x34u));                     /* 0x01E032 neg.l $34(a2) */
L_01E036:
    if (rd16(m, a2 + 0x5Eu) != 0u) goto L_01E082;                      /* 0x01E036..0x01E03A tst.w $5e(a2) ; bne.b $1e082 */
    if ((rd8(m, a2) & 0x80u) == 0u) goto L_01E052;                     /* 0x01E03C..0x01E042 btst.b #$7, $0(a2) ; beq.b $1e052 */
    wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x22u));                          /* 0x01E044 move.w $22(a2), $1e(a2) */
    wr16(m, a2 + 0xA8u, 0x0020u);                                      /* 0x01E04A..0x01E050 move.w #$20, $a8(a2) ; bra.b $1e06c */
    goto L_01E06C;
L_01E052:
    if ((rd8(m, a2) & 0x40u) == 0u) goto L_01E066;                     /* 0x01E052..0x01E058 btst.b #$6, $0(a2) ; beq.b $1e066 */
    wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x22u));                          /* 0x01E05A move.w $22(a2), $1e(a2) */
    wr16(m, a2 + 0xA8u, 0u);                                           /* 0x01E060..0x01E064 clr.w $a8(a2) ; bra.b $1e06c */
    goto L_01E06C;
L_01E066:
    wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x20u));                          /* 0x01E066 move.w $20(a2), $1e(a2) */
L_01E06C:
    if (rd32(m, a2 + 0x34u) == 0u) goto L_01E07C;                      /* 0x01E06C..0x01E070 tst.l $34(a2) ; beq.b $1e07c */
    if (rd8(m, r->a[4] + 0x06u) == 0u) goto L_01E07C;                  /* 0x01E072..0x01E076 tst.b $6(a4) ; beq.b $1e07c */
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x01E078 clr.l $34(a2) */
L_01E07C:
    push_long(m, r, 0x01E080u);                                        /* 0x01E07C jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_01E080:
    goto L_01E036;                                                     /* 0x01E080 bra.b $1e036 */
L_01E082:
    wr16(m, a2 + 0x5Eu, 0u);                                           /* 0x01E082..0x01E086 clr.w $5e(a2) ; bra.w $1cc12 */
    r->pc = 0x01CC12u; return 0;
}
