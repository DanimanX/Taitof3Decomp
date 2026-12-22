/* ROM 0x025986: round timer task: D6:D7 = tens and units, one unit every $13aa(a5) frames; $40c2(a5) = a player is out, $139a(a5) = time over */
#include "kk_auto.h"

/* ROM 0x096D0A: play sound command unless muted/blocked by game flags. */
static int sKk_096D0A(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    /* 0x096D0A tst.b $1398(a5); 0x096D0E bmi.b $96d1a */
    if ((int8_t)rd8(m, a5 + 0x1398u) < 0)
        return Kk_096D1A(m, r);
    /* 0x096D10 btst.b #$6, $3156(a5); 0x096D16 bne.b $96d1a */
    if ((rd8(m, a5 + 0x3156u) & 0x40u) != 0u)
        return Kk_096D1A(m, r);
    /* 0x096D18 rts */
    r->a[7] += 4u;
    return 0;
}

int Kk_025986(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x00025986u: goto L_025986;
    case 0x000259FAu: goto L_0259FA;
    case 0x00025A28u: goto L_025A28;
    default: return -1;
    }

L_025986:
    r->d[0] = 0x15800011u;                                             /* 0x025986 move.l #$15800011, d0 */
    push_long(m, r, 0x00025990u);                                      /* 0x02598C jsr $27b4.w */
    if (Kk_0027B4(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x3160u));                /* 0x025990 move.w $3160(a5), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x0003u)); /* 0x025994 andi.w #$3, d0 */
    wr16(m, a5 + 0x13AAu, rd16(m, 0x0002597Eu + (uint32_t)(int32_t)(int16_t)r->d[0] * 2u)); /* 0x025998 move.w $2597e(pc, d0.w), $13aa(a5) */
    wr8(m, a5 + 0x40C2u, 0u);                                          /* 0x02599E sf.b $40c2(a5) */
    r->d[6] = 9u;                                                      /* 0x0259A2 moveq #$9, d6 */
    r->d[7] = 9u;                                                      /* 0x0259A4 moveq #$9, d7 */
    r->d[1] = 0u;                                                      /* 0x0259A6 moveq #$0, d1 */
    r->a[4] = 0x00000000u;                                             /* 0x0259A8 movea.l #$0, a4 */
L_0259AE:
    r->a[0] = a5 + 0x31CCu;                                            /* 0x0259AE lea.l $31cc(a5), a0 */
    if ((int16_t)rd16(m, r->a[0] + 0x60u) < 0) goto L_0259FC;          /* 0x0259B2..0x0259B6 tst.w $60(a0) ; bmi.b $259fc */
    r->a[0] = a5 + 0x33CCu;                                            /* 0x0259B8 lea.l $33cc(a5), a0 */
    if ((int16_t)rd16(m, r->a[0] + 0x60u) < 0) goto L_0259FC;          /* 0x0259BC..0x0259C0 tst.w $60(a0) ; bmi.b $259fc */
    if (rd8(m, a5 + 0x139Au) != 0u) goto L_025A0C;                     /* 0x0259C2..0x0259C6 tst.b $139a(a5) ; bne.b $25a0c */
    if (rd8(m, a5 + 0x13A2u) == 0u) goto L_0259E6;                     /* 0x0259C8..0x0259CC tst.b $13a2(a5) ; beq.b $259e6 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 0x0001u)); /* 0x0259CE addq.w #$1, d1 */
    if ((int16_t)r->d[1] < (int16_t)rd16(m, a5 + 0x13AAu)) goto L_0259F6; /* 0x0259D0..0x0259D4 cmp.w $13aa(a5), d1 ; blt.b $259f6 */
    r->d[1] = 0u;                                                      /* 0x0259D6 moveq #$0, d1 */
    r->d[7] = set_word(r->d[7], (uint16_t)((uint16_t)r->d[7] - 0x0001u)); /* 0x0259D8..0x0259DA subq.w #$1, d7 ; bpl.b $259e6 */
    if ((int16_t)r->d[7] >= 0) goto L_0259E6;
    if ((uint16_t)r->d[6] == 0u) goto L_025A02;                        /* 0x0259DC..0x0259DE tst.w d6 ; beq.b $25a02 */
    r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] - 0x0001u)); /* 0x0259E0 subq.w #$1, d6 */
    r->d[7] = 9u;                                                      /* 0x0259E2 moveq #$9, d7 */
    goto L_0259F6;                                                     /* 0x0259E4 bra.b $259f6 */
L_0259E6:
    if ((uint16_t)r->d[6] != 0u) goto L_0259F6;                        /* 0x0259E6..0x0259E8 tst.w d6 ; bne.b $259f6 */
    push_word(m, r, 0x01F1u);                                          /* 0x0259EA move.w #$1f1, -(a7) */
    push_long(m, r, 0x000259F4u);                                      /* 0x0259EE jsr $96d0a.l */
    if (sKk_096D0A(m, r) < 0) return -1;
    r->a[7] += 2u;                                                     /* 0x0259F4 addq.l #$2, a7 */
L_0259F6:
    push_long(m, r, 0x000259FAu);                                      /* 0x0259F6 jsr $25a2a(pc) */
    r->pc = 0x00025A2Au;
    if (Kk_025A2A(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;
L_0259FA:
    goto L_0259AE;                                                     /* 0x0259FA bra.b $259ae */
L_0259FC:
    wr8(m, a5 + 0x40C2u, 0xFFu);                                       /* 0x0259FC st.b $40c2(a5) */
    goto L_025A0C;                                                     /* 0x025A00 bra.b $25a0c */
L_025A02:
    r->d[6] = 0u;                                                      /* 0x025A02 moveq #$0, d6 */
    r->d[7] = 0u;                                                      /* 0x025A04 moveq #$0, d7 */
    wr8(m, a5 + 0x139Au, 0x01u);                                       /* 0x025A06 move.b #$1, $139a(a5) */
L_025A0C:
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[6]);                    /* 0x025A0C move.w d6, d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[7]);                    /* 0x025A0E move.w d7, d1 */
    r->d[0] = (uint32_t)((int32_t)10 * (int32_t)(int16_t)r->d[0]);     /* 0x025A10 muls.w #$a, d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + (uint16_t)r->d[0])); /* 0x025A14 add.w d0, d1 */
    wr16(m, a5 + 0x13AAu, (uint16_t)r->d[1]);                          /* 0x025A16 move.w d1, $13aa(a5) */
    r->d[0] = 0x1580001Fu;                                             /* 0x025A1A move.l #$1580001f, d0 */
    push_long(m, r, 0x00025A24u);                                      /* 0x025A20 jsr $27b4.w */
    if (Kk_0027B4(m, r) < 0) return -1;
L_025A24:
    push_long(m, r, 0x00025A28u);                                      /* 0x025A24 jsr $25a2a(pc) */
    r->pc = 0x00025A2Au;
    if (Kk_025A2A(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;
L_025A28:
    goto L_025A24;                                                     /* 0x025A28 bra.b $25a24 */
}
