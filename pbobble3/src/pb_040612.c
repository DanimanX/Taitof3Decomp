/* ROM 0x040612: check credit threshold via 00280E; if negative, spawn task 1 at 12EAD8 via trap #1 and wait via trap #5 until start pressed or threshold clears, then kill tasks via trap #2 and clear flags. */
#include "pb_auto.h"

/* partial 0x00280E: add (A2, D6.w*8) to A5, subtract A5-0x241E from D0.w, and clear D0 if signed <= 0 or A5-0x2420 != 0. */
static int sub_00280E(const f3mem_t *m, f3regs_t *r)
{
    uint16_t dst, src, diff;

    r->a[5] += rd32(m, r->a[2] + (uint32_t)((int32_t)(int16_t)r->d[6] * 8)); /* 0x00280E adda.l (a2, d6.w * 8), a5 */

    dst = (uint16_t)r->d[0];
    src = rd16(m, r->a[5] - 0x241Eu);
    diff = (uint16_t)(dst - src);
    r->d[0] = set_word(r->d[0], diff);             /* 0x002812 sub.w -$241e(a5), d0 */
    r->sr = (uint16_t)((r->sr & ~0x001Fu) | ((dst < src) ? 0x0011u : 0u));

    if ((int16_t)dst <= (int16_t)src ||             /* 0x002816 ble.b $281e */
        rd16(m, r->a[5] - 0x2420u) != 0u) {         /* 0x002818..0x00281C tst.w -$2420(a5) ; beq.b $2820 */
        r->d[0] = 0u;                               /* 0x00281E moveq #$0, d0 */
    }

    r->a[7] += 4u;                                  /* 0x002820..0x002828 bra.b $2828 ; rts */
    return 0;
}

/* partial 0x000F9E: TRAP #2 handler; clear task mask bits in A5-0x29B8 (excluding task 0 and self). */
static int trap2_000F9E(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t exc_sp = sp - 8u;
    uint32_t save_sp = exc_sp - 8u;
    uint32_t d0, d1;

    wr16(m, sp - 2u, 0x0088u);                      /* trap #2 exception frame */
    wr32(m, sp - 6u, ret_pc);
    wr16(m, sp - 8u, r->sr);
    r->sr |= 0x0700u;                               /* 0x000F9E ori.w #$700, sr */

    r->a[7] = save_sp;                              /* 0x000FA2 movem.l d0-d1, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);

    d0 = rd32(m, save_sp + 0x10u);                  /* 0x000FA6 move.l $10(a7), d0 */
    d1 = set_word(r->d[1], rd16(m, a5 - 0x29BAu));  /* 0x000FAA move.w -$29ba(a5), d1 */
    d0 &= ~(1u << (d1 & 31u));                      /* 0x000FAE bclr d1, d0 */
    d0 &= 0xFFFFFFFEu;                              /* 0x000FB0 andi.l #$fffffffe, d0 */
    d0 = ~d0;                                       /* 0x000FB6 not.l d0 */
    wr32(m, a5 - 0x29B8u, rd32(m, a5 - 0x29B8u) & d0); /* 0x000FB8 and.l d0, -$29b8(a5) */

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x000FBC movem.l (a7)+, d0-d1 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->sr = rd16(m, exc_sp);                        /* 0x000FC0 rte */
    r->a[7] = sp;
    return 0;
}

int Pb_040612(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int rc;

    switch (r->pc) {
    case 0x0004063Eu:
        goto L_04063E;
    default:
        break;
    }

    push_long(m, r, 0x00040618u);                   /* 0x040612 jsr $280e.l */
    if ((rc = sub_00280E(m, r)) < 0) return rc;
    a5 = r->a[5];
    r->d[0] = set_word(r->d[0], (uint16_t)(int16_t)(int8_t)r->d[0]); /* 0x040618 ext.w d0 */
    if ((int16_t)(uint16_t)r->d[0] >= 0) {          /* 0x04061A bpl.b $4065e */
        goto L_04065E;
    }

    wr8(m, a5 - 0x04DEu, 0x00u);                    /* 0x04061C clr.b -$4de(a5) */
    wr8(m, a5 - 0x04E6u, (uint8_t)(rd8(m, a5 - 0x04E6u) | 0x04u)); /* 0x040620 bset.b #$2, -$4e6(a5) */
    wr8(m, a5 - 0x1B58u, rd8(m, a5 - 0x0695u));     /* 0x040626 move.b -$695(a5), -$1b58(a5) */
    push_long(m, r, 0x00000001u);                   /* 0x04062C move.l #$1, -(a7) */
    r->sr &= 0xFFF0u;
    push_long(m, r, 0x0012EAD8u);                   /* 0x040632 pea.l $12ead8.l */
    push_word(m, r, 0x0084u);                       /* 0x040638 trap #$1 */
    push_long(m, r, 0x0004063Au);
    push_word(m, r, r->sr);
    if ((rc = Pb_001006(m, r)) < 0) return rc;
    r->a[7] += 8u;                                  /* 0x04063A addq.l #$8, a7 */
    r->pc = 0x0004063Cu;                            /* 0x04063C trap #$5 */
    return 0;

L_04063E:
    if (rd8(m, a5 - 0x0690u) != 0u) {               /* 0x04063E..0x040642 tst.b -$690(a5) ; beq.b $40654 */
        if ((rd8(m, a5 - 0x06ABu) & 0x80u) != 0u) { /* 0x040644..0x04064A btst.b #$7, -$6ab(a5) ; bne.b $4065e */
            goto L_04065E;
        }
        if ((rd8(m, a5 - 0x06A7u) & 0x80u) != 0u) { /* 0x04064C..0x040652 btst.b #$7, -$6a7(a5) ; bne.b $4065e */
            goto L_04065E;
        }
    }

    push_long(m, r, 0x0004065Au);                   /* 0x040654 jsr $280e.l */
    if ((rc = sub_00280E(m, r)) < 0) return rc;
    a5 = r->a[5];
    r->d[0] = set_word(r->d[0], (uint16_t)(int16_t)(int8_t)r->d[0]); /* 0x04065A ext.w d0 */
    if ((int16_t)(uint16_t)r->d[0] < 0) {           /* 0x04065C bmi.b $4063c */
        r->pc = 0x0004063Cu;                        /* 0x04063C trap #$5 */
        return 0;
    }

L_04065E:
    push_long(m, r, 0x00001FFAu);                   /* 0x04065E move.l #$1ffa, -(a7) */
    r->sr &= 0xFFF0u;
    trap2_000F9E(m, r, 0x00040666u);                /* 0x040664 trap #$2 */
    r->a[7] += 4u;                                  /* 0x040666 addq.l #$4, a7 */
    wr8(m, a5 - 0x04E6u, (uint8_t)(rd8(m, a5 - 0x04E6u) & (uint8_t)~0x01u)); /* 0x040668 bclr.b #$0, -$4e6(a5) */
    wr8(m, a5 - 0x04E6u, (uint8_t)(rd8(m, a5 - 0x04E6u) & (uint8_t)~0x04u)); /* 0x04066E bclr.b #$2, -$4e6(a5) */
    wr8(m, a5 + 0x2F6Au, 0x00u);                    /* 0x040674 sf.b $2f6a(a5) */
    wr8(m, a5 + 0x2F6Bu, 0x00u);                    /* 0x040678 sf.b $2f6b(a5) */
    r->pc = rd32(m, r->a[7]);                       /* 0x04067C rts */
    r->a[7] += 4u;
    return 0;
}
