/* ROM 0x005C30 (mid-instruction inside routine at 0x005BE4): debug slow-motion, edit-mode, and pause handler, plus periodic timer tick via Pb_0074BE. */
#include "pb_auto.h"

static void do_trap8(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc)
{
    uint32_t sp = r->a[7];

    wr16(m, sp - 2u, 0x00A0u);
    wr32(m, sp - 6u, ret_pc);
    wr16(m, sp - 8u, r->sr);
    r->a[7] = sp - 8u;
    r->sr = (r->sr & 0x3FFFu) | 0x2000u;
    Pb_0011EC(m, r);
}

static void do_trap10(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc)
{
    uint32_t sp = r->a[7];

    wr16(m, sp - 2u, 0x00A8u);
    wr32(m, sp - 6u, ret_pc);
    wr16(m, sp - 8u, r->sr);
    r->a[7] = sp - 8u;
    r->sr = (r->sr & 0x3FFFu) | 0x2000u;
    Pb_0012E6(m, r);
}

/* partial 0x005DE6: clear test-menu window, reset cursor stack, scroll A5-0x62C and yield at 0x005E06 trap #$5. */
static int sub_005DE6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t old_w, res_w, sr;
    uint32_t sp;
    int rc;

    push_long(m, r, 0x00005DEAu);                   /* 0x005DE6 bsr.w $5e24 */
    if ((rc = Pb_005E24(m, r)) < 0) return rc;

    push_long(m, r, 0x00005DF0u);                   /* 0x005DEA jsr $a1c6.l */
    if ((rc = Pb_00A1C6(m, r)) < 0) return rc;

    wr32(m, a5 - 0x0562u, 0x00407AA2u);             /* 0x005DF0 move.l #$407aa2, -$562(a5) */
    wr16(m, a5 - 0x0582u, 0u);                      /* 0x005DF8 clr.w -$582(a5) */
    r->d[0] = set_word(r->d[0], 0x000Du);           /* 0x005DFC move.w #$d, d0 */

    old_w = rd16(m, a5 - 0x062Cu);                  /* 0x005E00 subi.w #$10, -$62c(a5) */
    res_w = (uint16_t)(old_w - 0x0010u);
    wr16(m, a5 - 0x062Cu, res_w);
    sr = r->sr & 0xFFE0u;
    if (old_w < 0x0010u) sr |= 0x0011u;
    if (((old_w ^ 0x0010u) & (old_w ^ res_w) & 0x8000u) != 0u) sr |= 0x0002u;
    if (res_w == 0u) sr |= 0x0004u;
    if ((res_w & 0x8000u) != 0u) sr |= 0x0008u;
    r->sr = sr;

    sp = r->a[7];                                   /* 0x005E06 trap #$5 */
    wr16(m, sp - 2u, 0x0094u);
    wr32(m, sp - 6u, 0x00005E08u);
    wr16(m, sp - 8u, r->sr);
    r->a[7] = sp - 8u;
    r->sr = (r->sr & 0x3FFFu) | 0x2000u;
    r->pc = 0x00001108u;
    return 0;
}

/* partial 0x005D64: clear edit flag, pause other tasks via trap #8, and enter test menu 0x005DE6. */
static int sub_005D64(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    wr8(m, a5 - 0x0697u, 0u);                       /* 0x005D64 clr.b -$697(a5) */
    push_long(m, r, 0x0000FFFEu);                   /* 0x005D68 move.l #$fffe, -(a7) */
    r->sr &= 0xFFE0u;
    do_trap8(m, r, 0x00005D70u);                    /* 0x005D6E trap #$8 */
    r->a[7] += 4u;                                  /* 0x005D70 addq.l #$4, a7 */

    push_long(m, r, 0x00005D76u);                   /* 0x005D72 bsr.w $5de6 */
    return sub_005DE6(m, r);
}

int Pb_005C30(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0;
    int rc;

    switch (r->pc) {
    case 0x00005C82u: goto L_005C82;
    case 0x00005CCEu: goto L_005CCE;
    case 0x00005BE4u:
    default:
        break;
    }

    d0 = 0u;                                        /* 0x005BE4 moveq #$0, d0 */
    d0 = rd16(m, a5 - 0x058Eu);                     /* 0x005BE6 move.w -$58e(a5), d0 */
    r->d[0] = d0;
    if (d0 == 0u) {                                 /* 0x005BEA beq.w $5c4a */
        goto L_005C4A;
    }

    wr32(m, a5 - 0x058Cu, rd32(m, a5 - 0x058Cu) + d0); /* 0x005BEE add.l d0, -$58c(a5) */
    if ((int16_t)rd16(m, a5 - 0x058Cu) != 0) {      /* 0x005BF2..0x005BF6 tst.w -$58c(a5) ; bne.w $5c22 */
        push_word(m, r, 0x0000u);                   /* 0x005C22 move.w #$0, -(a7) */
        push_long(m, r, 0x0061CE28u);               /* 0x005C26 pea.l $61ce28.l */
        push_long(m, r, 0x00005D58u);               /* 0x005C2C move.l #$5d58, -(a7) (0x005C30 is mid-instruction) */
        push_long(m, r, 0x00005C38u);               /* 0x005C32 jsr $5688.l */
        if ((rc = Pb_005688(m, r)) < 0) return rc;
        r->sr &= 0xFFE0u;
        r->a[7] += 10u;                             /* 0x005C38 lea.l $a(a7), a7 */
        push_long(m, r, 0x0000FFFEu);               /* 0x005C3C move.l #$fffe, -(a7) */
        do_trap10(m, r, 0x00005C44u);               /* 0x005C42 trap #$a */
        r->a[7] += 4u;                              /* 0x005C44 addq.l #$4, a7 */
        wr16(m, a5 - 0x058Cu, 0u);                  /* 0x005C46 clr.w -$58c(a5) */
        goto L_005C4A;
    }

    push_word(m, r, 0x0006u);                       /* 0x005BFA move.w #$6, -(a7) */
    push_long(m, r, 0x0061CE28u);                   /* 0x005BFE pea.l $61ce28.l */
    push_long(m, r, 0x00005D4Eu);                   /* 0x005C04 move.l #$5d4e, -(a7) */
    push_long(m, r, 0x00005C10u);                   /* 0x005C0A jsr $5688.l */
    if ((rc = Pb_005688(m, r)) < 0) return rc;
    r->sr &= 0xFFE0u;
    r->a[7] += 10u;                                 /* 0x005C10 lea.l $a(a7), a7 */
    push_long(m, r, 0x0000FFFEu);                   /* 0x005C14 move.l #$fffe, -(a7) */
    do_trap8(m, r, 0x00005C1Cu);                    /* 0x005C1A trap #$8 */
    r->a[7] += 4u;                                  /* 0x005C1C addq.l #$4, a7 */
                                                    /* 0x005C1E bra.w $5c4a */

L_005C4A:
    if ((rd8(m, a5 - 0x06AFu) & 0x01u) == 0u) {     /* 0x005C4A..0x005C50 btst.b #$0, -$6af(a5) ; beq.w $5ca0 */
        goto L_005CA0;
    }
    wr16(m, a5 - 0x0590u, 0x0001u);                 /* 0x005C54 move.w #$1, -$590(a5) */
    if ((rd8(m, a5 - 0x06A8u) & 0x80u) == 0u) {     /* 0x005C5A..0x005C60 btst.b #$7, -$6a8(a5) ; beq.w $5ca0 */
        goto L_005CA0;
    }

    push_word(m, r, 0x0005u);                       /* 0x005C64 move.w #$5, -(a7) */
    push_long(m, r, 0x0061CE28u);                   /* 0x005C68 pea.l $61ce28.l */
    push_long(m, r, 0x00005D44u);                   /* 0x005C6E move.l #$5d44, -(a7) */
    push_long(m, r, 0x00005C7Au);                   /* 0x005C74 jsr $5688.l */
    if ((rc = Pb_005688(m, r)) < 0) return rc;
    r->sr &= 0xFFE0u;
    r->a[7] += 10u;                                 /* 0x005C7A lea.l $a(a7), a7 */
    push_long(m, r, 0x00005C82u);                   /* 0x005C7E bsr.w $5d64 */
    return sub_005D64(m, r);

L_005C82:
    push_word(m, r, 0x0000u);                       /* 0x005C82 move.w #$0, -(a7) */
    push_long(m, r, 0x0061CE28u);                   /* 0x005C86 pea.l $61ce28.l */
    push_long(m, r, 0x00005D58u);                   /* 0x005C8C move.l #$5d58, -(a7) */
    push_long(m, r, 0x00005C98u);                   /* 0x005C92 jsr $5688.l */
    if ((rc = Pb_005688(m, r)) < 0) return rc;
    r->sr &= 0xFFE0u;
    r->a[7] += 10u;                                 /* 0x005C98 lea.l $a(a7), a7 */
    goto L_005CEA;                                  /* 0x005C9C bra.w $5cea */

L_005CA0:
    if (rd16(m, a5 - 0x0590u) == 0u) {              /* 0x005CA0..0x005CA4 tst.w -$590(a5) ; beq.w $5d14 */
        goto L_005D14;
    }

L_005CA8:
    push_long(m, r, 0x0000FFFEu);                   /* 0x005CA8 move.l #$fffe, -(a7) */
    r->sr &= 0xFFE0u;
    do_trap8(m, r, 0x00005CB0u);                    /* 0x005CAE trap #$8 */
    r->a[7] += 4u;                                  /* 0x005CB0 addq.l #$4, a7 */

    push_word(m, r, 0x0003u);                       /* 0x005CB2 move.w #$3, -(a7) */
    push_long(m, r, 0x0061CE28u);                   /* 0x005CB6 pea.l $61ce28.l */
    push_long(m, r, 0x00005D3Au);                   /* 0x005CBC move.l #$5d3a, -(a7) */
    push_long(m, r, 0x00005CC8u);                   /* 0x005CC2 jsr $5688.l */
    if ((rc = Pb_005688(m, r)) < 0) return rc;
    r->sr &= 0xFFE0u;
    r->a[7] += 10u;                                 /* 0x005CC8 lea.l $a(a7), a7 */

    {
        uint32_t sp = r->a[7];                      /* 0x005CCC trap #$5 */
        wr16(m, sp - 2u, 0x0094u);
        wr32(m, sp - 6u, 0x00005CCEu);
        wr16(m, sp - 8u, r->sr);
        r->a[7] = sp - 8u;
        r->sr = (r->sr & 0x3FFFu) | 0x2000u;
        r->pc = 0x00001108u;
        return 0;
    }

L_005CCE:
    if ((rd8(m, a5 - 0x06A7u) & 0x40u) != 0u) {     /* 0x005CCE..0x005CD4 btst.b #$6, -$6a7(a5) ; bne.w $5cf0 */
        goto L_005CF0;
    }
    if ((rd8(m, a5 - 0x06ABu) & 0x40u) != 0u) {     /* 0x005CD8..0x005CDE btst.b #$6, -$6ab(a5) ; bne.w $5cf0 */
        goto L_005CF0;
    }
    if ((rd8(m, a5 - 0x06AFu) & 0x01u) == 0u) {     /* 0x005CE2..0x005CE8 btst.b #$0, -$6af(a5) ; beq.b $5ca8 */
        goto L_005CA8;
    }

L_005CEA:
    wr16(m, a5 - 0x0590u, 0u);                      /* 0x005CEA move.w #$0, -$590(a5) */

L_005CF0:
    push_long(m, r, 0x0000FFFEu);                   /* 0x005CF0 move.l #$fffe, -(a7) */
    r->sr &= 0xFFE0u;
    do_trap10(m, r, 0x00005CF8u);                   /* 0x005CF6 trap #$a */
    r->a[7] += 4u;                                  /* 0x005CF8 addq.l #$4, a7 */

    push_word(m, r, 0x0000u);                       /* 0x005CFA move.w #$0, -(a7) */
    push_long(m, r, 0x0061CE28u);                   /* 0x005CFE pea.l $61ce28.l */
    push_long(m, r, 0x00005D58u);                   /* 0x005D04 move.l #$5d58, -(a7) */
    push_long(m, r, 0x00005D10u);                   /* 0x005D0A jsr $5688.l */
    if ((rc = Pb_005688(m, r)) < 0) return rc;
    r->a[7] += 10u;                                 /* 0x005D10 lea.l $a(a7), a7 */

L_005D14:
    if (rd8(m, a5 - 0x053Au) != 0u &&               /* 0x005D14..0x005D18 tst.b -$53a(a5) ; beq.w $5d38 */
        rd16(m, a5 - 0x0590u) == 0u &&              /* 0x005D1C..0x005D20 tst.w -$590(a5) ; bne.w $5d38 */
        (rd16(m, a5 - 0x058Eu) == 0u ||             /* 0x005D24..0x005D28 tst.w -$58e(a5) ; beq.w $5d34 */
         rd16(m, a5 - 0x058Cu) != 0u)) {            /* 0x005D2C..0x005D30 tst.w -$58c(a5) ; beq.w $5d38 */
        push_long(m, r, 0x00005D38u);               /* 0x005D34 bsr.w $74be */
        if ((rc = Pb_0074BE(m, r)) < 0) return rc;
    }

    r->pc = rd32(m, r->a[7]);                       /* 0x005D38 rts */
    r->a[7] += 4u;
    return 0;
}
