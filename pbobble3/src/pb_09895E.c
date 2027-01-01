/* ROM 0x09895E: debug/stage-select coroutine body; adjust D0 with P1 up/down, display hex value via Pb_0056B2 until P1 button 1, reset tables via Pb_0989CE, then wait for A5+0x30D4 or P1 button 2 (segment-verified). */
#include "pb_auto.h"

/* ROM 0x0989FE: refresh player confirmation flags via Pb_098920 and update sprite draw queue via Pb_08A6C0. */
static int sub_0989FE(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    push_long(m, r, 0x00098A04u);                   /* 0x0989FE jsr $98920.l */
    if ((rc = Pb_098920(m, r)) < 0) return rc;
    push_long(m, r, 0x00098A0Au);                   /* 0x098A04 jsr $8a6c0.l */
    if ((rc = Pb_08A6C0(m, r)) < 0) return rc;
    r->a[7] += 4u;                                  /* 0x098A0A rts */
    return 0;
}

int Pb_09895E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int rc;

    switch (r->pc) {
    case 0x00098960u: goto L_098960;
    case 0x000989B6u: goto L_0989B6;
    case 0x000989CCu: goto L_0989CC;
    default: return -1;
    }

L_098960:
    if ((rd8(m, a5 - 0x06ABu) & 0x08u) != 0u) {     /* 0x098960..0x098966 btst.b #$3, -$6ab(a5) ; beq.w $9896c */
        r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 1u)); /* 0x09896A addq.w #$1, d0 */
    }
    if ((rd8(m, a5 - 0x06ABu) & 0x04u) != 0u) {     /* 0x09896C..0x098972 btst.b #$2, -$6ab(a5) ; beq.w $98978 */
        r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 1u)); /* 0x098976 subq.w #$1, d0 */
    }
    push_long(m, r, r->d[0]);                       /* 0x098978 movem.l d0, -(a7) */
    push_word(m, r, 0x0008u);                       /* 0x09897C move.w #$8, -(a7) */
    push_long(m, r, 0x0061C514u);                   /* 0x098980 pea.l $61c514.l */
    push_word(m, r, 0x0008u);                       /* 0x098986 move.w #$8, -(a7) */
    push_long(m, r, r->d[0]);                       /* 0x09898A move.l d0, -(a7) */
    push_long(m, r, 0x00098992u);                   /* 0x09898C jsr $56b2.l */
    if ((rc = Pb_0056B2(m, r)) < 0) return rc;
    r->a[7] += 12u;                                 /* 0x098992 lea.l $c(a7), a7 */
    r->d[0] = rd32(m, r->a[7]);                     /* 0x098996 movem.l (a7)+, d0 */
    r->a[7] += 4u;

    if ((rd8(m, a5 - 0x06ABu) & 0x10u) == 0u) {     /* 0x09899A..0x0989A0 btst.b #$4, -$6ab(a5) ; beq.b $9895e */
        r->pc = 0x0009895Eu;                        /* 0x09895E trap #$5 */
        return 0;
    }

    wr16(m, 0x0041F776u, (uint16_t)r->d[0]);        /* 0x0989A2 move.w d0, $41f776.l */
    wr8(m, 0x0041F85Eu, 0x01u);                     /* 0x0989A8 move.b #$1, $41f85e.l */
    push_long(m, r, 0x000989B4u);                   /* 0x0989B0 bsr.w $989ce */
    if ((rc = Pb_0989CE(m, r)) < 0) return rc;
    r->pc = 0x000989B4u;                            /* 0x0989B4 trap #$5 */
    return 0;

L_0989B6:
    push_long(m, r, 0x000989BAu);                   /* 0x0989B6 bsr.w $989fe */
    if ((rc = sub_0989FE(m, r)) < 0) return rc;
    if (rd8(m, a5 + 0x30D4u) != 0u) {               /* 0x0989BA..0x0989BE tst.b $30d4(a5) ; bne.w $989ca */
        r->pc = 0x000989CAu;                        /* 0x0989CA trap #$5 */
        return 0;
    }
    if ((rd8(m, a5 - 0x06ABu) & 0x20u) == 0u) {     /* 0x0989C2..0x0989C8 btst.b #$5, -$6ab(a5) ; beq.b $989b4 */
        r->pc = 0x000989B4u;                        /* 0x0989B4 trap #$5 */
        return 0;
    }
    r->pc = 0x000989CAu;                            /* 0x0989CA trap #$5 */
    return 0;

L_0989CC:
    r->pc = rd32(m, r->a[7]);                       /* 0x0989CC rts */
    r->a[7] += 4u;
    return 0;
}
