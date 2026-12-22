/* ROM 0x015D30: fighter jumping attack move: look up animation A4, clear velocities, face opponent,
 * wait for A4+6 via Kk_0066DE (yielding at 0x000A86), launch arc, play landing sounds, and exit to 0x0153A4. */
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

/* jsr $66de.w: per-frame wait of the fighters; the usual path leaves through jsr $a86 (yield) and the task
 * goes on at the return address in a later frame. Kk_0066DE returns -1 just before that yield and keeps only the
 * low word of D0 from 0x03C558: redo the high halves here. 1 = yielded, 0 = it came back, -1 = not covered. */
static int frame(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], hi = r->d[0] & 0xFFFF0000u, a2 = r->a[2], hb, e, n, i;

    if (Kk_0066DE(m, r) >= 0) return 0;
    if (r->a[7] != sp) return -1;
    if ((rd8(m, a2) & 0x04u) == 0u && (hb = rd32(m, r->a[4] + 8u)) != 0u) {
        if ((rd8(m, a2 + 0x0Cu) & 0x01u) == 0u) {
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
    push_word(m, r, 1u);
    push_long(m, r, 0x0000690Au);
    r->pc = 0x000A86u;
    return 1;
}

int Kk_015D30(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x015D64u: goto L_015D64;
    case 0x015DB8u: goto L_015DB8;
    case 0x015DFCu: goto L_015DFC;
    default: goto L_015D30;
    }
L_015D30:
    push_long(m, r, 0x015D34u);                                        /* 0x015D30 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x015D34 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x015D38 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x015D3C clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x015D40 clr.l $40(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x015D44 clr.w $62(a2) */
    wr16(m, a2 + 0x54u, 0u);                                           /* 0x015D48 clr.w $54(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                      /* 0x015D4C move.w #$b, $10(a2) */
    push_long(m, r, 0x015D56u);                                        /* 0x015D52 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
L_015D56:
    if (rd8(m, r->a[4] + 0x06u) != 0u) goto L_015D6A;                  /* 0x015D56..0x015D5A tst.b $6(a4) ; bne.b $15d6a */
    push_long(m, r, r->d[6]);                                          /* 0x015D5C movem.l d6, -(a7) */
    push_long(m, r, 0x015D64u);                                        /* 0x015D60 jsr $66de.w */
    { int k = frame(m, r); if (k != 0) return k < 0 ? -1 : 0; }
L_015D64:
    r->d[6] = rd32(m, r->a[7]);                                        /* 0x015D64 movem.l (a7)+, d6 */
    r->a[7] += 4u;
    goto L_015D56;                                                     /* 0x015D68 bra.b $15d56 */
L_015D6A:
    r->a[4] += 0x10u;                                                  /* 0x015D6A lea.l $10(a4), a4 */
    wr16(m, a2 + 0x08u, 0x0001u);                                      /* 0x015D6E move.w #$1, $8(a2) */
    wr32(m, a2 + 0x34u, 0x34000u);                                     /* 0x015D74 move.l #$34000, $34(a2) */
    wr32(m, a2 + 0x3Cu, 0x38000u);                                     /* 0x015D7C move.l #$38000, $3c(a2) */
    wr32(m, a2 + 0x40u, 0xFFFFB000u);                                  /* 0x015D84 move.l #$ffffb000, $40(a2) */
    r->d[7] = 0x0u;                                                    /* 0x015D8C moveq #$0, d7 */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) == 0u) goto L_015D9A;             /* 0x015D8E..0x015D94 btst.b #$0, $c(a2) ; beq.b $15d9a */
    wr32(m, a2 + 0x34u, 0u - rd32(m, a2 + 0x34u));                     /* 0x015D96 neg.l $34(a2) */
L_015D9A:
    if ((uint16_t)r->d[7] != 0u) goto L_015DAE;                        /* 0x015D9A..0x015D9C tst.w d7 ; bne.b $15dae */
    if ((int32_t)rd32(m, a2 + 0x3Cu) >= 0) goto L_015DAE;              /* 0x015D9E..0x015DA2 tst.l $3c(a2) ; bpl.b $15dae */
    r->a[4] += 0x10u;                                                  /* 0x015DA4 lea.l $10(a4), a4 */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x015DA8 clr.w $62(a2) */
    r->d[7] = 0xFFFFFFFFu;                                             /* 0x015DAC moveq #$ff, d7 */
L_015DAE:
    if (rd32(m, a2 + 0x08u) == 0u) goto L_015DBA;                      /* 0x015DAE..0x015DB2 tst.l $8(a2) ; beq.b $15dba */
    push_long(m, r, 0x015DB8u);                                        /* 0x015DB4 jsr $66de.w */
    { int k = frame(m, r); if (k != 0) return k < 0 ? -1 : 0; }
L_015DB8:
    goto L_015D9A;                                                     /* 0x015DB8 bra.b $15d9a */
L_015DBA:
    if (play_sound(m, r, 0x96u, 0x015DC8u) < 0) return -1;             /* 0x015DBA..0x015DC8 jsr $7c16.l, sound 0x96 */
    if (play_sound(m, r, 0xAEu, 0x015DDAu) < 0) return -1;             /* 0x015DCC..0x015DDA jsr $7c16.l, sound 0xAE */
    r->a[4] += 0x10u;                                                  /* 0x015DDE lea.l $10(a4), a4 */
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x015DE2 clr.l $34(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x015DE6 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x015DEA clr.l $40(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x015DEE clr.w $62(a2) */
L_015DF2:
    if (rd16(m, a2 + 0x5Eu) != 0u) goto L_015DFE;                      /* 0x015DF2..0x015DF6 tst.w $5e(a2) ; bne.b $15dfe */
    push_long(m, r, 0x015DFCu);                                        /* 0x015DF8 jsr $66de.w */
    { int k = frame(m, r); if (k != 0) return k < 0 ? -1 : 0; }
L_015DFC:
    goto L_015DF2;                                                     /* 0x015DFC bra.b $15df2 */
L_015DFE:
    wr16(m, a2 + 0x5Eu, 0u);                                           /* 0x015DFE..0x015E02 clr.w $5e(a2) ; bra.w $153a4 */
    r->pc = 0x0153A4u; return 0;
}
