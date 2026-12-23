/* ROM 0x016C56: run fighter state 4 (neutral jump); initialize via 0x016BEA if A2+0 bit 7 is clear, then jump to 0x0058A2. */
#include "kk_auto.h"

/* ROM 0x016BEA: set fighter A2 into guard/block recovery state (anim 0x47), run animation loop via Kk_0066DE until A2+0x5E != 0, then clear bit 7 of A2+0 and return -1 in D0. */
static int sKk_016BEA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    wr8(m, a2 + 3u, (uint8_t)(rd8(m, a2 + 3u) | 0x04u));           /* 0x016BEA bset.b #$2,$3(a2) */
    wr8(m, a2 + 3u, (uint8_t)(rd8(m, a2 + 3u) & ~0x02u));          /* 0x016BF0 bclr.b #$1,$3(a2) */
    wr32(m, a2 + 0x34u, 0u);                                       /* 0x016BF6 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                       /* 0x016BFA clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                       /* 0x016BFE clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                       /* 0x016C02 clr.l $40(a2) */
    wr16(m, a2 + 0x96u, 0u);                                       /* 0x016C06 clr.w $96(a2) */
    wr16(m, a2 + 0x98u, 0u);                                       /* 0x016C0A clr.w $98(a2) */
    wr16(m, a2 + 0x9Cu, 0u);                                       /* 0x016C0E clr.w $9c(a2) */
    wr16(m, a2 + 0xA0u, 0u);                                       /* 0x016C12 clr.w $a0(a2) */
    wr16(m, a2 + 0xA2u, 0u);                                       /* 0x016C16 clr.w $a2(a2) */
    wr16(m, a2 + 0xA4u, 0u);                                       /* 0x016C1A clr.w $a4(a2) */
    wr16(m, a2 + 0x5Au, 0x0047u);                                  /* 0x016C1E move.w #$47,$5a(a2) */

    push_long(m, r, 0x00016C28u);                                  /* 0x016C24 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) {
        return -1;
    }

    wr16(m, a2 + 0x62u, 0u);                                       /* 0x016C28 clr.w $62(a2) */
    wr16(m, a2 + 0x10u, 0x000Au);                                  /* 0x016C2C move.w #$a,$10(a2) */

    push_long(m, r, 0x00016C36u);                                  /* 0x016C32 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) {
        return -1;
    }

    while (rd16(m, a2 + 0x5Eu) == 0u) {                            /* 0x016C36..0x016C3A tst.w $5e(a2) ; beq.b $16c4a */
        wr8(m, a2 + 0x67u, (uint8_t)(rd8(m, a2 + 0x67u) | 0x0Fu)); /* 0x016C4A ori.b #$f,$67(a2) */
        push_long(m, r, 0x00016C54u);                              /* 0x016C50 jsr $66de.w */
        r->pc = 0x0066DEu;
        if (Kk_0066DE(m, r) < 0) {
            return -1;
        }
        if (r->pc == 0x000A86u) return 0;                      /* yielded: the task resumes at 0x016C54 */
    }                                                              /* 0x016C54 bra.b $16c36 */

    wr8(m, a2, (uint8_t)(rd8(m, a2) & ~0x80u));                    /* 0x016C3C bclr.b #$7,$0(a2) */
    wr16(m, a2 + 0x5Eu, 0u);                                       /* 0x016C42 clr.w $5e(a2) */
    r->d[0] = 0xFFFFFFFFu;                                         /* 0x016C46 moveq #$ff,d0 */
    r->a[7] += 4u;                                                 /* 0x016C48 rts */
    return 0;
}

/* ROM 0x005A70: reset airborne/jump state on landing and return to ($78(A2)). */
static int sKk_005A70(const f3mem_t *m, f3regs_t *r)
{
    r->pc = 0x005A70u;                                             /* the landing and its wait are in Kk_005A74 */
    return Kk_005A74(m, r);
}

int Kk_016C56(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    if (r->pc == 0x016C62u) goto L_016C62;                           /* back from the call, which yielded */
    if ((rd8(m, a2) & 0x80u) == 0u) {                              /* 0x016C56..0x016C5C btst.b #$7,$0(a2) ; bne.b $16c68 */
        push_long(m, r, 0x00016C62u);                              /* 0x016C5E jsr $16bea(pc) */
        if (sKk_016BEA(m, r) < 0) {
            return -1;
        }
        if (r->pc == 0x000A86u) return 0;                      /* yielded inside the callee */
L_016C62:
        wr16(m, a2 + 0x58u, 0x0004u);                              /* 0x016C62 move.w #$4,$58(a2) */
    }

    /* 0x016C68 jmp $58a2.w */
    if ((rd8(m, a2) & 0x80u) == 0u) {                              /* 0x0058A2..0x0058A8 btst.b #$7,$0(a2) ; bne.w $5922 */
        wr16(m, a2 + 0x5Au, 0x0005u);                              /* 0x0058AC move.w #$5,$5a(a2) */
        wr32(m, a2 + 0x34u, 0u);                                   /* 0x0058B2 clr.l $34(a2) */
        push_long(m, r, 0x000058F2u);                              /* 0x0058EE jsr $66d0(pc) */
        if (Kk_0066D0(m, r) < 0) {
            return -1;
        }
        wr8(m, a2 + 3u, (uint8_t)(rd8(m, a2 + 3u) & ~0x02u));      /* 0x0058F2 bclr.b #$1,$3(a2) */
        wr8(m, a2 + 3u, (uint8_t)(rd8(m, a2 + 3u) | 0x04u));       /* 0x0058F8 bset.b #$2,$3(a2) */
        wr32(m, a2 + 0x38u, 0u);                                   /* 0x0058FE clr.l $38(a2) */
        wr32(m, a2 + 0x3Cu, rd32(m, a2 + 0x4Cu));                  /* 0x005902 move.l $4c(a2),$3c(a2) */
        wr32(m, a2 + 0x40u, rd32(m, a2 + 0x50u));                  /* 0x005908 move.l $50(a2),$40(a2) */
        wr16(m, a2 + 0x10u, 0x000Au);                              /* 0x00590E move.w #$a,$10(a2) */
        wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x20u));                  /* 0x005914 move.w $20(a2),$1e(a2) */
        wr16(m, a2 + 0xA8u, 0x0030u);                              /* 0x00591A move.w #$30,$a8(a2) */
    } else if ((int32_t)rd32(m, a2 + 8u) <= 0) {                   /* 0x005922..0x005926 tst.l $8(a2) ; bgt.b $5930 */
        wr32(m, a2 + 8u, 0u);                                      /* 0x005928 clr.l $8(a2) */
        return sKk_005A70(m, r);                                   /* 0x00592C bra.w $5a70 */
    }

    wr16(m, a2 + 0x62u, rd16(m, a2 + 0xA2u));                      /* 0x005930 move.w $a2(a2),$62(a2) */
    push_long(m, r, 0x0000593Au);                                  /* 0x005936 jsr $66de(pc) */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) {
        return -1;
    }
    if (r->pc == 0x000A86u) return 0;                          /* yielded: the task resumes at 0x00593A */
    wr16(m, a2 + 0xA2u, rd16(m, a2 + 0x62u));                      /* 0x00593A move.w $62(a2),$a2(a2) */
    r->a[0] = rd32(m, a2 + 0x78u);                                 /* 0x005940 movea.l $78(a2),a0 */
    { r->pc = r->a[0]; return 0; }                                                      /* 0x005944 jmp (a0) (stack untouched) */
}
