/* ROM 0x08DE54: "SUBJECT TO SEVERE PENALTIES" / warning screen task coroutine with palette fades, timer/input wait loop, and trap #5 yields. */
#include "pb_auto.h"

/* ROM 0x00593C: clear all text, sprite, and scroll/palette buffers via Pb_00580C..0058DA. */
static int sub_00593C(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x00005940u);                   /* 0x00593C jsr $580c.w */
    if (Pb_00580C(m, r) < 0) return -1;
    push_long(m, r, 0x00005944u);                   /* 0x005940 jsr $585c.w */
    if (Pb_00585C(m, r) < 0) return -1;
    push_long(m, r, 0x00005948u);                   /* 0x005944 jsr $5886.w */
    if (Pb_005886(m, r) < 0) return -1;
    push_long(m, r, 0x0000594Cu);                   /* 0x005948 jsr $58b0.w */
    if (Pb_0058B0(m, r) < 0) return -1;
    push_long(m, r, 0x00005950u);                   /* 0x00594C jsr $58da.w */
    if (Pb_0058DA(m, r) < 0) return -1;
    r->a[7] += 4u;                                  /* 0x005950 rts */
    return 0;
}

/* ROM 0x002FF4: C-callable palette fade-in wrapper from 0x0031FA via Pb_002F00; returns slot pointer in D0. */
static int sub_002FF4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6_frame = sp - 4u;
    uint32_t save_sp = a6_frame - 16u;

    wr32(m, a6_frame, r->a[6]);                     /* 0x002FF4 link.w a6, #$0 */
    r->a[6] = a6_frame;

    r->a[7] = save_sp;                              /* 0x002FF8 movem.l d1-d2/a0-a1, -(a7) */
    wr32(m, save_sp + 0u, r->d[1]);
    wr32(m, save_sp + 4u, r->d[2]);
    wr32(m, save_sp + 8u, r->a[0]);
    wr32(m, save_sp + 12u, r->a[1]);

    r->a[1] = rd32(m, a6_frame + 8u);               /* 0x002FFC movea.l $8(a6), a1 */
    r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, a6_frame + 0x0Cu) << 6)); /* 0x003000,0x003010 move.w $c(a6), d0 ; lsl.w #$6, d0 */
    r->d[1] = set_word(r->d[1], rd16(m, a6_frame + 0x0Eu)); /* 0x003004 move.w $e(a6), d1 */
    r->d[2] = set_word(r->d[2], rd16(m, a6_frame + 0x10u)); /* 0x003008 move.w $10(a6), d2 */
    r->a[0] = 0x000031FAu;                          /* 0x00300C lea.l $31fa(pc), a0 */

    push_long(m, r, 0x00003016u);                   /* 0x003012 jsr $2f00(pc) */
    if (Pb_002F00(m, r) < 0) return -1;

    r->d[0] = r->a[0];                              /* 0x003016 move.l a0, d0 */
    r->d[1] = rd32(m, save_sp + 0u);                /* 0x003018 movem.l (a7)+, d1-d2/a0-a1 */
    r->d[2] = rd32(m, save_sp + 4u);
    r->a[0] = rd32(m, save_sp + 8u);
    r->a[1] = rd32(m, save_sp + 12u);
    r->a[6] = rd32(m, a6_frame);                    /* 0x00301C unlk a6 */
    r->a[7] = sp + 4u;                              /* 0x00301E rts */
    return 0;
}

int Pb_08DE54(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x08DE54u: goto L_08DE54;
    case 0x08DE56u: goto L_08DE56;
    case 0x08DE60u: goto L_08DE60;
    case 0x08DE68u: goto L_08DE68;
    case 0x08DE8Eu: goto L_08DE8E;
    case 0x08DE90u: goto L_08DE90;
    case 0x08DEC8u: goto L_08DEC8;
    case 0x08DF0Eu: goto L_08DF0E;
    case 0x08DF46u: goto L_08DF46;
    case 0x08DF66u: goto L_08DF66;
    case 0x08DF6Cu: goto L_08DF6C;
    default: return -1;
    }

L_08DE54:
    {
        uint32_t sp = r->a[7];                      /* 0x08DE54 trap #$5 */
        wr16(m, sp - 2u, 0x0094u);
        wr32(m, sp - 6u, 0x0008DE56u);
        wr16(m, sp - 8u, r->sr);
        r->a[7] = sp - 8u;
        r->sr = (r->sr & 0x3FFFu) | 0x2000u;
        r->pc = 0x00001108u;
        return 0;
    }

L_08DE56:
    wr8(m, a5 - 0x469u, 0xFFu);                     /* 0x08DE56 st.b -$469(a5) */
    wr8(m, a5 + 0x2FCCu, 0x00u);                    /* 0x08DE5A sf.b $2fcc(a5) */
    r->pc = 0x0008DE5Eu;                            /* 0x08DE5E trap #$5 */
    return 0;

L_08DE60:
    push_long(m, r, 0x0008DE66u);                   /* 0x08DE60 jsr $593c.l */
    if (sub_00593C(m, r) < 0) return -1;
    r->pc = 0x0008DE66u;                            /* 0x08DE66 trap #$5 */
    return 0;

L_08DE68:
    wr16(m, a5 - 0x640u, (uint16_t)(rd16(m, a5 - 0x640u) - 8u)); /* 0x08DE68 subq.w #$8, -$640(a5) */
    wr16(m, a5 - 0x638u, (uint16_t)(rd16(m, a5 - 0x638u) - 8u)); /* 0x08DE6C subq.w #$8, -$638(a5) */
    push_word(m, r, 0x0010u);                       /* 0x08DE70 move.w #$10, -(a7) */
    push_word(m, r, 0x0005u);                       /* 0x08DE74 move.w #$5, -(a7) */
    push_word(m, r, 0x000Au);                       /* 0x08DE78 move.w #$a, -(a7) */
    push_long(m, r, 0x00082C34u);                   /* 0x08DE7C move.l #$82c34, -(a7) */
    push_long(m, r, 0x0008DE88u);                   /* 0x08DE82 jsr $2ff4.l */
    if (sub_002FF4(m, r) < 0) return -1;
    r->a[7] += 10u;                                 /* 0x08DE88 lea.l $a(a7), a7 */
    r->pc = 0x0008DE8Cu;                            /* 0x08DE8C trap #$5 */
    return 0;

L_08DE8E:
    {
        uint32_t sp = r->a[7];                      /* 0x08DE8E trap #$5 */
        wr16(m, sp - 2u, 0x0094u);
        wr32(m, sp - 6u, 0x0008DE90u);
        wr16(m, sp - 8u, r->sr);
        r->a[7] = sp - 8u;
        r->sr = (r->sr & 0x3FFFu) | 0x2000u;
        r->pc = 0x00001108u;
        return 0;
    }

L_08DE90:
    push_word(m, r, 0x0000u);                       /* 0x08DE90 clr.w -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x08DE92 clr.w -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x08DE94 clr.w -(a7) */
    push_word(m, r, 0x000Au);                       /* 0x08DE96 move.w #$a, -(a7) */
    push_long(m, r, 0x00613114u);                   /* 0x08DE9A pea.l $613114.l */
    push_long(m, r, 0x00027A4Eu);                   /* 0x08DEA0 move.l #$27a4e, -(a7) */
    push_long(m, r, 0x0008DEACu);                   /* 0x08DEA6 jsr $53a0.l */
    if (Pb_0053A0(m, r) < 0) return -1;
    r->a[7] += 16u;                                 /* 0x08DEAC lea.l $10(a7), a7 */
    push_long(m, r, 0x0008DEB6u);                   /* 0x08DEB0 jsr $80a90.l */
    if (Pb_080A90(m, r) < 0) return -1;
    if ((uint8_t)r->d[0] == 0u) {                   /* 0x08DEB6..0x08DEB8 tst.b d0 ; bne.b $8dec2 */
        wr16(m, 0x0061C430u, 0x1402u);              /* 0x08DEBA move.w #$1402, $61c430.l */
    }
    r->d[7] = set_word(r->d[7], 0x0187u);           /* 0x08DEC2 move.w #$187, d7 */
    r->pc = 0x0008DEC6u;                            /* 0x08DEC6 trap #$5 */
    return 0;

L_08DEC8:
    push_long(m, r, 0x0008DECEu);                   /* 0x08DEC8 jsr $80aa4.l */
    if (Pb_080AA4(m, r) < 0) return -1;
    if (rd8(m, a5 - 0x442u) != 0u) {                /* 0x08DECE..0x08DED2 tst.b -$442(a5) ; bne.b $8dec6 */
        r->pc = 0x0008DEC6u;
        return 0;
    }
    if (rd8(m, a5 - 0x690u) != 0u) {                /* 0x08DED4..0x08DED8 tst.b -$690(a5) ; beq.w $8def6 (0x08DEDC..0x08DEF2 no capture reaches it yet, not counted) */
        r->d[0] = 0xFFFFFFFFu;                      /* 0x08DEDC moveq #$ff, d0 (no capture reaches it yet, not counted) */
        if ((rd8(m, a5 - 0x6ABu) & 0x80u) != 0u ||  /* 0x08DEDE..0x08DEE4 btst.b #$7, -$6ab(a5) ; bne.b $8def0 (no capture reaches it yet, not counted) */
            (rd8(m, a5 - 0x6A7u) & 0x80u) != 0u) {  /* 0x08DEE6..0x08DEEC btst.b #$7, -$6a7(a5) ; beq.w $8defc (no capture reaches it yet, not counted) */
            r->d[0] = 0u;                           /* 0x08DEF0 moveq #$0, d0 (no capture reaches it yet, not counted) */
        }
    } else {
        push_long(m, r, 0x0008DEFCu);               /* 0x08DEF6 jsr $27e2.l */
        if (Pb_0027E2(m, r) < 0) return -1;
    }
    {
        uint8_t n = ((uint8_t)r->d[0] & 0x80u) != 0u; /* 0x08DEFC tst.b d0 */
        wr8(m, a5 + 0x2FCCu, n ? 0x00u : 0xFFu);    /* 0x08DEFE spl.b $2fcc(a5) */
        if (n) {                                    /* 0x08DF02 dbpl d7, $8dec6 */
            uint16_t cnt = (uint16_t)(r->d[7] - 1u);
            r->d[7] = set_word(r->d[7], cnt);
            if (cnt != 0xFFFFu) {
                r->pc = 0x0008DEC6u;
                return 0;
            }
        }
    }
    push_long(m, r, 0x0008DF0Cu);                   /* 0x08DF06 jsr $2ee4.l (no capture reaches it yet, not counted) */
    if (Pb_002EE4(m, r) < 0) return -1;
    r->pc = 0x0008DF0Cu;                            /* 0x08DF0C trap #$5 (no capture reaches it yet, not counted) */
    return 0;

L_08DF0E:
    {
        uint16_t d0w = 0x0006u;                     /* 0x08DF0E move.w #$6, d0 */
        uint16_t d1w;
        if (rd8(m, a5 + 0x2FCCu) != 0u) {           /* 0x08DF12..0x08DF16 tst.b $2fcc(a5) ; beq.b $8df1c */
            d0w = 0x0004u;                          /* 0x08DF18 move.w #$4, d0 */
        }
        r->d[0] = set_word(r->d[0], d0w);
        push_long(m, r, r->d[0]);                   /* 0x08DF1C movem.l d0, -(a7) */
        push_word(m, r, 0x0010u);                   /* 0x08DF20 move.w #$10, -(a7) */
        push_word(m, r, d0w);                       /* 0x08DF24 move.w d0, -(a7) */
        push_word(m, r, 0x000Au);                   /* 0x08DF26 move.w #$a, -(a7) */
        push_long(m, r, 0x00082C34u);               /* 0x08DF2A move.l #$82c34, -(a7) */
        push_long(m, r, 0x0008DF36u);               /* 0x08DF30 jsr $3020.l */
        if (Pb_003020(m, r) < 0) return -1;
        r->a[7] += 10u;                             /* 0x08DF36 lea.l $a(a7), a7 */
        r->d[0] = rd32(m, r->a[7]);                 /* 0x08DF3A movem.l (a7)+, d0 */
        r->a[7] += 4u;
        d1w = (uint16_t)(1u << (r->d[0] & 63u));    /* 0x08DF3E..0x08DF40 moveq #$1, d1 ; lsl.w d0, d1 */
        r->d[1] = (uint32_t)d1w;
        push_long(m, r, r->d[1]);                   /* 0x08DF42 move.l d1, -(a7) */
        r->pc = 0x0008DF44u;                        /* 0x08DF44 trap #$4 */
        return 0;
    }

L_08DF46:
    r->a[7] += 4u;                                  /* 0x08DF46 addq.l #$4, a7 */
    push_long(m, r, 0x00613288u);                   /* 0x08DF48 pea.l $613288.l */
    push_long(m, r, 0x00027A4Eu);                   /* 0x08DF4E move.l #$27a4e, -(a7) */
    push_long(m, r, 0x0008DF5Au);                   /* 0x08DF54 jsr $5546.l */
    if (Pb_005546(m, r) < 0) return -1;
    r->a[7] += 8u;                                  /* 0x08DF5A lea.l $8(a7), a7 */
    wr16(m, 0x0061C430u, 0x0000u);                  /* 0x08DF5E clr.w $61c430.l */
    r->pc = 0x0008DF64u;                            /* 0x08DF64 trap #$5 */
    return 0;

L_08DF66:
    wr8(m, a5 - 0x469u, 0x00u);                     /* 0x08DF66 sf.b -$469(a5) */
    r->pc = 0x0008DF6Au;                            /* 0x08DF6A trap #$5 */
    return 0;

L_08DF6C:
    r->pc = 0x0008DF6Cu;                            /* 0x08DF6C rts (no capture reaches it yet, not counted) */
    return 0;
}
