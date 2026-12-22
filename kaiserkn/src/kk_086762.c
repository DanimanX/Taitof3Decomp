/* ROM 0x086762: two halves that close over fighter 7 in state 0x11, task body */
#include "kk_auto.h"

/* ROM 0x096D0A: sound command (word in the stack), only when the sound is on: 0x096D1A */
static int sKk_096D0A(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    if ((int8_t)rd8(m, a5 + 0x1398u) < 0) { const uint32_t ret = rd32(m, r->a[7]); if (Kk_096D1A(m, r) < 0) return -1; r->pc = ret; return 0; } /* 0x096D0A..0x096D0E tst.b $1398(a5) ; bmi.b $96d1a */
    if ((rd8(m, a5 + 0x3156u) & 0x40u) != 0u) { const uint32_t ret = rd32(m, r->a[7]); if (Kk_096D1A(m, r) < 0) return -1; r->pc = ret; return 0; } /* 0x096D10..0x096D16 btst.b #$6, $3156(a5) ; bne.b $96d1a */
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x096D18 rts  */
    return 0;
}

/* ROM 0x086878: step and draw the two halves (scripts A2 and A3) at the distance A5+0x75FA */
static int sKk_086878(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    wr16(m, a5 + 0x75ECu, (uint16_t)(rd16(m, a5 + 0x75ECu) - 0x0001u)); /* 0x086878..0x08687C subq.w #$1, $75ec(a5) ; bpl.b $8689c */
    if ((int16_t)rd16(m, a5 + 0x75ECu) >= 0) goto L_08689C;
L_08687E:
    wr32(m, a5 + 0x75EAu, rd32(m, r->a[2]));                           /* 0x08687E..0x086882 move.l (a2)+, $75ea(a5) ; bpl.b $8688a */
    r->a[2] += 4u;
    if ((int32_t)rd32(m, a5 + 0x75EAu) >= 0) goto L_08688A;
    r->a[2] = rd32(m, a5 + 0x75EEu);                                   /* 0x086884 movea.l $75ee(a5), a2 */
    goto L_08687E;                                                     /* 0x086888 bra.b $8687e */
L_08688A:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2]));                     /* 0x08688A..0x08688C move.w (a2)+, d0 ; beq.b $8689c */
    r->a[2] += 2u;
    if ((uint16_t)r->d[0] == 0u) goto L_08689C;
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + rd16(m, a5 + 0x7606u))); /* 0x08688E add.w $7606(a5), d0 */
    push_word(m, r, (uint16_t)r->d[0]);                                /* 0x086892 move.w d0, -(a7) */
    push_long(m, r, 0x0008689Au);                                      /* 0x086894 jsr $96d0a.l */
    if (sKk_096D0A(m, r) < 0) return -1;
    r->a[7] += 2u;                                                     /* 0x08689A addq.l #$2, a7 */
L_08689C:
    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x75EAu));                /* 0x08689C move.w $75ea(a5), d0 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[4] + 0x4u));              /* 0x0868A0 move.w $4(a4), d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] - rd16(m, a5 + 0x615Eu))); /* 0x0868A4 sub.w $615e(a5), d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] - rd16(m, a5 + 0x75FAu))); /* 0x0868A8 sub.w $75fa(a5), d2 */
    r->d[3] = set_word(r->d[3], 0x002Cu);                              /* 0x0868AC move.w #$2c, d3 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] - rd16(m, a5 - 0x7ECCu))); /* 0x0868B0 sub.w -$7ecc(a5), d3 */
    r->d[4] = 0x10u;                                                   /* 0x0868B4 moveq #$10, d4 */
    r->d[5] = set_word(r->d[5], 0x0200u);                              /* 0x0868B6 move.w #$200, d5 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | rd8(m, r->a[4] + 0x13u);       /* 0x0868BA move.b $13(a4), d5 */
    push_long(m, r, 0x000868C4u);                                      /* 0x0868BE jsr $3e3c.l */
    if (Kk_003E3C(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], 0x12B0u);                              /* 0x0868C4 move.w #$12b0, d0 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | 0x0Au;                         /* 0x0868C8 move.b #$a, d5 */
    r->d[4] = 0x00500007u;                                             /* 0x0868CC move.l #$500007, d4 */
    push_long(m, r, 0x000868D8u);                                      /* 0x0868D2 jsr $3e3c.l */
    if (Kk_003E3C(m, r) < 0) return -1;
    wr16(m, a5 + 0x75F4u, (uint16_t)(rd16(m, a5 + 0x75F4u) - 0x0001u)); /* 0x0868D8..0x0868DC subq.w #$1, $75f4(a5) ; bpl.b $868fc */
    if ((int16_t)rd16(m, a5 + 0x75F4u) >= 0) goto L_0868FC;
    wr32(m, a5 + 0x75F2u, rd32(m, r->a[3]));                           /* 0x0868DE..0x0868E2 move.l (a3)+, $75f2(a5) ; bpl.b $868ea */
    r->a[3] += 4u;
    if ((int32_t)rd32(m, a5 + 0x75F2u) >= 0) goto L_0868EA;
    r->a[3] = rd32(m, a5 + 0x75F6u);                                   /* 0x0868E4 movea.l $75f6(a5), a3 */
    goto L_08687E;                                                     /* 0x0868E8 bra.b $8687e */
L_0868EA:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3]));                     /* 0x0868EA..0x0868EC move.w (a3)+, d0 ; beq.b $868fc */
    r->a[3] += 2u;
    if ((uint16_t)r->d[0] == 0u) goto L_0868FC;
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + rd16(m, a5 + 0x7606u))); /* 0x0868EE add.w $7606(a5), d0 */
    push_word(m, r, (uint16_t)r->d[0]);                                /* 0x0868F2 move.w d0, -(a7) */
    push_long(m, r, 0x000868FAu);                                      /* 0x0868F4 jsr $96d0a.l */
    if (sKk_096D0A(m, r) < 0) return -1;
    r->a[7] += 2u;                                                     /* 0x0868FA addq.l #$2, a7 */
L_0868FC:
    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x75F2u));                /* 0x0868FC move.w $75f2(a5), d0 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[4] + 0x4u));              /* 0x086900 move.w $4(a4), d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] - rd16(m, a5 + 0x615Eu))); /* 0x086904 sub.w $615e(a5), d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + rd16(m, a5 + 0x75FAu))); /* 0x086908 add.w $75fa(a5), d2 */
    r->d[3] = set_word(r->d[3], 0x002Cu);                              /* 0x08690C move.w #$2c, d3 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] - rd16(m, a5 - 0x7ECCu))); /* 0x086910 sub.w -$7ecc(a5), d3 */
    r->d[4] = 0x10u;                                                   /* 0x086914 moveq #$10, d4 */
    r->d[5] = set_word(r->d[5], 0x0300u);                              /* 0x086916 move.w #$300, d5 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | rd8(m, r->a[4] + 0x13u);       /* 0x08691A move.b $13(a4), d5 */
    push_long(m, r, 0x00086924u);                                      /* 0x08691E jsr $3e3c.l */
    if (Kk_003E3C(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], 0x12B0u);                              /* 0x086924 move.w #$12b0, d0 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | 0x0Au;                         /* 0x086928 move.b #$a, d5 */
    r->d[4] = 0x00500007u;                                             /* 0x08692C move.l #$500007, d4 */
    push_long(m, r, 0x00086938u);                                      /* 0x086932 jsr $3e3c.l */
    if (Kk_003E3C(m, r) < 0) return -1;
    r->a[7] += 4u;                                                     /* 0x086938 rts  */
    return 0;
}

int Kk_086762(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x00086762u: goto L_086762;
    case 0x0008681Au: goto L_08681A;
    case 0x00086874u: goto L_086874;
    default: return -1;
    }

L_086762:
    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x322Cu));                /* 0x086762 move.w $322c(a5), d0 */
    if ((int16_t)r->d[0] > (int16_t)rd16(m, a5 + 0x342Cu)) goto L_086778; /* 0x086766..0x08676A cmp.w $342c(a5), d0 ; bgt.b $86778 */
    r->a[4] = a5 + 0x33CCu;                                            /* 0x08676C lea.l $33cc(a5), a4 */
    wr16(m, a5 + 0x7606u, 0x00F0u);                                    /* 0x086770 move.w #$f0, $7606(a5) */
    goto L_086780;                                                     /* 0x086776 bra.b $86780 */
L_086778:
    r->a[4] = a5 + 0x31CCu;                                            /* 0x086778 lea.l $31cc(a5), a4 */
    wr16(m, a5 + 0x7606u, 0u);                                         /* 0x08677C clr.w $7606(a5) */
L_086780:
    if (rd16(m, r->a[4] + 0x56u) == 0x0007u) goto L_08678C;            /* 0x086780..0x086786 cmpi.w #$7, $56(a4) ; beq.b $8678c */
    push_long(m, r, 0x0008678Cu);                                      /* 0x086788 jsr $cfe.w */
    r->pc = 0x00000CFEu;
    return 0;
L_08678C:
    if (rd16(m, r->a[4] + 0x5Au) == 0x0011u) goto L_086798;            /* 0x08678C..0x086792 cmpi.w #$11, $5a(a4) ; beq.b $86798 */
    push_long(m, r, 0x00086798u);                                      /* 0x086794 jsr $cfe.w */
    r->pc = 0x00000CFEu;
    return 0;
L_086798:
    if ((rd8(m, r->a[4] + 0xCu) & 0x1u) == 0u) goto L_0867AE;          /* 0x086798..0x08679E btst.b #$0, $c(a4) ; beq.b $867ae */
    r->a[2] = 0x0008693Au;                                             /* 0x0867A0 lea.l $8693a.l, a2 */
    r->a[3] = 0x00086984u;                                             /* 0x0867A6 lea.l $86984.l, a3 */
    goto L_0867BA;                                                     /* 0x0867AC bra.b $867ba */
L_0867AE:
    r->a[3] = 0x0008693Au;                                             /* 0x0867AE lea.l $8693a.l, a3 */
    r->a[2] = 0x00086984u;                                             /* 0x0867B4 lea.l $86984.l, a2 */
L_0867BA:
    wr32(m, a5 + 0x75EEu, r->a[2]);                                    /* 0x0867BA move.l a2, $75ee(a5) */
    wr32(m, a5 + 0x75F6u, r->a[3]);                                    /* 0x0867BE move.l a3, $75f6(a5) */
    wr32(m, a5 + 0x75FEu, 0x00340000u);                                /* 0x0867C2 move.l #$340000, $75fe(a5) */
    wr32(m, a5 + 0x75FAu, 0x01400000u);                                /* 0x0867CA move.l #$1400000, $75fa(a5) */
    wr32(m, a5 + 0x7602u, 0x00048000u);                                /* 0x0867D2 move.l #$48000, $7602(a5) */
    r->a[2] += 0xCu;                                                   /* 0x0867DA adda.w #$c, a2 */
    wr32(m, a5 + 0x75EAu, rd32(m, r->a[2]));                           /* 0x0867DE move.l (a2)+, $75ea(a5) */
    r->a[2] += 4u;
    wr32(m, a5 + 0x75F2u, rd32(m, r->a[3]));                           /* 0x0867E2 move.l (a3)+, $75f2(a5) */
    r->a[3] += 4u;
    wr16(m, a5 + 0x75F4u, (uint16_t)(rd16(m, a5 + 0x75F4u) - 0x0002u)); /* 0x0867E6 subq.w #$2, $75f4(a5) */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2]));                     /* 0x0867EA move.w (a2)+, d0 */
    r->a[2] += 2u;
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3]));                     /* 0x0867EC move.w (a3)+, d0 */
    r->a[3] += 2u;
L_0867EE:
    r->d[1] = rd32(m, a5 + 0x7602u);                                   /* 0x0867EE move.l $7602(a5), d1 */
    r->d[2] = r->d[1];                                                 /* 0x0867F2 move.l d1, d2 */
    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x75FAu));                /* 0x0867F4 move.w $75fa(a5), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, a5 + 0x75FEu))); /* 0x0867F8 sub.w $75fe(a5), d0 */
    if ((int16_t)r->d[0] >= 48) goto L_086806;                         /* 0x0867FC..0x086800 cmpi.w #$30, d0 ; bge.b $86806 */
    r->d[2] = (uint32_t)((int32_t)r->d[2] >> 5);                       /* 0x086802 asr.l #$5, d2 */
    r->d[1] -= r->d[2];                                                /* 0x086804 sub.l d2, d1 */
L_086806:
    wr32(m, a5 + 0x75FAu, rd32(m, a5 + 0x75FAu) - r->d[1]);            /* 0x086806 sub.l d1, $75fa(a5) */
    wr32(m, a5 + 0x7602u, r->d[1]);                                    /* 0x08680A move.l d1, $7602(a5) */
    push_long(m, r, 0x00086812u);                                      /* 0x08680E jsr $86878(pc) */
    if (sKk_086878(m, r) < 0) return -1;
    push_word(m, r, 0x0001u);                                          /* 0x086812 move.w #$1, -(a7) */
    push_long(m, r, 0x0008681Au);                                      /* 0x086816 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_08681A:
    r->a[7] += 2u;                                                     /* 0x08681A addq.l #$2, a7 */
    r->d[0] = rd32(m, a5 + 0x75FAu);                                   /* 0x08681C move.l $75fa(a5), d0 */
    if (r->d[0] >= rd32(m, a5 + 0x75FEu)) goto L_0867EE;               /* 0x086820..0x086824 cmp.l $75fe(a5), d0 ; bcc.b $867ee */
    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x7606u));                /* 0x086826 move.w $7606(a5), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x00BAu)); /* 0x08682A addi.w #$ba, d0 */
    push_word(m, r, (uint16_t)r->d[0]);                                /* 0x08682E move.w d0, -(a7) */
    push_long(m, r, 0x00086836u);                                      /* 0x086830 jsr $96d0a.l */
    if (sKk_096D0A(m, r) < 0) return -1;
    r->a[7] += 2u;                                                     /* 0x086836 addq.l #$2, a7 */
    r->a[2] = rd32(m, a5 + 0x75EEu);                                   /* 0x086838 movea.l $75ee(a5), a2 */
    r->a[2] += 0x28u;                                                  /* 0x08683C adda.l #$28, a2 */
    wr32(m, a5 + 0x75EAu, rd32(m, r->a[2]));                           /* 0x086842 move.l (a2)+, $75ea(a5) */
    r->a[2] += 4u;
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2]));                     /* 0x086846 move.w (a2)+, d0 */
    r->a[2] += 2u;
    wr32(m, a5 + 0x75EEu, r->a[2]);                                    /* 0x086848 move.l a2, $75ee(a5) */
    r->a[3] = rd32(m, a5 + 0x75F6u);                                   /* 0x08684C movea.l $75f6(a5), a3 */
    r->a[3] += 0x28u;                                                  /* 0x086850 adda.l #$28, a3 */
    wr32(m, a5 + 0x75F2u, rd32(m, r->a[3]));                           /* 0x086856 move.l (a3)+, $75f2(a5) */
    r->a[3] += 4u;
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3]));                     /* 0x08685A move.w (a3)+, d0 */
    r->a[3] += 2u;
    wr32(m, a5 + 0x75F6u, r->a[3]);                                    /* 0x08685C move.l a3, $75f6(a5) */
    wr32(m, a5 + 0x75FAu, 0x00200000u);                                /* 0x086860 move.l #$200000, $75fa(a5) */
L_086868:
    push_long(m, r, 0x0008686Cu);                                      /* 0x086868 jsr $86878(pc) */
    if (sKk_086878(m, r) < 0) return -1;
    push_word(m, r, 0x0001u);                                          /* 0x08686C move.w #$1, -(a7) */
    push_long(m, r, 0x00086874u);                                      /* 0x086870 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_086874:
    r->a[7] += 2u;                                                     /* 0x086874 addq.l #$2, a7 */
    goto L_086868;                                                     /* 0x086876 bra.b $86868 */
}
