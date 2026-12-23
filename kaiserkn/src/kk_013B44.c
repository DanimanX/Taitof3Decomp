/* ROM 0x013B44: set fighter A2 into guard/block recovery state (anim 0x47), run animation loop via Kk_0066DE until A2+0x5E != 0, then clear bit 7 of A2+0 and return -1 in D0. */
#include "kk_auto.h"

int Kk_013B44(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    if (r->pc == 0x013BAEu) goto L_013BAE;                           /* back from the call, which yielded */
    wr8(m, a2 + 3u, (uint8_t)(rd8(m, a2 + 3u) | 0x04u));           /* 0x013B44 bset.b #$2,$3(a2) */
    wr8(m, a2 + 3u, (uint8_t)(rd8(m, a2 + 3u) & ~0x02u));          /* 0x013B4A bclr.b #$1,$3(a2) */
    wr32(m, a2 + 0x34u, 0u);                                       /* 0x013B50 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                       /* 0x013B54 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                       /* 0x013B58 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                       /* 0x013B5C clr.l $40(a2) */
    wr16(m, a2 + 0x96u, 0u);                                       /* 0x013B60 clr.w $96(a2) */
    wr16(m, a2 + 0x98u, 0u);                                       /* 0x013B64 clr.w $98(a2) */
    wr16(m, a2 + 0x9Cu, 0u);                                       /* 0x013B68 clr.w $9c(a2) */
    wr16(m, a2 + 0xA0u, 0u);                                       /* 0x013B6C clr.w $a0(a2) */
    wr16(m, a2 + 0xA2u, 0u);                                       /* 0x013B70 clr.w $a2(a2) */
    wr16(m, a2 + 0xA4u, 0u);                                       /* 0x013B74 clr.w $a4(a2) */
    wr16(m, a2 + 0x5Au, 0x0047u);                                  /* 0x013B78 move.w #$47,$5a(a2) */

    push_long(m, r, 0x00013B82u);                                  /* 0x013B7E jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) {
        return -1;
    }

    wr16(m, a2 + 0x62u, 0u);                                       /* 0x013B82 clr.w $62(a2) */
    wr16(m, a2 + 0x10u, 0x000Au);                                  /* 0x013B86 move.w #$a,$10(a2) */

    push_long(m, r, 0x00013B90u);                                  /* 0x013B8C jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) {
        return -1;
    }

    while (rd16(m, a2 + 0x5Eu) == 0u) {                            /* 0x013B90..0x013B94 tst.w $5e(a2) ; beq.b $13ba4 */
        wr8(m, a2 + 0x67u, (uint8_t)(rd8(m, a2 + 0x67u) | 0x0Fu)); /* 0x013BA4 ori.b #$f,$67(a2) */
        push_long(m, r, 0x00013BAEu);                              /* 0x013BAA jsr $66de.w */
        r->pc = 0x0066DEu;
        if (Kk_0066DE(m, r) < 0) {
            return -1;
        }
        if (r->pc == 0x000A86u) return 0;                      /* yielded: the task resumes at 0x013BAE */
L_013BAE: ;
    }                                                              /* 0x013BAE bra.b $13b90 */

    wr8(m, a2, (uint8_t)(rd8(m, a2) & ~0x80u));                    /* 0x013B96 bclr.b #$7,$0(a2) */
    wr16(m, a2 + 0x5Eu, 0u);                                       /* 0x013B9C clr.w $5e(a2) */
    r->d[0] = 0xFFFFFFFFu;                                         /* 0x013BA0 moveq #$ff,d0 */
    r->pc = rd32(m, r->a[7]);                                      /* 0x013BA2 rts */
    r->a[7] += 4u;
    return 0;
}
