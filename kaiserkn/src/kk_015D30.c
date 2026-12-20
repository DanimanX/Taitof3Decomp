/* ROM 0x015D30: fighter jumping attack move: look up animation A4, clear velocities, face opponent,
 * wait for A4+6 via Kk_0066DE (yielding at 0x000A86), launch arc, play landing sounds, and exit to 0x0153A4. */
#include "kk_auto.h"

/* 0x03C558 keeps D0 as a long; Kk_0066DE's static copy truncates it to a word, so redo the high
 * halves of the hitbox entries and of D0 (same fix as kk_00FA3A/kk_00FA44). hi = D0's high word before. */
static void s_fix_03c558(const f3mem_t *m, f3regs_t *r, uint32_t hi)
{
    uint32_t a2 = r->a[2], hb, e, n, i;
    if (rd8(m, a2) & 0x04u) return;                     /* 0x0068DE: not called */
    hb = rd32(m, r->a[4] + 8u);
    if (hb == 0u) return;                               /* 0x03C56C */
    if (!(rd8(m, a2 + 0x0Cu) & 0x01u)) {                /* 0x03C5A8..0x03C5BC */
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

int Kk_015D30(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t sp, hi;

    push_long(m, r, 0x00015D34u);                       /* 0x015D30 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;

    wr32(m, a2 + 0x34u, 0u);                            /* 0x015D34 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                            /* 0x015D38 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                            /* 0x015D3C clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                            /* 0x015D40 clr.l $40(a2) */
    wr16(m, a2 + 0x62u, 0u);                            /* 0x015D44 clr.w $62(a2) */
    wr16(m, a2 + 0x54u, 0u);                            /* 0x015D48 clr.w $54(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                       /* 0x015D4C move.w #$b, $10(a2) */

    push_long(m, r, 0x00015D56u);                       /* 0x015D52 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;

    while (rd8(m, r->a[4] + 6u) == 0u) {                /* 0x015D56..0x015D5A tst.b $6(a4) ; bne.b $15d6a */
        push_long(m, r, r->d[6]);                       /* 0x015D5C movem.l d6, -(a7) */
        sp = r->a[7];
        hi = r->d[0] & 0xFFFF0000u;
        push_long(m, r, 0x00015D64u);                   /* 0x015D60 jsr $66de.w */
        if (Kk_0066DE(m, r) < 0) {
            if (r->a[7] != sp - 4u) return -1;
            s_fix_03c558(m, r, hi);
            push_word(m, r, 1u);                        /* 0x006902 move.w #1, -(a7) */
            push_long(m, r, 0x0000690Au);               /* 0x006906 jsr $a86.w */
            r->pc = 0x000A86u;
            return 0;
        }
        r->d[6] = rd32(m, r->a[7]);                     /* 0x015D64 movem.l (a7)+, d6 */
        r->a[7] += 4u;                                  /* 0x015D68 bra.b $15d56 */
    }

    /* 0x015D6A..0x015E02 (no capture reaches it yet, not counted) */
    r->a[4] += 0x10u;                                   /* 0x015D6A lea.l $10(a4), a4 */
    wr16(m, a2 + 0x08u, 0x0001u);                       /* 0x015D6E move.w #$1, $8(a2) */
    wr32(m, a2 + 0x34u, 0x00034000u);                   /* 0x015D74 move.l #$34000, $34(a2) */
    wr32(m, a2 + 0x3Cu, 0x00038000u);                   /* 0x015D7C move.l #$38000, $3c(a2) */
    wr32(m, a2 + 0x40u, 0xFFFFB000u);                   /* 0x015D84 move.l #$ffffb000, $40(a2) */
    r->d[7] = 0u;                                       /* 0x015D8C moveq #$0, d7 */
    if ((rd8(m, a2 + 0x0Cu) & 1u) != 0u) {              /* 0x015D8E..0x015D94 btst.b #$0, $c(a2) ; beq */
        wr32(m, a2 + 0x34u, 0u - rd32(m, a2 + 0x34u));  /* 0x015D96 neg.l $34(a2) */
    }

    for (;;) {
        if ((uint16_t)r->d[7] == 0u && (int32_t)rd32(m, a2 + 0x3Cu) < 0) { /* 0x015D9A..0x015DA2 */
            r->a[4] += 0x10u;                           /* 0x015DA4 lea.l $10(a4), a4 */
            wr16(m, a2 + 0x62u, 0u);                    /* 0x015DA8 clr.w $62(a2) */
            r->d[7] = 0xFFFFFFFFu;                      /* 0x015DAC moveq #$ff, d7 */
        }
        if (rd32(m, a2 + 0x08u) == 0u) {                /* 0x015DAE..0x015DB2 tst.l $8(a2) ; beq */
            break;
        }
        sp = r->a[7];
        hi = r->d[0] & 0xFFFF0000u;
        push_long(m, r, 0x00015DB8u);                   /* 0x015DB4 jsr $66de.w */
        if (Kk_0066DE(m, r) < 0) {
            if (r->a[7] != sp - 4u) return -1;
            s_fix_03c558(m, r, hi);
            push_word(m, r, 1u);
            push_long(m, r, 0x0000690Au);
            r->pc = 0x000A86u;
            return 0;
        }
    }

    push_long(m, r, r->d[0]);                           /* 0x015DBA movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], 0x0096u);               /* 0x015DBE move.w #$96, d0 */
    push_long(m, r, 0x00015DC8u);                       /* 0x015DC2 jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) return -1;
    r->d[0] = rd32(m, r->a[7]); r->a[7] += 4u;          /* 0x015DC8 movem.l (a7)+, d0 */

    push_long(m, r, r->d[0]);                           /* 0x015DCC movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], 0x00AEu);               /* 0x015DD0 move.w #$ae, d0 */
    push_long(m, r, 0x00015DD4u);                       /* 0x015DD4 jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) return -1;
    r->d[0] = rd32(m, r->a[7]); r->a[7] += 4u;          /* 0x015DDA movem.l (a7)+, d0 */

    r->a[4] += 0x10u;                                   /* 0x015DDE lea.l $10(a4), a4 */
    wr32(m, a2 + 0x34u, 0u);                            /* 0x015DE2 clr.l $34(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                            /* 0x015DE6 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                            /* 0x015DEA clr.l $40(a2) */
    wr16(m, a2 + 0x62u, 0u);                            /* 0x015DEE clr.w $62(a2) */

    while (rd16(m, a2 + 0x5Eu) == 0u) {                 /* 0x015DF2..0x015DF6 tst.w $5e(a2) ; bne */
        sp = r->a[7];
        hi = r->d[0] & 0xFFFF0000u;
        push_long(m, r, 0x00015DFCu);                   /* 0x015DF8 jsr $66de.w */
        if (Kk_0066DE(m, r) < 0) {
            if (r->a[7] != sp - 4u) return -1;
            s_fix_03c558(m, r, hi);
            push_word(m, r, 1u);
            push_long(m, r, 0x0000690Au);
            r->pc = 0x000A86u;
            return 0;
        }
    }

    wr16(m, a2 + 0x5Eu, 0u);                            /* 0x015DFE clr.w $5e(a2) */
    r->pc = 0x000153A4u;                                /* 0x015E02 bra.w $153a4 */
    return 0;
}
