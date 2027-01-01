/* ROM 0x05EA72: handle P1/P2 demo timeout/score submission and state transition to 0x0A (0x05EA72 enters mid-routine inside 0x05E9C8..0x05EB94; callees are mid-routine/mid-insn 0x002210, 0x0022F6, 0x060412, 0x060430, 0x0604C8, 0x060538 and ROM data 0x060074, 0x146C48..0x1526F6). */
#include "pb_auto.h"

int Pb_05EA72(const f3mem_t *m, f3regs_t *r)
{
    uint32_t save_sp;
    uint32_t a0;

    switch (r->pc) {
    case 0x0005E9C8u: goto L_05E9C8;
    case 0x0005E9F2u: goto L_05E9F2;
    case 0x0005EA0Au: goto L_05EA0A;
    case 0x0005EA3Au: goto L_05EA3A;
    case 0x0005EA40u: goto L_05EA40;
    case 0x0005EA4Cu: goto L_05EA4C;
    case 0x0005EA52u: goto L_05EA52;
    case 0x0005EA5Eu: goto L_05EA5E;
    case 0x0005EA70u: goto L_05EA70;
    case 0x0005EA72u: goto L_05EA72;
    case 0x0005EA7Cu: goto L_05EA7C;
    case 0x0005EA84u: goto L_05EA84;
    case 0x0005EAB0u: goto L_05EAB0;
    case 0x0005EAB6u: goto L_05EAB6;
    case 0x0005EAC2u: goto L_05EAC2;
    case 0x0005EAC8u: goto L_05EAC8;
    case 0x0005EAD4u: goto L_05EAD4;
    case 0x0005EAE6u: goto L_05EAE6;
    case 0x0005EAF2u: goto L_05EAF2;
    case 0x0005EB60u: goto L_05EB60;
    case 0x0005EB66u: goto L_05EB66;
    case 0x0005EB6Cu: goto L_05EB6C;
    case 0x0005EB72u: goto L_05EB72;
    case 0x0005EB78u: goto L_05EB78;
    case 0x0005EB7Eu: goto L_05EB7E;
    case 0x0005EB84u: goto L_05EB84;
    case 0x0005EB8Au: goto L_05EB8A;
    case 0x0005EB90u: goto L_05EB90;
    case 0x0005EB94u: goto L_05EB94;
    default: break;
    }

L_05E9C8:
    if (rd8(m, 0x0040AF6Au) != 0u) {                /* 0x05E9C8..0x05E9CE tst.b $40af6a.l ; bne.w $5eb5a */
        goto L_05EB5A;
    }

    {
        uint16_t cnt = (uint16_t)(rd16(m, 0x0041F7DAu) + 1u); /* 0x05E9D2 addi.w #$1, $41f7da.l */
        wr16(m, 0x0041F7DAu, cnt);
        if (cnt >= 0x0078u) {                       /* 0x05E9DA..0x05E9E2 cmpi.w #$78, $41f7da.l ; bcc.w $5eb5a */
            goto L_05EB5A;
        }
    }

    if (rd8(m, 0x0040796Eu) == 0u) {                /* 0x05E9E6..0x05E9EC tst.b $40796e.l ; bne.b $5ea0e */
        push_long(m, r, 0x0005E9F2u);               /* 0x05E9EE bsr.w $60412 (mid-routine of 0x060402) */
        r->pc = 0x00060412u;
        return 0;

L_05E9F2:
        wr16(m, 0x0041F7DAu, 0u);                   /* 0x05E9F2 clr.w $41f7da.l */
        wr16(m, 0x0041F774u, 0u);                   /* 0x05E9F8 clr.w $41f774.l */
        wr16(m, 0x0041F772u, 0x000Bu);              /* 0x05E9FE move.w #$b, $41f772.l */
        push_long(m, r, 0x0005EA0Au);               /* 0x05EA06 bsr.w $60412 (mid-routine of 0x060402) */
        r->pc = 0x00060412u;
        return 0;

L_05EA0A:
        goto L_05EB5A;                              /* 0x05EA0A bra.w $5eb5a */
    }

    if (rd8(m, 0x0041F84Eu) == 1u) {                /* 0x05EA0E..0x05EA16 cmpi.b #$1, $41f84e.l ; bne.b $5ea84 */
        save_sp = r->a[7] - 16u;                    /* 0x05EA18 movem.l d0-d1/a0-a1, -(a7) */
        r->a[7] = save_sp;
        wr32(m, save_sp + 0u, r->d[0]);
        wr32(m, save_sp + 4u, r->d[1]);
        wr32(m, save_sp + 8u, r->a[0]);
        wr32(m, save_sp + 12u, r->a[1]);

        a0 = 0x00413410u;                           /* 0x05EA1C lea.l $413410.l, a0 */
        r->a[0] = a0;
        r->d[0] = set_word(r->d[0], rd16(m, 0x0041F776u)); /* 0x05EA22 move.w $41f776.l, d0 */
        r->d[1] = rd32(m, a0 + 0x78u);              /* 0x05EA28 move.l $78(a0), d1 */

        push_word(m, r, (uint16_t)r->d[0]);         /* 0x05EA2C move.w d0, -(a7) */
        push_long(m, r, r->d[1]);                   /* 0x05EA2E move.l d1, -(a7) */
        r->a[7] -= 2u; wr8(m, r->a[7], 0u);         /* 0x05EA30 move.b #$0, -(a7) */
        push_long(m, r, 0x0005EA3Au);               /* 0x05EA34 jsr $2210.l (mid-routine of Pb_0021DE) */
        r->pc = 0x00002210u;
        return 0;

L_05EA3A:
        r->a[7] += 8u;                              /* 0x05EA3A addq.l #$8, a7 */
        push_long(m, r, 0x0005EA40u);               /* 0x05EA3C bsr.w $60538 (mid-insn of 0x060536) */
        r->pc = 0x00060538u;
        return 0;

L_05EA40:
        push_long(m, r, r->a[1]);                   /* 0x05EA40 move.l a1, -(a7) */
        r->a[7] -= 2u; wr8(m, r->a[7], 0u);         /* 0x05EA42 move.b #$0, -(a7) */
        push_long(m, r, 0x0005EA4Cu);               /* 0x05EA46 jsr $22f6.l (mid-routine of Pb_0022C4) */
        r->pc = 0x000022F6u;
        return 0;

L_05EA4C:
        r->a[7] += 6u;                              /* 0x05EA4C addq.l #$6, a7 */
        push_long(m, r, 0x0005EA52u);               /* 0x05EA4E bsr.w $604c8 (mid-routine of Pb_06049E) */
        r->pc = 0x000604C8u;
        return 0;

L_05EA52:
        push_long(m, r, r->a[1]);                   /* 0x05EA52 move.l a1, -(a7) */
        r->a[7] -= 2u; wr8(m, r->a[7], 0u);         /* 0x05EA54 move.b #$0, -(a7) */
        push_long(m, r, 0x0005EA5Eu);               /* 0x05EA58 jsr $22f6.l (mid-routine of Pb_0022C4) */
        r->pc = 0x000022F6u;
        return 0;

L_05EA5E:
        r->a[7] += 6u;                              /* 0x05EA5E addq.l #$6, a7 */
        a0 = 0x00413410u;                           /* 0x05EA60 lea.l $413410.l, a0 */
        r->a[0] = a0;
        r->d[0] = (uint32_t)rd8(m, a0 + 0x3Fu);     /* 0x05EA66..0x05EA68 moveq #0, d0 ; move.b $3f(a0), d0 */
        push_long(m, r, 0x0005EA70u);               /* 0x05EA6C bsr.w $60430 (mid-routine of 0x060402) */
        r->pc = 0x00060430u;
        return 0;

L_05EA70:
        push_long(m, r, r->a[1]);                   /* 0x05EA70 move.l a1, -(a7) */
L_05EA72:
        r->a[7] -= 2u; wr8(m, r->a[7], 0u);         /* 0x05EA72 move.b #$0, -(a7) */
        push_long(m, r, 0x0005EA7Cu);               /* 0x05EA76 jsr $22f6.l (mid-routine of Pb_0022C4) */
        r->pc = 0x000022F6u;
        return 0;

L_05EA7C:
        r->a[7] += 6u;                              /* 0x05EA7C addq.l #$6, a7 */
        {
            uint32_t sp = r->a[7];                  /* 0x05EA7E movem.l (a7)+, d0-d1/a0-a1 */
            r->d[0] = rd32(m, sp + 0u);
            r->d[1] = rd32(m, sp + 4u);
            r->a[0] = rd32(m, sp + 8u);
            r->a[1] = rd32(m, sp + 12u);
            r->a[7] = sp + 16u;
        }
        goto L_05EAF8;                              /* 0x05EA82 bra.b $5eaf8 */
    }

L_05EA84:
    if (rd8(m, 0x0041F84Eu) == 2u) {                /* 0x05EA84..0x05EA8C cmpi.b #$2, $41f84e.l ; bne.b $5eaf8 */
        save_sp = r->a[7] - 16u;                    /* 0x05EA8E movem.l d0-d1/a0-a1, -(a7) */
        r->a[7] = save_sp;
        wr32(m, save_sp + 0u, r->d[0]);
        wr32(m, save_sp + 4u, r->d[1]);
        wr32(m, save_sp + 8u, r->a[0]);
        wr32(m, save_sp + 12u, r->a[1]);

        a0 = 0x00413510u;                           /* 0x05EA92 lea.l $413510.l, a0 */
        r->a[0] = a0;
        r->d[0] = set_word(r->d[0], rd16(m, 0x0041F776u)); /* 0x05EA98 move.w $41f776.l, d0 */
        r->d[1] = rd32(m, a0 + 0x78u);              /* 0x05EA9E move.l $78(a0), d1 */

        push_word(m, r, (uint16_t)r->d[0]);         /* 0x05EAA2 move.w d0, -(a7) */
        push_long(m, r, r->d[1]);                   /* 0x05EAA4 move.l d1, -(a7) */
        r->a[7] -= 2u; wr8(m, r->a[7], 1u);         /* 0x05EAA6 move.b #$1, -(a7) */
        push_long(m, r, 0x0005EAB0u);               /* 0x05EAAA jsr $2210.l (mid-routine of Pb_0021DE) */
        r->pc = 0x00002210u;
        return 0;

L_05EAB0:
        r->a[7] += 8u;                              /* 0x05EAB0 addq.l #$8, a7 */
        push_long(m, r, 0x0005EAB6u);               /* 0x05EAB2 bsr.w $60538 (mid-insn of 0x060536) */
        r->pc = 0x00060538u;
        return 0;

L_05EAB6:
        push_long(m, r, r->a[1]);                   /* 0x05EAB6 move.l a1, -(a7) */
        r->a[7] -= 2u; wr8(m, r->a[7], 1u);         /* 0x05EAB8 move.b #$1, -(a7) */
        push_long(m, r, 0x0005EAC2u);               /* 0x05EABC jsr $22f6.l (mid-routine of Pb_0022C4) */
        r->pc = 0x000022F6u;
        return 0;

L_05EAC2:
        r->a[7] += 6u;                              /* 0x05EAC2 addq.l #$6, a7 */
        push_long(m, r, 0x0005EAC8u);               /* 0x05EAC4 bsr.w $604c8 (mid-routine of Pb_06049E) */
        r->pc = 0x000604C8u;
        return 0;

L_05EAC8:
        push_long(m, r, r->a[1]);                   /* 0x05EAC8 move.l a1, -(a7) */
        r->a[7] -= 2u; wr8(m, r->a[7], 1u);         /* 0x05EACA move.b #$1, -(a7) */
        push_long(m, r, 0x0005EAD4u);               /* 0x05EACE jsr $22f6.l (mid-routine of Pb_0022C4) */
        r->pc = 0x000022F6u;
        return 0;

L_05EAD4:
        r->a[7] += 6u;                              /* 0x05EAD4 addq.l #$6, a7 */
        a0 = 0x00413510u;                           /* 0x05EAD6 lea.l $413510.l, a0 */
        r->a[0] = a0;
        r->d[0] = (uint32_t)rd8(m, a0 + 0x3Fu);     /* 0x05EADC..0x05EADE moveq #0, d0 ; move.b $3f(a0), d0 */
        push_long(m, r, 0x0005EAE6u);               /* 0x05EAE2 bsr.w $60430 (mid-routine of 0x060402) */
        r->pc = 0x00060430u;
        return 0;

L_05EAE6:
        push_long(m, r, r->a[1]);                   /* 0x05EAE6 move.l a1, -(a7) */
        r->a[7] -= 2u; wr8(m, r->a[7], 1u);         /* 0x05EAE8 move.b #$1, -(a7) */
        push_long(m, r, 0x0005EAF2u);               /* 0x05EAEC jsr $22f6.l (mid-routine of Pb_0022C4) */
        r->pc = 0x000022F6u;
        return 0;

L_05EAF2:
        r->a[7] += 6u;                              /* 0x05EAF2 addq.l #$6, a7 */
        {
            uint32_t sp = r->a[7];                  /* 0x05EAF4 movem.l (a7)+, d0-d1/a0-a1 */
            r->d[0] = rd32(m, sp + 0u);
            r->d[1] = rd32(m, sp + 4u);
            r->a[0] = rd32(m, sp + 8u);
            r->a[1] = rd32(m, sp + 12u);
            r->a[7] = sp + 16u;
        }
    }

L_05EAF8:
    wr8(m, 0x0041F84Bu, 0x09u);                     /* 0x05EAF8 move.b #$9, $41f84b.l */
    wr8(m, 0x0041F84Cu, 0x3Bu);                     /* 0x05EB00 move.b #$3b, $41f84c.l */
    wr16(m, 0x0041F774u, 0u);                       /* 0x05EB08 clr.w $41f774.l */
    wr16(m, 0x0041F7DAu, 0u);                       /* 0x05EB0E clr.w $41f7da.l */
    wr8(m, 0x0041F865u, 0u);                        /* 0x05EB14 clr.b $41f865.l */
    wr8(m, 0x0041F863u, rd8(m, 0x0041F84Eu));       /* 0x05EB1A move.b $41f84e.l, $41f863.l */

    if (rd8(m, 0x0041F84Eu) == 1u) {                /* 0x05EB24..0x05EB2C cmpi.b #$1, $41f84e.l ; bne.b $5eb36 */
        a0 = 0x00413410u;                           /* 0x05EB2E..0x05EB34 lea.l $413410.l, a0 ; bra.b $5eb3c */
    } else {
        a0 = 0x00413510u;                           /* 0x05EB36 lea.l $413510.l, a0 */
    }
    r->a[0] = a0;
    {
        uint8_t d0b = rd8(m, a0 + 0x3Fu);           /* 0x05EB3C move.b $3f(a0), d0 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
        wr8(m, 0x0041F864u, d0b);                   /* 0x05EB40 move.b d0, $41f864.l */
    }
    wr16(m, 0x0041F772u, 0x000Au);                  /* 0x05EB46 move.w #$a, $41f772.l */
    wr8(m, 0x0041F84Fu, 0u);                        /* 0x05EB4E clr.b $41f84f.l */
    wr8(m, 0x0040AF56u, 0u);                        /* 0x05EB54 clr.b $40af56.l */

L_05EB5A:
    push_long(m, r, 0x0005EB60u);                   /* 0x05EB5A jsr $146c48.l (ROM data table) */
    r->pc = 0x00146C48u;
    return 0;

L_05EB60:
    push_long(m, r, 0x0005EB66u);                   /* 0x05EB60 jsr $14de2a.l (ROM data table) */
    r->pc = 0x0014DE2Au;
    return 0;

L_05EB66:
    push_long(m, r, 0x0005EB6Cu);                   /* 0x05EB66 jsr $1526f6.l (ROM data table) */
    r->pc = 0x001526F6u;
    return 0;

L_05EB6C:
    push_long(m, r, 0x0005EB72u);                   /* 0x05EB6C jsr $14fe10.l (ROM data table) */
    r->pc = 0x0014FE10u;
    return 0;

L_05EB72:
    push_long(m, r, 0x0005EB78u);                   /* 0x05EB72 jsr $147980.l (ROM data table) */
    r->pc = 0x00147980u;
    return 0;

L_05EB78:
    push_long(m, r, 0x0005EB7Eu);                   /* 0x05EB78 jsr $151dfe.l (ROM data table) */
    r->pc = 0x00151DFEu;
    return 0;

L_05EB7E:
    push_long(m, r, 0x0005EB84u);                   /* 0x05EB7E jsr $146e96.l (ROM data table) */
    r->pc = 0x00146E96u;
    return 0;

L_05EB84:
    push_long(m, r, 0x0005EB8Au);                   /* 0x05EB84 jsr $14864e.l (ROM data table) */
    r->pc = 0x0014864Eu;
    return 0;

L_05EB8A:
    push_long(m, r, 0x0005EB90u);                   /* 0x05EB8A jsr $1492d0.l (ROM data table) */
    r->pc = 0x001492D0u;
    return 0;

L_05EB90:
    push_long(m, r, 0x0005EB94u);                   /* 0x05EB90 bsr.w $60074 (ROM data table) */
    r->pc = 0x00060074u;
    return 0;

L_05EB94:
    r->pc = rd32(m, r->a[7]);                       /* 0x05EB94 rts */
    r->a[7] += 4u;
    return 0;
}
