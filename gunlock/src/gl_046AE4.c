/* ROM 0x046AE4: entry of the 0x046AE4 state: when bit 6 of A4+0x6C is set it
 * re-arms the 0x046B26 countdown, queues a 0x0424AE spark 0x4800 below the
 * object at A4+0x190/0x194 and then runs the shared 0x046B56 frame body. */
#include "gl_auto.h"

/* ROM 0x025676: push the continuation and tail-call 0x025930 after 0x0256AA. */
static int sub_25676(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x02567Au);                                       /* 0x025676 jsr $256aa(pc) */
    if (Gl_0256AA(m, r) < 0)
        return -1;
    return Gl_025930(m, r);                                           /* 0x02567A bra.w $25930 */
}

/* ROM 0x0424AE: queue one spark slot for the caller's D0.l/D1.l position.
 * D4 = sprite id, D2 = kind.  Everything is restored on the way out; the
 * 0x03A51A allocation it needs is not translated. */
static int sub_424AE(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, r->a[1]);                       /* 0x0424AE movem.l d0-d4/a1,-(a7) */
    push_long(m, r, r->d[4]);
    push_long(m, r, r->d[3]);
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);

    if ((rd8(m, r->a[5] - 0x34EFu) & 3u) != 0u) {   /* 0x0424B2 move.b -$34ef(a5),d2 ; andi.b #$3 ; beq */
        return -1;                                  /* 0x0424C6 jsr $3a51a.l not translated */
    }

    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x0424E4 movem.l (a7)+,d0-d4/a1 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->d[4] = rd32(m, r->a[7] + 16u);
    r->a[1] = rd32(m, r->a[7] + 20u);
    r->a[7] += 24u;
    r->a[7] += 4u;                                  /* 0x0424E8 rts */
    return 0;
}

/* ROM 0x046D44: "just hit" transition: award 0x2000, bump the A5-0x4732
 * counter, set A4+0x18A and hand the record at A4+0x190 to 0x044BAA. */
static int sub_46D44(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    r->d[0] = 0x00002000u;                                            /* 0x046D44 move.l #$2000,d0 */
    push_long(m, r, 0x046D50u);                                       /* 0x046D4A jsr $1f24.l */
    if (Gl_001F24(m, r) < 0)
        return -1;
    wr16(m, r->a[5] - 0x4732u,
         (uint16_t)(rd16(m, r->a[5] - 0x4732u) + 2u));                 /* 0x046D50 addq.w #$2,-$4732(a5) */
    wr8(m, a4 + 0x18Au, 0xFFu);                                       /* 0x046D54 st.b $18a(a4) */
    r->d[3] = (r->d[3] & 0xFFFF0000u) |
              (uint16_t)(rd16(m, r->a[5] - 0x7F0Au) & 0x0001u);        /* 0x046D58 move.w -$7f0a(a5),d3 ; 0x046D5C andi.w #$1 */
    r->a[0] = 0x00044C0Au;                                            /* 0x046D60 lea.l $44c0a(pc),a0 */
    r->a[2] = a4 + 0x0190u;                                           /* 0x046D64 lea.l $190(a4),a2 */
    /* 0x046D68 jmp $44baa(pc): 0x044BAA is not translated. */
    return -1;
}

/* ROM 0x046B56: shared frame body of the 0x046AE4/0x046B26 states: integrates
 * A4+0x190..0x198 into the position, runs the two hit boxes through 0x025676
 * plus the mask test 0x0307F8, draws through 0x02D904/0x029AB2 and
 * 0x02DB44/0x029BD8 and hands the sprite setup to 0x0306E6 or 0x030446. */
static int sub_46B56(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w;

    if (rd8(m, a4 + 0x20Fu) != 0u) {                                   /* 0x046B56 tst.b $20f(a4) ; 0x046B5A bne.b $46b92 */
        goto l_46B92;
    }
    r->d[0] = rd32(m, a4 + 0x08u);                                     /* 0x046B5C movem.l $8(a4),d0-d2 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);
    r->d[0] += 0xFFFFBC00u;                                            /* 0x046B62 addi.l #$ffffbc00,d0 */
    r->d[1] += rd32(m, a4 + 0x2D0u);                                   /* 0x046B68 add.l $2d0(a4),d1 */
    r->d[2] += 0xFFFFE000u;                                            /* 0x046B6C addi.l #$ffffe000,d2 */
    wr32(m, a4 + 0x190u, r->d[0]);                                     /* 0x046B72 movem.l d0-d2,$190(a4) */
    wr32(m, a4 + 0x194u, r->d[1]);
    wr32(m, a4 + 0x198u, r->d[2]);
    goto l_46BA4;                                                      /* 0x046B78 bra.b $46ba4 */

/* 0x046B7A is a separate handler entry (the ">0" branch of the $20F(a4)
 * test), not reached from 0x046B56: it is not translated here. */

l_46B92:
    r->d[0] = rd32(m, a4 + 0x19Cu);                                    /* 0x046B92 movem.l $19c(a4),d0-d2 */
    r->d[1] = rd32(m, a4 + 0x1A0u);
    r->d[2] = rd32(m, a4 + 0x1A4u);
    wr32(m, a4 + 0x190u, rd32(m, a4 + 0x190u) + r->d[0]);              /* 0x046B98 add.l d0,$190(a4) */
    wr32(m, a4 + 0x194u, rd32(m, a4 + 0x194u) + r->d[1]);              /* 0x046B9C add.l d1,$194(a4) */
    wr32(m, a4 + 0x198u, rd32(m, a4 + 0x198u) + r->d[2]);              /* 0x046BA0 add.l d2,$198(a4) */

l_46BA4:
    if ((int16_t)rd16(m, a4 + 0x182u) < 0)                             /* 0x046BA4 tst.w $182(a4) ; 0x046BA8 bmi.w $46c9c */
        goto l_46C9C;
    if (rd32(m, a4 + 0x198u) != 0u)                                    /* 0x046BAC tst.l $198(a4) ; 0x046BB0 bne.w $46c70 */
        goto l_46C70;
    if (rd8(m, a4 + 0x18Au) == 0u) {                                   /* 0x046BB4 tst.b $18a(a4) ; 0x046BB8 bne.b $46c12 */
        r->d[2] = rd32(m, a4 + 0x190u);                                /* 0x046BBA move.l $190(a4),d2 */
        r->d[4] = rd32(m, a4 + 0x194u);                                /* 0x046BBE move.l $194(a4),d4 */
        r->d[3] = r->d[2];                                             /* 0x046BC2 move.l d2,d3 */
        r->d[5] = r->d[4];                                             /* 0x046BC4 move.l d4,d5 */
        r->d[2] -= 0x00000800u;                                        /* 0x046BC6 subi.l #$800,d2 */
        r->d[3] += 0x00000800u;                                        /* 0x046BCC addi.l #$800,d3 */
        r->d[4] -= 0x00004800u;                                        /* 0x046BD2 subi.l #$4800,d4 */
        r->d[5] -= 0x00002000u;                                        /* 0x046BD8 subi.l #$2000,d5 */
        push_long(m, r, 0x046BE4u);                                    /* 0x046BDE jsr $25676.l */
        if (sub_25676(m, r) < 0)
            return -1;
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[1] & 0xFFFFu);       /* 0x046BE4 move.w d1,d0 */
        if ((r->d[1] & 0xFFFFu) == 0u) {                               /* 0x046BE6 beq.b $46c12 */
            goto l_46C12;
        }
        if (rd8(m, a4 + 0x6Fu) == 0u) {                                /* 0x046BE8 tst.b $6f(a4) ; 0x046BEC bne */
            r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(r->d[0] & 0x3FFFu); /* 0x046BEE andi.w #$3fff,d0 */
            w = (uint16_t)(rd16(m, a4 + 0x182u) - (uint16_t)r->d[0]);  /* 0x046BF2 sub.w d0,$182(a4) */
            wr16(m, a4 + 0x182u, w);
            if ((int16_t)w < 0)                                        /* 0x046BF6 bmi.w $46d6c */
                return -1;                    /* 0x046D6C death path: not translated */
            if ((int16_t)rd16(m, a4 + 0x182u) <= 0x23) {               /* 0x046BFA cmpi.w #$23,$182(a4) ; 0x046C00 bgt */
                push_long(m, r, 0x046C06u);                            /* 0x046C02 jsr $46d44(pc) */
                if (sub_46D44(m, r) < 0)
                    return -1;
            }
        }
        if ((int16_t)rd16(m, a4 + 0x188u) < 0)                         /* 0x046C06 tst.w $188(a4) ; 0x046C0A bpl */
            wr16(m, a4 + 0x188u, 0x0001u);                             /* 0x046C0C move.w #$1,$188(a4) */
    }

l_46C12:
    r->d[2] = rd32(m, a4 + 0x190u);                                    /* 0x046C12 move.l $190(a4),d2 */
    r->d[4] = rd32(m, a4 + 0x194u);                                    /* 0x046C16 move.l $194(a4),d4 */
    r->d[3] = r->d[2];                                                 /* 0x046C1A move.l d2,d3 */
    r->d[5] = r->d[4];                                                 /* 0x046C1C move.l d4,d5 */
    r->d[2] -= 0x00001000u;                                            /* 0x046C1E subi.l #$1000,d2 */
    r->d[3] += 0x00001000u;                                            /* 0x046C24 addi.l #$1000,d3 */
    r->d[4] -= 0x00002000u;                                            /* 0x046C2A subi.l #$2000,d4 */
    r->d[5] += 0x00003800u;                                            /* 0x046C30 addi.l #$3800,d5 */
    push_long(m, r, 0x046C3Cu);                                        /* 0x046C36 jsr $25676.l */
    if (sub_25676(m, r) < 0)
        return -1;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[1] & 0xFFFFu);           /* 0x046C3C move.w d1,d0 */
    if ((r->d[1] & 0xFFFFu) == 0u)                                     /* 0x046C3E beq.b $46c70 */
        goto l_46C70;
    if (rd8(m, a4 + 0x6Fu) == 0u) {                                    /* 0x046C40 tst.b $6f(a4) ; 0x046C44 bne */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(r->d[0] & 0x3FFFu); /* 0x046C46 andi.w #$3fff,d0 */
        w = (uint16_t)(rd16(m, a4 + 0x182u) - (uint16_t)r->d[0]);      /* 0x046C4A sub.w d0,$182(a4) */
        wr16(m, a4 + 0x182u, w);
        if ((int16_t)w < 0)                                            /* 0x046C4E bmi.w $46d6c */
            return -1;                        /* 0x046D6C death path: not translated */
        if (rd8(m, a4 + 0x18Au) == 0u) {                               /* 0x046C52 tst.b $18a(a4) ; 0x046C56 bne */
            if ((int16_t)rd16(m, a4 + 0x182u) <= 0x23) {               /* 0x046C58 cmpi.w #$23,$182(a4) ; 0x046C5E bgt */
                push_long(m, r, 0x046C64u);                            /* 0x046C60 jsr $46d44(pc) */
                if (sub_46D44(m, r) < 0)
                    return -1;
            }
        }
    }
    if ((int16_t)rd16(m, a4 + 0x188u) < 0)                             /* 0x046C64 tst.w $188(a4) ; 0x046C68 bpl */
        wr16(m, a4 + 0x188u, 0x0001u);                                 /* 0x046C6A move.w #$1,$188(a4) */

l_46C70:
    r->a[0] = a4 + 0x01A8u;                                            /* 0x046C70 lea.l $1a8(a4),a0 */
    push_long(m, r, 0x046C7Au);                                        /* 0x046C74 jsr $307f8.l */
    if (Gl_0307F8(m, r) < 0)
        return -1;
    if ((r->d[1] & 0xFFFFu) != 0u) {                                   /* 0x046C7A beq.b $46c9c */
        if (rd8(m, a4 + 0x6Fu) == 0u) {                                /* 0x046C7C tst.b $6f(a4) ; 0x046C80 bne */
            r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[1] & 0xFFFFu);   /* 0x046C82 move.w d1,d0 */
            r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(r->d[0] & 0x3FFFu); /* 0x046C84 andi.w #$3fff,d0 */
            w = (uint16_t)(rd16(m, a4 + 0x182u) - (uint16_t)r->d[0]);  /* 0x046C88 sub.w d0,$182(a4) */
            wr16(m, a4 + 0x182u, w);
            if ((int16_t)w < 0)                                        /* 0x046C8C bmi.w $46d6c */
                return -1;                    /* 0x046D6C death path: not translated */
        }
        if ((int16_t)rd16(m, a4 + 0x188u) < 0)                         /* 0x046C90 tst.w $188(a4) ; 0x046C94 bpl */
            wr16(m, a4 + 0x188u, 0x0001u);                             /* 0x046C96 move.w #$1,$188(a4) */
    }

l_46C9C:
    r->d[3] = 0x0000002Au;                                             /* 0x046C9C moveq #$2a,d3 */
    if (rd32(m, a4 + 0x198u) != 0u)                                    /* 0x046C9E tst.l $198(a4) ; 0x046CA2 beq */
        r->d[3] = 0x00000030u;                                         /* 0x046CA4 moveq #$30,d3 */
    if ((int16_t)rd16(m, a4 + 0x188u) >= 0) {                          /* 0x046CA6 tst.w $188(a4) ; 0x046CAA bmi */
        w = (uint16_t)(rd16(m, a4 + 0x188u) - 1u);                     /* 0x046CAC subq.w #$1,$188(a4) */
        wr16(m, a4 + 0x188u, w);
        if ((int16_t)w >= 0)                                           /* 0x046CB0 bmi.b $46cb4 */
            r->d[3] = 0x00000002u;                                     /* 0x046CB2 moveq #$2,d3 */
    }
    r->a[0] = 0x000C1432u;                                             /* 0x046CB4 lea.l $c1432.l,a0 */
    r->d[0] = rd32(m, a4 + 0x190u);                                    /* 0x046CBA movem.l $190(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 0x194u);
    r->d[2] = rd32(m, a4 + 0x198u);                                    /* 0x046CC0 move.l $198(a4),d2 */
    if (r->d[2] == 0u) {                                               /* 0x046CC4 bne.b $46cce */
        push_long(m, r, 0x046CCCu);                                    /* 0x046CC6 jsr $2d904.l */
        if (Gl_02D904(m, r) < 0)
            return -1;
    } else {
        push_long(m, r, 0x046CD4u);                                    /* 0x046CCE jsr $29ab2.l */
        if (Gl_029AB2(m, r) < 0)
            return -1;
    }

    r->a[0] = 0x000C141Au;                                             /* 0x046CD4 lea.l $c141a.l,a0 */
    r->d[5] = 0u;                                                      /* 0x046CDA moveq #$0,d5 */
    if (rd8(m, a4 + 0x18Au) != 0u)                                     /* 0x046CDC tst.b $18a(a4) ; 0x046CE0 beq */
        r->d[5] = 1u;                                                  /* 0x046CE2 moveq #$1,d5 */
    r->d[0] = rd32(m, a4 + 0x190u);                                    /* 0x046CE4 movem.l $190(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 0x194u);
    r->d[2] = rd32(m, a4 + 0x198u);                                    /* 0x046CEA move.l $198(a4),d2 */
    if (r->d[2] == 0u) {                                               /* 0x046CEE bne.b $46cf8 */
        push_long(m, r, 0x046CF6u);                                    /* 0x046CF0 jsr $2db44.l */
        if (Gl_02DB44(m, r) < 0)
            return -1;
    } else {
        r->d[2] += 0x00000100u;                                        /* 0x046CF8 addi.l #$100,d2 */
        push_long(m, r, 0x046D04u);                                    /* 0x046CFE jsr $29bd8.l */
        if (Gl_029BD8(m, r) < 0)
            return -1;
    }

    wr16(m, a4 + 0x18Cu, (uint16_t)r->d[0]);                           /* 0x046D04 movem.w d0-d1,$18c(a4) */
    wr16(m, a4 + 0x18Eu, (uint16_t)r->d[1]);
    wr8(m, a4 + 0x18Bu, (uint8_t)r->d[4]);                             /* 0x046D0A move.b d4,$18b(a4) */
    if ((int16_t)rd16(m, a4 + 0x182u) < 0) {                           /* 0x046D0E move.w $182(a4),d2 ; 0x046D12 bmi */
        r->a[7] += 4u;                                                 /* 0x046D42 rts */
        return 0;
    }
    r->d[2] = (r->d[2] & 0xFFFF0000u) | rd16(m, a4 + 0x182u);          /* 0x046D0E move.w $182(a4),d2 */
    r->a[0] = a4 + 0x01A8u;                                            /* 0x046D14 lea.l $1a8(a4),a0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x18Cu);        /* 0x046D18 movem.w $18c(a4),d0-d1 */
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x18Eu);
    r->d[5] = rd32(m, a4 + 0x190u);                                    /* 0x046D1E movem.l $190(a4),d5-d7 */
    r->d[6] = rd32(m, a4 + 0x194u);
    r->d[7] = rd32(m, a4 + 0x198u);
    if (r->d[7] == 0u)                                                 /* 0x046D24 tst.l d7 ; 0x046D26 bne */
        return Gl_0306E6(m, r);                                        /* 0x046D28 jmp $306e6.l */
    r->d[2] = (r->d[2] << 16) | (r->d[2] >> 16);                       /* 0x046D2E swap d2 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | 0x0002u;                       /* 0x046D30 move.w #$2,d2 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x0006u;                       /* 0x046D34 move.w #$6,d3 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, a4 + 0x18Bu);           /* 0x046D38 move.b $18b(a4),d4 */
    return Gl_030446(m, r);                                            /* 0x046D3C jmp $30446.l */
}

int Gl_046AE4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    /* 0x046AE4 btst.b #$6,$6c(a4) ; 0x046AEA beq.w $46b56 */
    if ((rd8(m, a4 + 0x6Cu) & (1u << 6)) == 0u)
        return sub_46B56(m, r);
    wr32(m, a4 + 0x184u, 0x00046B26u);                                 /* 0x046AEE move.l #$46b26,$184(a4) */
    wr16(m, a4 + 0x1ACu, 0x000Fu);                                     /* 0x046AF6 move.w #$f,$1ac(a4) */

    if (rd8(m, a4 + 0x18Au) == 0u) {                                   /* 0x046AFC tst.b $18a(a4) ; 0x046B00 bne.b $46b40 */
        r->d[0] = rd32(m, a4 + 0x190u);                                /* 0x046B02 movem.l $190(a4),d0-d1 */
        r->d[1] = rd32(m, a4 + 0x194u);
        r->d[1] -= 0x00004800u;                                        /* 0x046B08 subi.l #$4800,d1 */
        r->d[4] = 0x00000042u;                                         /* 0x046B0E moveq #$42,d4 */
        r->d[4] = (r->d[4] & 0xFFFF0000u) |
                  (uint16_t)((uint16_t)r->d[4] + rd16(m, r->a[5] - 0x5CF0u)); /* 0x046B10 add.w -$5cf0(a5),d4 */
        r->d[4] = (r->d[4] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[4] << 8); /* 0x046B14 lsl.w #$8,d4 */
        /* 0x046B16 jsr $424ae.l ; 0x046B1C beq.b $46b40 */
        if ((rd8(m, r->a[5] - 0x34EFu) & 3u) == 0u)
            goto l_46B40;
        push_long(m, r, 0x00046B1Cu);
        if (sub_424AE(m, r) < 0)
            return -1;
        wr32(m, a4 + 0x2D0u, 0x00001300u);                             /* 0x046B1E move.l #$1300,$2d0(a4) */
    }

    /* 0x046B26 subq.w #$1,$1ac(a4) ; 0x046B2A bmi.b $46b40 */
    wr16(m, a4 + 0x1ACu, (uint16_t)(rd16(m, a4 + 0x1ACu) - 1u));
    if ((int16_t)rd16(m, a4 + 0x1ACu) >= 0) {
        r->d[0] = rd32(m, a4 + 0x2D0u);                                /* 0x046B2C move.l $2d0(a4),d0 */
        r->d[0] -= 0x00001000u;                                        /* 0x046B30 subi.l #$1000,d0 */
        r->d[0] = (uint32_t)((int32_t)r->d[0] >> 3);                   /* 0x046B36 asr.l #$3,d0 */
        wr32(m, a4 + 0x2D0u, rd32(m, a4 + 0x2D0u) - r->d[0]);          /* 0x046B38 sub.l d0,$2d0(a4) */
        return sub_46B56(m, r);                                        /* 0x046B3C bra.w $46b56 */
    }

l_46B40:
    wr32(m, a4 + 0x184u, 0x00046B56u);                                 /* 0x046B40 move.l #$46b56,$184(a4) */
    wr8(m, a4 + 0x6Cu,
        (uint8_t)(rd8(m, a4 + 0x6Cu) & (uint8_t)~(1u << 6)));          /* 0x046B48 bclr.b #$6,$6c(a4) */
    wr32(m, a4 + 0x2D0u, 0x00001000u);                                 /* 0x046B4E move.l #$1000,$2d0(a4) */
    return sub_46B56(m, r);                                            /* -> 0x046B56 */
}
