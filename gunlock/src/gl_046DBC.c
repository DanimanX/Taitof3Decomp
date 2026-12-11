/* ROM 0x046DBC: Decrement A4+0x1AC countdown; while >= 0 run 0x046B56, otherwise switch A4+0x184 to 0x046DD2, reload A4+0x1AC=12, and fall into 0x046DD2. */
#include "gl_auto.h"

/* 0x025676: call 0x0256AA then tail-call 0x025930. */
static int sub_25676(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0002567Au);                                       /* 0x025676 jsr $256aa(pc) */
    if (Gl_0256AA(m, r) < 0)
        return -1;
    return Gl_025930(m, r);                                             /* 0x02567A bra.w $25930 */
}

/* 0x046D44: award 0x2000, bump A5-0x4732, set A4+0x18A, and tail-jump to 0x044BAA. */
static int sub_46D44(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    r->d[0] = 0x00002000u;                                              /* 0x046D44 move.l #$2000,d0 */
    push_long(m, r, 0x00046D50u);                                       /* 0x046D4A jsr $1f24.l */
    if (Gl_001F24(m, r) < 0)
        return -1;
    wr16(m, r->a[5] - 0x4732u,
         (uint16_t)(rd16(m, r->a[5] - 0x4732u) + 2u));                  /* 0x046D50 addq.w #$2,-$4732(a5) */
    wr8(m, a4 + 0x018Au, 0xFFu);                                        /* 0x046D54 st.b $18a(a4) */
    r->d[3] = set_word(r->d[3], (uint16_t)(rd16(m, r->a[5] - 0x7F0Au) & 0x0001u)); /* 0x046D58..0x046D5C */
    r->a[0] = 0x00044C0Au;                                              /* 0x046D60 lea.l $44c0a(pc),a0 */
    r->a[2] = a4 + 0x0190u;                                             /* 0x046D64 lea.l $190(a4),a2 */
    return Gl_044BAA(m, r);                                             /* 0x046D68 jmp $44baa(pc) */
}

/* ROM 0x046B56: integrate shadow position/velocity, test hitboxes & mask, and draw sprite. */
static int sub_46B56(const f3mem_t *m, f3regs_t *r, int at_46b7a)
{
    uint32_t a4 = r->a[4];
    uint16_t w;

    if (at_46b7a) {
        /* 0x046B7A movem.l $19c(a4),d0-d2 ; asr.l #4 ; sub.l */
        for (unsigned i = 0; i < 3u; ++i) {
            uint32_t v = rd32(m, a4 + 0x019Cu + 4u * i);
            v -= (uint32_t)((int32_t)v >> 4);
            wr32(m, a4 + 0x019Cu + 4u * i, v);
        }
        goto l_46B92;
    }

    if (rd8(m, a4 + 0x020Fu) != 0u)                                     /* 0x046B56 tst.b $20f(a4) ; 0x046B5A bne.b $46b92 */
        goto l_46B92;

    r->d[0] = rd32(m, a4 + 0x08u) + 0xFFFFBC00u;                        /* 0x046B5C..0x046B62 */
    r->d[1] = rd32(m, a4 + 0x0Cu) + rd32(m, a4 + 0x02D0u);              /* 0x046B68 */
    r->d[2] = rd32(m, a4 + 0x10u) + 0xFFFFE000u;                        /* 0x046B6C */
    wr32(m, a4 + 0x0190u, r->d[0]);                                     /* 0x046B72 movem.l d0-d2,$190(a4) */
    wr32(m, a4 + 0x0194u, r->d[1]);
    wr32(m, a4 + 0x0198u, r->d[2]);
    goto l_46BA4;                                                       /* 0x046B78 bra.b $46ba4 */

l_46B92:
    r->d[0] = rd32(m, a4 + 0x019Cu);                                    /* 0x046B92 movem.l $19c(a4),d0-d2 */
    r->d[1] = rd32(m, a4 + 0x01A0u);
    r->d[2] = rd32(m, a4 + 0x01A4u);
    wr32(m, a4 + 0x0190u, rd32(m, a4 + 0x0190u) + r->d[0]);             /* 0x046B98 add.l d0,$190(a4) */
    wr32(m, a4 + 0x0194u, rd32(m, a4 + 0x0194u) + r->d[1]);             /* 0x046B9C add.l d1,$194(a4) */
    wr32(m, a4 + 0x0198u, rd32(m, a4 + 0x0198u) + r->d[2]);             /* 0x046BA0 add.l d2,$198(a4) */

l_46BA4:
    if ((int16_t)rd16(m, a4 + 0x0182u) < 0)                             /* 0x046BA4 tst.w $182(a4) ; 0x046BA8 bmi.w $46c9c */
        goto l_46C9C;
    if (rd32(m, a4 + 0x0198u) != 0u)                                    /* 0x046BAC tst.l $198(a4) ; 0x046BB0 bne.w $46c70 */
        goto l_46C70;
    if (rd8(m, a4 + 0x018Au) == 0u) {                                   /* 0x046BB4 tst.b $18a(a4) ; 0x046BB8 bne.b $46c12 */
        r->d[2] = rd32(m, a4 + 0x0190u);                                /* 0x046BBA */
        r->d[4] = rd32(m, a4 + 0x0194u);                                /* 0x046BBE */
        r->d[3] = r->d[2];                                              /* 0x046BC2 */
        r->d[5] = r->d[4];                                              /* 0x046BC4 */
        r->d[2] -= 0x00000800u;                                         /* 0x046BC6 */
        r->d[3] += 0x00000800u;                                         /* 0x046BCC */
        r->d[4] -= 0x00004800u;                                         /* 0x046BD2 */
        r->d[5] -= 0x00002000u;                                         /* 0x046BD8 */
        push_long(m, r, 0x00046BE4u);                                   /* 0x046BDE jsr $25676.l */
        if (sub_25676(m, r) < 0)
            return -1;
        r->d[0] = set_word(r->d[0], (uint16_t)r->d[1]);                 /* 0x046BE4 move.w d1,d0 */
        if ((r->d[1] & 0xFFFFu) != 0u) {                                /* 0x046BE6 beq.b $46c12 */
            if (rd8(m, a4 + 0x6Fu) == 0u) {                             /* 0x046BE8 tst.b $6f(a4) ; 0x046BEC bne */
                r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0x3FFFu)); /* 0x046BEE andi.w #$3fff,d0 */
                w = (uint16_t)(rd16(m, a4 + 0x0182u) - (uint16_t)r->d[0]);  /* 0x046BF2 sub.w d0,$182(a4) */
                wr16(m, a4 + 0x0182u, w);
                if ((int16_t)w < 0)                                     /* 0x046BF6 bmi.w $46d6c */
                    return -1;
                if ((int16_t)w <= 0x23) {                               /* 0x046BFA cmpi.w #$23,$182(a4) ; 0x046C00 bgt */
                    push_long(m, r, 0x00046C06u);                       /* 0x046C02 jsr $46d44(pc) */
                    if (sub_46D44(m, r) < 0)
                        return -1;
                }
            }
            if ((int16_t)rd16(m, a4 + 0x0188u) < 0)                     /* 0x046C06 tst.w $188(a4) ; 0x046C0A bpl */
                wr16(m, a4 + 0x0188u, 0x0001u);                         /* 0x046C0C move.w #$1,$188(a4) */
        }
    }

    r->d[2] = rd32(m, a4 + 0x0190u);                                    /* 0x046C12 */
    r->d[4] = rd32(m, a4 + 0x0194u);                                    /* 0x046C16 */
    r->d[3] = r->d[2];                                                  /* 0x046C1A */
    r->d[5] = r->d[4];                                                  /* 0x046C1C */
    r->d[2] -= 0x00001000u;                                             /* 0x046C1E */
    r->d[3] += 0x00001000u;                                             /* 0x046C24 */
    r->d[4] -= 0x00002000u;                                             /* 0x046C2A */
    r->d[5] += 0x00003800u;                                             /* 0x046C30 */
    push_long(m, r, 0x00046C3Cu);                                       /* 0x046C36 jsr $25676.l */
    if (sub_25676(m, r) < 0)
        return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[1]);                     /* 0x046C3C move.w d1,d0 */
    if ((r->d[1] & 0xFFFFu) != 0u) {                                    /* 0x046C3E beq.b $46c70 */
        if (rd8(m, a4 + 0x6Fu) == 0u) {                                 /* 0x046C40 tst.b $6f(a4) ; 0x046C44 bne */
            r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0x3FFFu)); /* 0x046C46 andi.w #$3fff,d0 */
            w = (uint16_t)(rd16(m, a4 + 0x0182u) - (uint16_t)r->d[0]);  /* 0x046C4A sub.w d0,$182(a4) */
            wr16(m, a4 + 0x0182u, w);
            if ((int16_t)w < 0)                                         /* 0x046C4E bmi.w $46d6c */
                return -1;
            if (rd8(m, a4 + 0x018Au) == 0u && (int16_t)w <= 0x23) {    /* 0x046C52..0x046C5E */
                push_long(m, r, 0x00046C64u);                           /* 0x046C60 jsr $46d44(pc) */
                if (sub_46D44(m, r) < 0)
                    return -1;
            }
        }
        if ((int16_t)rd16(m, a4 + 0x0188u) < 0)                         /* 0x046C64 tst.w $188(a4) ; 0x046C68 bpl */
            wr16(m, a4 + 0x0188u, 0x0001u);                             /* 0x046C6A move.w #$1,$188(a4) */
    }

l_46C70:
    r->a[0] = a4 + 0x01A8u;                                             /* 0x046C70 lea.l $1a8(a4),a0 */
    push_long(m, r, 0x00046C7Au);                                       /* 0x046C74 jsr $307f8.l */
    if (Gl_0307F8(m, r) < 0)
        return -1;
    if ((r->d[1] & 0xFFFFu) != 0u) {                                    /* 0x046C7A beq.b $46c9c */
        if (rd8(m, a4 + 0x6Fu) == 0u) {                                 /* 0x046C7C tst.b $6f(a4) ; 0x046C80 bne */
            r->d[0] = set_word(r->d[0], (uint16_t)r->d[1]);             /* 0x046C82 move.w d1,d0 */
            r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0x3FFFu)); /* 0x046C84 andi.w #$3fff,d0 */
            w = (uint16_t)(rd16(m, a4 + 0x0182u) - (uint16_t)r->d[0]);  /* 0x046C88 sub.w d0,$182(a4) */
            wr16(m, a4 + 0x0182u, w);
            if ((int16_t)w < 0)                                         /* 0x046C8C bmi.w $46d6c */
                return -1;
        }
        if ((int16_t)rd16(m, a4 + 0x0188u) < 0)                         /* 0x046C90 tst.w $188(a4) ; 0x046C94 bpl */
            wr16(m, a4 + 0x0188u, 0x0001u);                             /* 0x046C96 move.w #$1,$188(a4) */
    }

l_46C9C:
    r->d[3] = 0x0000002Au;                                              /* 0x046C9C moveq #$2a,d3 */
    if (rd32(m, a4 + 0x0198u) != 0u)                                    /* 0x046C9E tst.l $198(a4) ; 0x046CA2 beq */
        r->d[3] = 0x00000030u;                                          /* 0x046CA4 moveq #$30,d3 */
    w = rd16(m, a4 + 0x0188u);                                          /* 0x046CA6 tst.w $188(a4) ; 0x046CAA bmi */
    if ((int16_t)w >= 0) {
        w = (uint16_t)(w - 1u);                                         /* 0x046CAC subq.w #$1,$188(a4) */
        wr16(m, a4 + 0x0188u, w);
        if ((int16_t)w >= 0)                                            /* 0x046CB0 bmi.b $46cb4 */
            r->d[3] = 0x00000002u;                                      /* 0x046CB2 moveq #$2,d3 */
    }

    r->a[0] = 0x000C1432u;                                              /* 0x046CB4 lea.l $c1432.l,a0 */
    r->d[0] = rd32(m, a4 + 0x0190u);                                    /* 0x046CBA movem.l $190(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 0x0194u);
    r->d[2] = rd32(m, a4 + 0x0198u);                                    /* 0x046CC0 move.l $198(a4),d2 */
    if (r->d[2] == 0u) {                                                /* 0x046CC4 bne.b $46cce */
        push_long(m, r, 0x00046CCCu);                                   /* 0x046CC6 jsr $2d904.l */
        if (Gl_02D904(m, r) < 0)
            return -1;
    } else {
        push_long(m, r, 0x00046CD4u);                                   /* 0x046CCE jsr $29ab2.l */
        if (Gl_029AB2(m, r) < 0)
            return -1;
    }

    r->a[0] = 0x000C141Au;                                              /* 0x046CD4 lea.l $c141a.l,a0 */
    r->d[5] = rd8(m, a4 + 0x018Au) != 0u ? 1u : 0u;                     /* 0x046CDA..0x046CE2 */
    r->d[0] = rd32(m, a4 + 0x0190u);                                    /* 0x046CE4 movem.l $190(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 0x0194u);
    r->d[2] = rd32(m, a4 + 0x0198u);                                    /* 0x046CEA move.l $198(a4),d2 */
    if (r->d[2] == 0u) {                                                /* 0x046CEE bne.b $46cf8 */
        push_long(m, r, 0x00046CF6u);                                   /* 0x046CF0 jsr $2db44.l */
        if (Gl_02DB44(m, r) < 0)
            return -1;
    } else {
        r->d[2] += 0x00000100u;                                         /* 0x046CF8 addi.l #$100,d2 */
        push_long(m, r, 0x00046D04u);                                   /* 0x046CFE jsr $29bd8.l */
        if (Gl_029BD8(m, r) < 0)
            return -1;
    }

    wr16(m, a4 + 0x018Cu, (uint16_t)r->d[0]);                           /* 0x046D04 movem.w d0-d1,$18c(a4) */
    wr16(m, a4 + 0x018Eu, (uint16_t)r->d[1]);
    wr8(m, a4 + 0x018Bu, (uint8_t)r->d[4]);                             /* 0x046D0A move.b d4,$18b(a4) */
    w = rd16(m, a4 + 0x0182u);                                          /* 0x046D0E move.w $182(a4),d2 */
    r->d[2] = set_word(r->d[2], w);
    if ((int16_t)w < 0) {                                               /* 0x046D12 bmi.b $46d42 */
        r->a[7] += 4u;                                                  /* 0x046D42 rts */
        return 0;
    }

    r->a[0] = a4 + 0x01A8u;                                             /* 0x046D14 lea.l $1a8(a4),a0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x018Cu);        /* 0x046D18 movem.w $18c(a4),d0-d1 */
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x018Eu);
    r->d[5] = rd32(m, a4 + 0x0190u);                                    /* 0x046D1E movem.l $190(a4),d5-d7 */
    r->d[6] = rd32(m, a4 + 0x0194u);
    r->d[7] = rd32(m, a4 + 0x0198u);
    if (r->d[7] == 0u) {                                                /* 0x046D24 tst.l d7 ; 0x046D26 bne */
        uint32_t d1_hi = r->d[1] & 0xFFFFFF00u;
        int rc = Gl_0306E6(m, r);                                       /* 0x046D28 jmp $306e6.l */
        r->d[1] = d1_hi | (r->d[1] & 0xFFu);
        return rc;
    }
    r->d[2] = (r->d[2] << 16) | (r->d[2] >> 16);                        /* 0x046D2E swap d2 */
    r->d[2] = set_word(r->d[2], 0x0002u);                               /* 0x046D30 move.w #$2,d2 */
    r->d[3] = set_word(r->d[3], 0x0006u);                               /* 0x046D34 move.w #$6,d3 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, a4 + 0x018Bu);           /* 0x046D38 move.b $18b(a4),d4 */
    return Gl_030446(m, r);                                             /* 0x046D3C jmp $30446.l */
}

/* ROM 0x046DD2: decrement A4+0x1AC countdown; while >= 0 damp and run 0x046B7A, else clear A4+0x180 and rts. */
static int sub_46DD2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w = (uint16_t)(rd16(m, a4 + 0x01ACu) - 1u);                /* 0x046DD2 subq.w #$1,$1ac(a4) */
    wr16(m, a4 + 0x01ACu, w);
    if ((int16_t)w >= 0)                                                /* 0x046DD6 bpl.w $46b7a */
        return sub_46B56(m, r, 1);
    wr16(m, a4 + 0x0180u, 0u);                                          /* 0x046DDA clr.w $180(a4) */
    r->a[7] += 4u;                                                      /* 0x046DDE rts */
    return 0;
}

int Gl_046DBC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w = (uint16_t)(rd16(m, a4 + 0x01ACu) - 1u);                /* 0x046DBC subq.w #$1,$1ac(a4) */
    wr16(m, a4 + 0x01ACu, w);
    if ((int16_t)w >= 0)                                                /* 0x046DC0 bpl.w $46b56 */
        return sub_46B56(m, r, 0);
    wr32(m, a4 + 0x0184u, 0x00046DD2u);                                 /* 0x046DC4 move.l #$46dd2,$184(a4) */
    wr16(m, a4 + 0x01ACu, 0x000Cu);                                     /* 0x046DCC move.w #$c,$1ac(a4) */
    return sub_46DD2(m, r);                                             /* falls into 0x046DD2 */
}
