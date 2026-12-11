/* ROM 0x04418A: one frame of the "laser-pod" enemy's state machine.  When the
 * target is far (> $A00 away on the X axis) it re-arms the next state
 * (A4+4 = 0x44228), reloads the state timer at A4+0x62, runs the 0x444DE
 * blocked-mask dispatch, integrates the velocity (A4+0x18/0x1C into
 * A4+8/0xC), then the shared 0x445EA body: three AABB hit tests (0x25632 and
 * 2x 0x25676), the hit-flash timer at A4+0x3A, the laser-slot lock
 * (0x3A8EA), two 0x2DB44 sprite queues and the weapon sub-handlers at
 * A4+0x94/0xC4/0x2C8; falls through 0x44228's screen-bounds check and the
 * 0x444DE/0x444D4 tail before reaching the rts at 0x4487C. */
#include "gl_auto.h"

/* ROM 0x044580: velocity integrator entered through A4+0x7C: decay
 * A4+0x18/0x1C by 1/8 (zero it when the remaining step is under 8), then add
 * the result to the position at A4+8/0xC (0x445DA). */
static void sub_044580(const f3mem_t *m, f3regs_t *r, uint32_t a4)
{
    int32_t d0 = (int32_t)rd32(m, a4 + 0x18u);          /* 0x044580 movem.l */
    int32_t d1 = (int32_t)rd32(m, a4 + 0x1Cu);
    int32_t s0 = d0 >> 3;                               /* 0x044586 asr.l #3 */
    int32_t s1 = d1 >> 3;                               /* 0x044588 asr.l #3 */

    if (!(s0 < -8 || s0 > 8 || s1 < -8 || s1 > 8)) {    /* 0x04458A..0x0445A8 */
        d0 = (int32_t)rd32(m, a4 + 0x18u);              /* 0x0445AA */
        d1 = (int32_t)rd32(m, a4 + 0x1Cu);              /* 0x0445AE */
    }
    wr32(m, a4 + 0x18u, (uint32_t)((int32_t)rd32(m, a4 + 0x18u) - d0)); /* 0x0445B2 */
    wr32(m, a4 + 0x1Cu, (uint32_t)((int32_t)rd32(m, a4 + 0x1Cu) - d1)); /* 0x0445B6 */

    /* 0x0445DA movem.l $18(a4),d0-d1 ; add.l d0,$8(a4) ; add.l d1,$c(a4) */
    d0 = (int32_t)rd32(m, a4 + 0x18u);
    d1 = (int32_t)rd32(m, a4 + 0x1Cu);
    wr32(m, a4 + 8u, (uint32_t)((int32_t)rd32(m, a4 + 8u) + d0));
    wr32(m, a4 + 0xCu, (uint32_t)((int32_t)rd32(m, a4 + 0xCu) + d1));
    r->d[0] = (uint32_t)d0;
    r->d[1] = (uint32_t)d1;
    r->a[7] += 4u;                                      /* 0x0445E8 rts */
}

/* ROM 0x025676: run the AABB (D2..D5) through the enemy hit loop 0x0256AA and
 * tail into the player hit test 0x025930. */
static void sub_025676(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0002567Au);                       /* 0x025676 jsr $256aa(pc) */
    Gl_0256AA(m, r);
    Gl_025930(m, r);                                    /* 0x02567A bra.w $25930 */
}

/* ROM 0x0307F4: promote the two plane masks at A4+0x3C/0x3E (0x0307F8). */
static void sub_0307F4(const f3mem_t *m, f3regs_t *r, uint32_t a4)
{
    r->a[0] = a4 + 0x3Cu;                               /* 0x0307F4 lea.l $3c(a4),a0 */
    Gl_0307F8(m, r);                                    /* 0x0307F8 .. 0x03087E rts */
}

/* ROM 0x03A8EA: pick the laser-slot anchor (A1) for the nearer of the two
 * player positions. Returns -1 when both players are present (that branch
 * needs the untranslated 0x0B7B6). */
static int sub_03A8EA(const f3mem_t *m, f3regs_t *r, uint32_t a4, uint32_t a5)
{
    uint8_t d4;

    r->d[0] = rd32(m, a4 + 8u);                         /* 0x03A8EA movem.l $8(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 0xCu);
    d4 = rd8(m, a5 - 0x34EEu);                          /* 0x03A8F0 move.b -$34ee(a5),d4 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | d4;
    if (d4 == 0u || (d4 & 2u) == 0u) {                  /* 0x03A8F4 beq / 0x03A8FA beq */
        r->a[1] = a5 - 0x34ECu;                         /* 0x03A92A lea -$34ec(a5),a1 */
    } else if ((d4 & 1u) == 0u) {                       /* 0x03A8FC btst #0 / beq */
        r->a[1] = a5 - 0x33ECu;                         /* 0x03A930 lea -$33ec(a5),a1 */
    } else {
        /* 0x03A902..0x03A928 needs 0x0B7B6 (no capture reaches it yet, not counted) */
        return -1;
    }
    r->a[7] += 4u;                                      /* 0x03A92E / 0x03A934 rts */
    return 0;
}

/* ROM 0x047A70: first weapon sub-handler (0x04482A calls it through A4+0x94):
 * world position A4+0x9C..0xA4 = pos + velocity, one AABB hit test, then queue
 * the 0x32542/0x3257E sprite at 0xC13DA. Returns -1 on the death path (needs
 * the untranslated 0x01F24). */
static int sub_047A70(const f3mem_t *m, f3regs_t *r, uint32_t a4, uint32_t a5)
{
    (void)a5;
    /* 0x047A70 movem.l $8(a4),d0-d2 ; add.l $b4/$b8/$bc ; movem.l d0-d2,$9c(a4) */
    r->d[0] = rd32(m, a4 + 8u) + rd32(m, a4 + 0xB4u);
    r->d[1] = rd32(m, a4 + 0xCu) + rd32(m, a4 + 0xB8u);
    r->d[2] = rd32(m, a4 + 0x10u) + rd32(m, a4 + 0xBCu);
    wr32(m, a4 + 0x9Cu, r->d[0]);
    wr32(m, a4 + 0xA0u, r->d[1]);
    wr32(m, a4 + 0xA4u, r->d[2]);
    if (rd32(m, a4 + 0xA4u) != 0u)                      /* 0x047A88 tst.l $a4(a4) ; bne.w */
        goto L_47B30;
    if ((int16_t)rd16(m, a4 + 0x36u) < 0)               /* 0x047A90 tst.w $36(a4) ; bmi.w */
        goto L_47B30;
    if ((int16_t)rd16(m, a4 + 0x92u) < 0)               /* 0x047A98 tst.w $92(a4) ; bmi.b */
        goto L_47ADA;
    /* 0x047A9E movem.l $9c/$a0 ; d3=d2 ; d5=d4 ; box x+-$1000, y-$2000..+$2000 */
    r->d[2] = rd32(m, a4 + 0x9Cu);
    r->d[4] = rd32(m, a4 + 0xA0u);
    r->d[3] = r->d[2];
    r->d[5] = r->d[4];
    r->d[2] -= 0x1000u;                                 /* 0x047AAA subi.l #$1000,d2 */
    r->d[3] += 0x1000u;                                 /* 0x047AB0 addi.l #$1000,d3 */
    r->d[4] -= 0x2000u;                                 /* 0x047AB6 subi.l #$2000,d4 */
    r->d[5] += 0x2000u;                                 /* 0x047ABC addi.l #$2000,d5 */
    push_long(m, r, 0x00047AC8u);                       /* 0x047AC2 jsr $25676.l */
    sub_025676(m, r);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)r->d[1]; /* 0x047AC8 move.w d1,d0 */
    if ((uint16_t)r->d[1] == 0u)                        /* 0x047ACA beq.b $47b30 */
        goto L_47B30;
    r->d[0] &= 0x00003FFFu;                             /* 0x047ACC andi.w #$3fff */
    wr16(m, a4 + 0x92u,
         (uint16_t)(rd16(m, a4 + 0x92u) - (uint16_t)r->d[0])); /* 0x047AD0 */
    if ((int16_t)rd16(m, a4 + 0x92u) < 0)               /* 0x047AD4 bmi.w $47b7e */
        goto L_47B7E;
    goto L_47B24;                                       /* 0x047AD8 bra.b $47b24 */

L_47ADA:
    /* 0x047ADA same box with y-$800..+$2000 */
    r->d[2] = rd32(m, a4 + 0x9Cu);
    r->d[4] = rd32(m, a4 + 0xA0u);
    r->d[3] = r->d[2];
    r->d[5] = r->d[4];
    r->d[2] -= 0x1000u;                                 /* 0x047AE6 */
    r->d[3] += 0x1000u;                                 /* 0x047AEC */
    r->d[4] -= 0x800u;                                  /* 0x047AF2 */
    r->d[5] += 0x2000u;                                 /* 0x047AF8 */
    push_long(m, r, 0x00047B04u);                       /* 0x047AFE jsr $25676.l */
    sub_025676(m, r);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)r->d[1]; /* 0x047B04 move.w d1,d0 */
    if ((uint16_t)r->d[1] == 0u)                        /* 0x047B06 beq.b $47b30 */
        goto L_47B30;
    r->d[0] &= 0x00003FFFu;                             /* 0x047B08 */
    wr16(m, a4 + 0x36u,
         (uint16_t)(rd16(m, a4 + 0x36u) - (uint16_t)r->d[0])); /* 0x047B0C */
    if ((int16_t)rd16(m, a4 + 0x36u) < 0)               /* 0x047B10 bpl.b $47b18 */
        wr16(m, a4 + 0x36u, 0u);                        /* 0x047B12 */
    if ((int16_t)rd16(m, a4 + 0x3Au) < 0)               /* 0x047B18 tst.w $3a ; bpl */
        wr16(m, a4 + 0x3Au, 1u);                        /* 0x047B1E */

L_47B24:
    if ((int16_t)rd16(m, a4 + 0x98u) < 0)               /* 0x047B24 tst.w $98 ; bpl */
        wr16(m, a4 + 0x98u, 1u);                        /* 0x047B2A */

L_47B30:
    r->d[3] = 0x0000002Au;                              /* 0x047B30 moveq #$2a,d3 */
    if (rd32(m, a4 + 0xA4u) != 0u)                      /* 0x047B32 tst.l ; beq */
        r->d[3] = 0x00000030u;                          /* 0x047B38 moveq #$30,d3 */
    r->a[0] = 0x000C13DAu;                              /* 0x047B3A lea.l $c13da.l,a0 */
    if ((int16_t)rd16(m, a4 + 0x92u) >= 0) {            /* 0x047B40 tst.w $92 ; bmi */
        r->d[5] = 0u;                                   /* 0x047B46 moveq #$0,d5 */
        if ((int16_t)rd16(m, a4 + 0x98u) >= 0) {        /* 0x047B48 tst.w $98 ; bmi */
            wr16(m, a4 + 0x98u, (uint16_t)(rd16(m, a4 + 0x98u) - 1u)); /* 0x047B4E */
            if ((int16_t)rd16(m, a4 + 0x98u) >= 0)      /* 0x047B52 bmi.b */
                r->d[3] = 0x00000002u;                  /* 0x047B54 moveq #$2,d3 */
        }
    } else {
        r->d[5] = 0x00000001u;                          /* 0x047B58 moveq #$1,d5 */
        if ((int16_t)rd16(m, a4 + 0x3Au) == 0)          /* 0x047B5A tst.w $3a ; bne */
            r->d[3] = 0x00000002u;                      /* 0x047B60 moveq #$2,d3 */
    }
    /* 0x047B62 movem.l $9c(a4),d0-d1 ; addi.l #$2000,d0 ; move.l $a4(a4),d2 */
    r->d[0] = rd32(m, a4 + 0x9Cu) + 0x2000u;
    r->d[1] = rd32(m, a4 + 0xA0u);
    r->d[2] = rd32(m, a4 + 0xA4u);
    if (r->d[2] == 0u)                                  /* 0x047B72 beq.l $2db44 */
        Gl_02DB44(m, r);
    else
        Gl_029BD8(m, r);                                /* 0x047B78 jmp $29bd8.l */
    return 0;

L_47B7E:
    /* 0x047B7E..0x047BC0 death path: needs the untranslated 0x01F24
     * (no capture reaches it yet, not counted). */
    return -1;
}

/* ROM 0x047C96: second weapon sub-handler (0x044830 calls it through A4+0xC4),
 * same shape as 0x47A70 with the A4+0xCC/0xD4 fields and sprite base 0xC13E6. */
static int sub_047C96(const f3mem_t *m, f3regs_t *r, uint32_t a4, uint32_t a5)
{
    (void)a5;
    /* 0x047C96 movem.l $8(a4),d0-d2 ; add.l $e4/$e8/$ec ; movem.l d0-d2,$cc(a4) */
    r->d[0] = rd32(m, a4 + 8u) + rd32(m, a4 + 0xE4u);
    r->d[1] = rd32(m, a4 + 0xCu) + rd32(m, a4 + 0xE8u);
    r->d[2] = rd32(m, a4 + 0x10u) + rd32(m, a4 + 0xECu);
    wr32(m, a4 + 0xCCu, r->d[0]);
    wr32(m, a4 + 0xD0u, r->d[1]);
    wr32(m, a4 + 0xD4u, r->d[2]);
    if (rd32(m, a4 + 0xD4u) != 0u)                      /* 0x047CAE tst.l $d4(a4) ; bne.w */
        goto L_47D56;
    if ((int16_t)rd16(m, a4 + 0x36u) < 0)               /* 0x047CB6 tst.w $36(a4) ; bmi.w */
        goto L_47D56;
    if ((int16_t)rd16(m, a4 + 0xC2u) < 0)               /* 0x047CBE tst.w $c2(a4) ; bmi.b */
        goto L_47D00;
    r->d[2] = rd32(m, a4 + 0xCCu);                      /* 0x047CC4 */
    r->d[4] = rd32(m, a4 + 0xD0u);
    r->d[3] = r->d[2];
    r->d[5] = r->d[4];
    r->d[2] -= 0x1000u;                                 /* 0x047CD0 */
    r->d[3] += 0x1000u;                                 /* 0x047CD6 */
    r->d[4] -= 0x2000u;                                 /* 0x047CDC */
    r->d[5] += 0x2000u;                                 /* 0x047CE2 */
    push_long(m, r, 0x00047CEEu);                       /* 0x047CE8 jsr $25676.l */
    sub_025676(m, r);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)r->d[1]; /* 0x047CEE move.w d1,d0 */
    if ((uint16_t)r->d[1] == 0u)                        /* 0x047CF0 beq.b $47d56 */
        goto L_47D56;
    r->d[0] &= 0x00003FFFu;                             /* 0x047CF2 */
    wr16(m, a4 + 0xC2u,
         (uint16_t)(rd16(m, a4 + 0xC2u) - (uint16_t)r->d[0])); /* 0x047CF6 */
    if ((int16_t)rd16(m, a4 + 0xC2u) < 0)               /* 0x047CFA bmi.w $47da4 */
        goto L_47DA4;
    goto L_47D4A;                                       /* 0x047CFE bra.b $47d4a */

L_47D00:
    r->d[2] = rd32(m, a4 + 0xCCu);                      /* 0x047D00 */
    r->d[4] = rd32(m, a4 + 0xD0u);
    r->d[3] = r->d[2];
    r->d[5] = r->d[4];
    r->d[2] -= 0x1000u;                                 /* 0x047D0C */
    r->d[3] += 0x1000u;                                 /* 0x047D12 */
    r->d[4] -= 0x800u;                                  /* 0x047D18 */
    r->d[5] += 0x2000u;                                 /* 0x047D1E */
    push_long(m, r, 0x00047D2Au);                       /* 0x047D24 jsr $25676.l */
    sub_025676(m, r);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)r->d[1]; /* 0x047D2A move.w d1,d0 */
    if ((uint16_t)r->d[1] == 0u)                        /* 0x047D2C beq.b $47d56 */
        goto L_47D56;
    r->d[0] &= 0x00003FFFu;                             /* 0x047D2E */
    wr16(m, a4 + 0x36u,
         (uint16_t)(rd16(m, a4 + 0x36u) - (uint16_t)r->d[0])); /* 0x047D32 */
    if ((int16_t)rd16(m, a4 + 0x36u) < 0)               /* 0x047D36 bpl.b $47d3e */
        wr16(m, a4 + 0x36u, 0u);                        /* 0x047D38 */
    if ((int16_t)rd16(m, a4 + 0x3Au) < 0)               /* 0x047D3E tst.w $3a ; bpl */
        wr16(m, a4 + 0x3Au, 1u);                        /* 0x047D44 */

L_47D4A:
    if ((int16_t)rd16(m, a4 + 0xC8u) < 0)               /* 0x047D4A tst.w $c8 ; bpl */
        wr16(m, a4 + 0xC8u, 1u);                        /* 0x047D50 */

L_47D56:
    r->d[3] = 0x0000002Au;                              /* 0x047D56 moveq #$2a,d3 */
    if (rd32(m, a4 + 0xD4u) != 0u)                      /* 0x047D58 tst.l ; beq */
        r->d[3] = 0x00000030u;                          /* 0x047D5E moveq #$30,d3 */
    r->a[0] = 0x000C13E6u;                              /* 0x047D60 lea.l $c13e6.l,a0 */
    if ((int16_t)rd16(m, a4 + 0xC2u) >= 0) {            /* 0x047D66 tst.w $c2 ; bmi */
        r->d[5] = 0u;                                   /* 0x047D6C moveq #$0,d5 */
        if ((int16_t)rd16(m, a4 + 0xC8u) >= 0) {        /* 0x047D6E tst.w $c8 ; bmi */
            wr16(m, a4 + 0xC8u, (uint16_t)(rd16(m, a4 + 0xC8u) - 1u)); /* 0x047D74 */
            if ((int16_t)rd16(m, a4 + 0xC8u) >= 0)      /* 0x047D78 bmi.b */
                r->d[3] = 0x00000002u;                  /* 0x047D7A moveq #$2,d3 */
        }
    } else {
        r->d[5] = 0x00000001u;                          /* 0x047D7E moveq #$1,d5 */
        if ((int16_t)rd16(m, a4 + 0x3Au) == 0)          /* 0x047D80 tst.w $3a ; bne */
            r->d[3] = 0x00000002u;                      /* 0x047D86 moveq #$2,d3 */
    }
    /* 0x047D88 movem.l $cc(a4),d0-d1 ; subi.l #$2000,d0 ; move.l $d4(a4),d2 */
    r->d[0] = rd32(m, a4 + 0xCCu) - 0x2000u;
    r->d[1] = rd32(m, a4 + 0xD0u);
    r->d[2] = rd32(m, a4 + 0xD4u);
    if (r->d[2] == 0u)                                  /* 0x047D98 beq.l $2db44 */
        Gl_02DB44(m, r);
    else
        Gl_029BD8(m, r);                                /* 0x047D9E jmp $29bd8.l */
    return 0;

L_47DA4:
    /* 0x047DA4..0x047DE6 death path: needs the untranslated 0x01F24
     * (no capture reaches it yet, not counted). */
    return -1;
}

/* ROM 0x04508C / 0x0450A2: third sub-handler (0x04483E calls it through
 * A4+0x2C8): step the 3-word script at 0x452AC for the object, then draw the
 * A4+0x2CC+1 sized laser beam as four 0x02DB04 sprite runs (80 records). */
static int sub_04508C(const f3mem_t *m, f3regs_t *r, uint32_t a4, uint32_t a5)
{
    uint16_t w;

    (void)a5;
    if (rd8(m, a4 + 0x6Du) == 0u) {                     /* 0x04508C tst.b $6d(a4) ; bne */
        wr32(m, a4 + 0x2C8u, 0x000450A2u);              /* 0x045092 move.l #$450a2,$2c8(a4) */
        wr16(m, a4 + 0x2C2u, 0u);                       /* 0x04509A clr.w $2c2(a4) */
        wr16(m, a4 + 0x2C4u, 0u);                       /* 0x04509E clr.w $2c4(a4) */
        r->a[0] = 0x000452ACu;                          /* 0x0450A2 lea.l $452ac(pc),a0 */
        push_long(m, r, 0x000450AAu);                   /* 0x0450A6 jsr $452f6(pc) */
        Gl_0452F6(m, r);
        if (r->d[0] != 0u) {                            /* 0x0450AA beq.b $450be */
            push_word(m, r, 0x004Eu);                   /* 0x0450AC move.w #$4e,-(a7) */
            push_long(m, r, 0x000450B6u);               /* 0x0450B0 jsr $b57d2.l */
            Gl_0B57D2(m, r);
            r->a[7] += 2u;                              /* 0x0450B6 addq.l #$2,a7 */
            wr16(m, a4 + 0x2C0u, 0u);                   /* 0x0450B8 clr.w $2c0(a4) */
            r->a[7] += 4u;                              /* 0x0450BC rts */
            return 0;
        }
    }

    /* 0x0450BE lea.l $c14a8.l,a0 ; 0x0450C4 moveq #$32,d3
     * 0x0450C6 move.w $2ce(a4),d4 ; 0x0450CA move.w $2c6(a4),d5 */
    r->a[0] = 0x000C14A8u;
    r->d[3] = 0x00000032u;
    r->d[4] = (r->d[4] & 0xFFFF0000u) | rd16(m, a4 + 0x2CEu);
    r->d[5] = (r->d[5] & 0xFFFF0000u) | rd16(m, a4 + 0x2C6u);

    /* run 1: 0x0450CE..0x0450F6, x = A4+8 - $1300 */
    r->d[6] = 0x00000000u;                              /* 0x0450CE moveq #$0,d6 */
    r->d[6] = (r->d[6] & 0xFFFF0000u) | rd16(m, a4 + 0x2CCu); /* 0x0450D0 */
    for (;;) {
        r->d[0] = rd32(m, a4 + 8u) - 0x1300u;           /* 0x0450D4 / 0x0450D8 */
        r->d[1] = r->d[6];                              /* 0x0450DE move.l d6,d1 */
        r->d[1] = (r->d[1] & 0xFFFF0000u)
                | (uint16_t)(0u - (uint16_t)r->d[1]);    /* 0x0450E0 neg.w d1 */
        r->d[1] = (r->d[1] << 16) | (r->d[1] >> 16);    /* 0x0450E2 swap d1 */
        r->d[1] = (uint32_t)((int32_t)r->d[1] >> 4);    /* 0x0450E4 asr.l #$4,d1 */
        r->d[1] -= 0x4800u;                             /* 0x0450E6 subi.l #$4800,d1 */
        r->d[1] += rd32(m, a4 + 0xCu);                  /* 0x0450EC add.l $c(a4),d1 */
        push_long(m, r, 0x000450F6u);                   /* 0x0450F0 jsr $2db04.l */
        Gl_02DB04(m, r);
        w = (uint16_t)((uint16_t)r->d[6] - 1u);         /* 0x0450F6 dbra d6,$450d4 */
        r->d[6] = (r->d[6] & 0xFFFF0000u) | w;
        if (w == 0xFFFFu)
            break;
    }

    /* run 2: 0x0450FA..0x045120, x = A4+8 + $1400, same script */
    r->d[6] = (r->d[6] & 0xFFFF0000u) | rd16(m, a4 + 0x2CCu); /* 0x0450FA */
    for (;;) {
        r->d[0] = rd32(m, a4 + 8u) + 0x1400u;           /* 0x0450FE / 0x045102 */
        r->d[1] = r->d[6];                              /* 0x045108 */
        r->d[1] = (r->d[1] & 0xFFFF0000u)
                | (uint16_t)(0u - (uint16_t)r->d[1]);    /* 0x04510A */
        r->d[1] = (r->d[1] << 16) | (r->d[1] >> 16);    /* 0x04510C */
        r->d[1] = (uint32_t)((int32_t)r->d[1] >> 4);    /* 0x04510E */
        r->d[1] -= 0x4800u;                             /* 0x045110 */
        r->d[1] += rd32(m, a4 + 0xCu);                  /* 0x045116 */
        push_long(m, r, 0x00045120u);                   /* 0x04511A jsr $2db04.l */
        Gl_02DB04(m, r);
        w = (uint16_t)((uint16_t)r->d[6] - 1u);         /* 0x045120 dbra */
        r->d[6] = (r->d[6] & 0xFFFF0000u) | w;
        if (w == 0xFFFFu)
            break;
    }

    /* run 3: 0x045124..0x045150, script 0xC14BE, x = A4+8 - $900 */
    r->a[0] = 0x000C14BEu;                              /* 0x045124 lea.l $c14be.l,a0 */
    r->d[6] = (r->d[6] & 0xFFFF0000u) | rd16(m, a4 + 0x2CCu); /* 0x04512A */
    for (;;) {
        r->d[0] = rd32(m, a4 + 8u) - 0x900u;            /* 0x04512E / 0x045132 */
        r->d[1] = r->d[6];                              /* 0x045138 */
        r->d[1] = (r->d[1] & 0xFFFF0000u)
                | (uint16_t)(0u - (uint16_t)r->d[1]);    /* 0x04513A */
        r->d[1] = (r->d[1] << 16) | (r->d[1] >> 16);    /* 0x04513C */
        r->d[1] = (uint32_t)((int32_t)r->d[1] >> 4);    /* 0x04513E */
        r->d[1] -= 0x4800u;                             /* 0x045140 */
        r->d[1] += rd32(m, a4 + 0xCu);                  /* 0x045146 */
        push_long(m, r, 0x00045150u);                   /* 0x04514A jsr $2db04.l */
        Gl_02DB04(m, r);
        w = (uint16_t)((uint16_t)r->d[6] - 1u);         /* 0x045150 dbra */
        r->d[6] = (r->d[6] & 0xFFFF0000u) | w;
        if (w == 0xFFFFu)
            break;
    }

    /* run 4: 0x045154..0x04517A, same script, x = A4+8 + $A00 */
    r->d[6] = (r->d[6] & 0xFFFF0000u) | rd16(m, a4 + 0x2CCu); /* 0x045154 */
    for (;;) {
        r->d[0] = rd32(m, a4 + 8u) + 0xA00u;            /* 0x045158 / 0x04515C */
        r->d[1] = r->d[6];                              /* 0x045162 */
        r->d[1] = (r->d[1] & 0xFFFF0000u)
                | (uint16_t)(0u - (uint16_t)r->d[1]);    /* 0x045164 */
        r->d[1] = (r->d[1] << 16) | (r->d[1] >> 16);    /* 0x045166 */
        r->d[1] = (uint32_t)((int32_t)r->d[1] >> 4);    /* 0x045168 */
        r->d[1] -= 0x4800u;                             /* 0x04516A */
        r->d[1] += rd32(m, a4 + 0xCu);                  /* 0x045170 */
        push_long(m, r, 0x0004517Au);                   /* 0x045174 jsr $2db04.l */
        Gl_02DB04(m, r);
        w = (uint16_t)((uint16_t)r->d[6] - 1u);         /* 0x04517A dbra */
        r->d[6] = (r->d[6] & 0xFFFF0000u) | w;
        if (w == 0xFFFFu)
            break;
    }

    if (rd8(m, a4 + 0x6Du) != 0u) {                     /* 0x04517E tst.b $6d ; bne $45186 */
        /* 0x045186.. (no capture reaches it yet, not counted) */
        return -1;
    }
    r->a[7] += 4u;                                      /* 0x045184 rts */
    return 0;
}

int Gl_04418A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t t;
    uint16_t w;
    int32_t  d;

    /* 0x04418A move.l #$44580,$7c(a4) */
    wr32(m, a4 + 0x7Cu, 0x00044580u);

    /* 0x044192 move.l ([$74,a4],d0.w,$8),d0 */
    t = rd32(m, a4 + 0x74u);
    r->d[0] = rd32(m, t + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0] + 8u);

    /* 0x04419A sub.l $8(a4),d0 ; 0x04419E bpl.b ; 0x0441A0 neg.l d0 */
    d = (int32_t)(r->d[0] - rd32(m, a4 + 8u));
    if (d < 0)
        d = -d;
    r->d[0] = (uint32_t)d;

    /* 0x0441A2 cmpi.l #$a00,d0 ; 0x0441A8 bgt.w $4420c */
    if (d <= 0xA00) {
        /* 0x0441AC..0x044206 (no capture reaches it yet, not counted):
         * 0x49E5C / 0x49E78 / 0x424AE are not translated. */
        wr32(m, a4 + 4u, 0x000441D2u);                  /* 0x0441AC move.l #$441d2,$4(a4) */
        wr8(m, a4 + 0x6Du, 0u);                         /* 0x0441B4 sf.b $6d(a4)         */
        w = (uint16_t)rd16(m, a5 - 0x5CF0u);            /* 0x0441B8..0x0441C0 */
        w = (uint16_t)(0u - (uint16_t)(w >> 1));
        w = (uint16_t)(w + 0x20u);
        wr16(m, a4 + 0x62u, w);                         /* 0x0441C4 move.w d0,$62(a4)    */
        return -1;                                      /* 0x0441CC jsr $49e5c ..       */
    }

    /* 0x04420C move.l #$44228,$4(a4) */
    wr32(m, a4 + 4u, 0x00044228u);
    /* 0x044214 sf.b $6d(a4) */
    wr8(m, a4 + 0x6Du, 0u);
    /* 0x044218 move.w -$5cf0(a5),d0 ; lsr.w #1 ; neg.w ; addi.w #$30 */
    w = (uint16_t)rd16(m, a5 - 0x5CF0u);
    w = (uint16_t)(w >> 1);
    w = (uint16_t)(0u - w);
    w = (uint16_t)(w + 0x30u);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
    wr16(m, a4 + 0x62u, w);                             /* 0x044224 move.w d0,$62(a4) */

    /* ---- falls into 0x044228 ---- */
    /* 0x044228 subq.w #1,$62(a4) ; 0x04422C bmi.w $43cc2 */
    w = (uint16_t)(rd16(m, a4 + 0x62u) - 1u);
    wr16(m, a4 + 0x62u, w);
    if ((int16_t)w < 0)
        return -1;                                      /* 0x43CC2 is in another routine */
    /* 0x044230 cmpi.w #$ff90,$24(a4) ; ble.w $43cc2 */
    if ((int16_t)rd16(m, a4 + 0x24u) <= (int16_t)0xFF90)
        return -1;
    /* 0x04423A cmpi.w #$70,$24(a4) ; bge.w $43cc2 */
    if ((int16_t)rd16(m, a4 + 0x24u) >= (int16_t)0x70)
        return -1;
    /* 0x044244 bra.w $44304 */

    /* 0x044304 addq.w #1,$68(a4) */
    wr16(m, a4 + 0x68u, (uint16_t)(rd16(m, a4 + 0x68u) + 1u));
    /* 0x044308 jsr $444de(pc) */
    push_long(m, r, 0x0004430Cu);
    Gl_0444DE(m, r);
    /* 0x04430C andi.w #$c0,d0 */
    r->d[0] &= 0x000000C0u;
    if (r->d[0] != 0u) {                                /* 0x044310 beq.w $444d4 */
        /* 0x044314 lsr.w #$6,d0 ; 0x044316 lea.l $44326(pc),a0 ; 0x04431A subq.w #1,d0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0] >> 6);
        r->a[0] = 0x00044326u;
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0] - 1u);
        /* 0x04431C move.l (a0,d0.w*4),$4(a4) */
        wr32(m, a4 + 4u,
             rd32(m, 0x00044326u + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0] * 4u));
        /* 0x044322 bra.w $444d4 */
    }

    /* ---- 0x0444D4 jsr ([$7c,a4]) ---- */
    t = rd32(m, a4 + 0x7Cu);
    push_long(m, r, 0x000444DAu);
    if (t != 0x00044580u)                               /* only 0x44580 is possible here */
        return -1;
    sub_044580(m, r, a4);
    /* 0x0444DA bra.w $445ea */

    /* ---- 0x0445EA shared body ---- */
    if (rd32(m, a4 + 0x10u) != 0u)                      /* 0x0445EA tst.l $10(a4) ; bne.w */
        goto L_446A8;
    if ((int16_t)rd16(m, a4 + 0x36u) < 0)               /* 0x0445F2 tst.w $36(a4) ; bmi.w */
        goto L_446A8;
    /* 0x0445FA jsr $25632.l */
    push_long(m, r, 0x00044600u);
    Gl_025632(m, r);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)r->d[1]; /* 0x044600 move.w d1,d0 */
    if ((uint16_t)r->d[1] != 0u) {                      /* 0x044602 beq.b $4461c */
        r->d[0] &= 0x00003FFFu;                         /* 0x044604 andi.w #$3fff,d0 */
        wr16(m, a4 + 0x36u,
             (uint16_t)(rd16(m, a4 + 0x36u) - (uint16_t)r->d[0])); /* 0x044608 sub.w d0,$36(a4) */
        if ((int16_t)rd16(m, a4 + 0x36u) < 0)           /* 0x04460C bmi.w $4487e */
            goto L_4487E;
        if ((int16_t)rd16(m, a4 + 0x3Au) < 0)           /* 0x044610 tst.w $3a(a4) ; bpl */
            wr16(m, a4 + 0x3Au, 1u);                    /* 0x044616 move.w #1,$3a(a4) */
    }

    /* 0x04461C move.l $8(a4),d2 ; 0x044620 move.l $c(a4),d4 */
    r->d[2] = rd32(m, a4 + 8u);
    r->d[4] = rd32(m, a4 + 0xCu);
    r->d[3] = r->d[2];                                  /* 0x044624 move.l d2,d3 */
    r->d[5] = r->d[4];                                  /* 0x044626 move.l d4,d5 */
    r->d[2] -= 0x1800u;                                 /* 0x044628 subi.l */
    r->d[3] -= 0x800u;                                  /* 0x04462E */
    r->d[4] -= 0x4800u;                                 /* 0x044634 */
    r->d[5] -= 0x2000u;                                 /* 0x04463A */
    /* 0x044640 jsr $25676.l */
    push_long(m, r, 0x00044646u);
    sub_025676(m, r);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)r->d[1]; /* 0x044646 move.w d1,d0 */
    if ((uint16_t)r->d[1] != 0u) {                      /* 0x044648 beq.b $44662 */
        r->d[0] &= 0x00003FFFu;                         /* 0x04464A */
        wr16(m, a4 + 0x36u,
             (uint16_t)(rd16(m, a4 + 0x36u) - (uint16_t)r->d[0])); /* 0x04464E */
        if ((int16_t)rd16(m, a4 + 0x36u) < 0)           /* 0x044652 bmi.w $4487e */
            goto L_4487E;
        if ((int16_t)rd16(m, a4 + 0x3Au) < 0)           /* 0x044656 */
            wr16(m, a4 + 0x3Au, 1u);                    /* 0x04465C */
    }

    /* 0x044662 move.l $8(a4),d2 ; 0x044666 move.l $c(a4),d4 */
    r->d[2] = rd32(m, a4 + 8u);
    r->d[4] = rd32(m, a4 + 0xCu);
    r->d[3] = r->d[2];                                  /* 0x04466A */
    r->d[5] = r->d[4];                                  /* 0x04466C */
    r->d[2] += 0x800u;                                  /* 0x04466E addi.l */
    r->d[3] += 0x1800u;                                 /* 0x044674 */
    r->d[4] -= 0x4800u;                                 /* 0x04467A */
    r->d[5] -= 0x2000u;                                 /* 0x044680 */
    /* 0x044686 jsr $25676.l */
    push_long(m, r, 0x0004468Cu);
    sub_025676(m, r);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)r->d[1]; /* 0x04468C move.w d1,d0 */
    if ((uint16_t)r->d[1] != 0u) {                      /* 0x04468E beq.b $446a8 */
        r->d[0] &= 0x00003FFFu;                         /* 0x044690 */
        wr16(m, a4 + 0x36u,
             (uint16_t)(rd16(m, a4 + 0x36u) - (uint16_t)r->d[0])); /* 0x044694 */
        if ((int16_t)rd16(m, a4 + 0x36u) < 0)           /* 0x044698 bmi.w $4487e */
            goto L_4487E;
        if ((int16_t)rd16(m, a4 + 0x3Au) < 0)           /* 0x04469C */
            wr16(m, a4 + 0x3Au, 1u);                    /* 0x0446A2 */
    }

L_446A8:
    /* 0x0446A8 jsr $307f4.l (0x0307F4 lea.l $3c(a4),a0 + 0x0307F8) */
    push_long(m, r, 0x000446AEu);
    sub_0307F4(m, r, a4);
    if ((uint16_t)r->d[1] == 0u)                        /* 0x0446AE beq.b $446e4 (Z of tst.w d1) */
        goto L_446E4;
    if (rd8(m, a4 + 0x6Fu) != 0u)                       /* 0x0446B0 tst.b $6f(a4) ; bne */
        goto L_446D8;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)r->d[1]; /* 0x0446B8 move.w d1,d0 */
    r->d[0] &= 0x00003FFFu;                             /* 0x0446BA andi.w #$3fff */
    if (rd32(m, a4 + 0x10u) == 0u)                      /* 0x0446BE tst.l $10(a4) ; bne */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0] >> 2); /* 0x0446C4 */
    wr16(m, a4 + 0x36u,
         (uint16_t)(rd16(m, a4 + 0x36u) - (uint16_t)r->d[0])); /* 0x0446C6 sub.w d0,$36(a4) */
    if ((int16_t)rd16(m, a4 + 0x36u) < (int16_t)0x7BB)  /* 0x0446CA cmpi.w #$7bb ; bge */
        wr16(m, a4 + 0x36u, 0x7BBu);                    /* 0x0446D2 move.w #$7bb,$36(a4) */

L_446D8:
    if ((int16_t)rd16(m, a4 + 0x3Au) >= 0)              /* 0x0446D8 tst.w $3a(a4) ; bpl */
        goto L_446E4;
    wr16(m, a4 + 0x3Au, 1u);                            /* 0x0446DE move.w #1,$3a(a4) */

L_446E4:
    /* 0x0446E4 jsr $3a8ea.l */
    push_long(m, r, 0x000446EAu);
    if (sub_03A8EA(m, r, a4, a5) < 0)
        return -1;
    wr32(m, a4 + 0x74u, r->a[1]);                       /* 0x0446EA move.l a1,$74(a4) */
    wr16(m, a4 + 0x60u, (uint16_t)(rd16(m, a4 + 0x60u) + 1u)); /* 0x0446EE addq.w #1,$60(a4) */
    r->d[3] = 0x0000002Au;                              /* 0x0446F2 moveq #$2a,d3 */
    if (rd32(m, a4 + 0x10u) != 0u)                      /* 0x0446F4 tst.l $10(a4) ; beq */
        r->d[3] = 0x00000030u;                          /* 0x0446FA moveq #$30,d3 */
    if ((int16_t)rd16(m, a4 + 0x3Au) >= 0) {            /* 0x0446FC tst.w $3a(a4) ; bmi */
        wr16(m, a4 + 0x3Au, (uint16_t)(rd16(m, a4 + 0x3Au) - 1u)); /* 0x044702 subq.w #1 */
        if ((int16_t)rd16(m, a4 + 0x3Au) >= 0)          /* 0x044706 bmi.b $4470a */
            r->d[3] = 0x00000002u;                      /* 0x044708 moveq #$2,d3 */
    }
    if (rd32(m, a4 + 0x10u) != 0u) {                    /* 0x04470A tst.l $10(a4) ; beq $4474c */
        /* 0x044710..0x044748 (no capture reaches it yet, not counted) */
        r->d[5] = 0u;                                   /* 0x044710 clr.w d5 */
        if ((int16_t)rd16(m, a4 + 0x36u) < 0)           /* 0x044712 */
            r->d[5] = 1u;
        r->d[0] = rd32(m, a4 + 8u);                     /* 0x04471A movem.l $8(a4),d0-d2 */
        r->d[1] = rd32(m, a4 + 0xCu);
        r->d[2] = rd32(m, a4 + 0x10u);
        r->a[0] = 0x000C13B6u;                          /* 0x044720 lea.l $c13b6.l,a0 */
        push_long(m, r, 0x0004472Cu);
        Gl_029BD8(m, r);
        r->d[5] = 0u;                                   /* 0x04472C */
        if ((int16_t)rd16(m, a4 + 0x36u) < 0)
            r->d[5] = 1u;
        r->d[0] = rd32(m, a4 + 8u);                     /* 0x044736 */
        r->d[1] = rd32(m, a4 + 0xCu);
        r->d[2] = rd32(m, a4 + 0x10u);
        r->a[0] = 0x000C13C2u;                          /* 0x04473C */
        push_long(m, r, 0x00044748u);
        Gl_029BD8(m, r);
        goto L_447B6;                                   /* 0x044748 bra.w $447b6 */
    }
    if (rd8(m, a4 + 0x6Du) != 0u) {                     /* 0x04474C tst.b $6d(a4) ; beq $4477e */
        /* 0x044752..0x044778 (no capture reaches it yet, not counted) */
        if ((rd8(m, a4 + 0x61u) & 2u) != 0u) {          /* 0x044752 btst.b #1,$61(a4) */
            r->d[0] = rd32(m, a4 + 8u);                 /* 0x04475A movem.l $8(a4),d0-d1 */
            r->d[1] = rd32(m, a4 + 0xCu);
            r->a[0] = 0x000C13CEu;                      /* 0x044760 lea.l $c13ce.l,a0 */
            push_long(m, r, 0x0004476Cu);
            Gl_02D904(m, r);
            r->d[0] = rd32(m, a4 + 8u);                 /* 0x04476C */
            r->d[1] = rd32(m, a4 + 0xCu);
            r->a[0] = 0x000C13D4u;                      /* 0x044772 */
            push_long(m, r, 0x0004477Eu);
            Gl_02D904(m, r);
        }
    }

    r->d[5] &= 0xFFFF0000u;                             /* 0x04477E clr.w d5 */
    if ((int16_t)rd16(m, a4 + 0x36u) < 0)               /* 0x044780 tst.w $36(a4) ; bpl */
        r->d[5] = (r->d[5] & 0xFFFF0000u) | 1u;         /* 0x044786 moveq #$1,d5 */
    r->d[0] = rd32(m, a4 + 8u);                         /* 0x044788 movem.l $8(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 0xCu);
    r->a[0] = 0x000C13B6u;                              /* 0x04478E lea.l $c13b6.l,a0 */
    push_long(m, r, 0x0004479Au);
    Gl_02DB44(m, r);
    r->d[5] &= 0xFFFF0000u;                             /* 0x04479A clr.w d5 */
    if ((int16_t)rd16(m, a4 + 0x36u) < 0)               /* 0x04479C */
        r->d[5] = (r->d[5] & 0xFFFF0000u) | 1u;         /* 0x0447A2 */
    r->d[0] = rd32(m, a4 + 8u);                         /* 0x0447A4 movem.l $8(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 0xCu);
    r->a[0] = 0x000C13C2u;                              /* 0x0447AA */
    push_long(m, r, 0x000447B6u);
    Gl_02DB44(m, r);

L_447B6:
    /* 0x0447B6 movem.w d0-d1,$24(a4) */
    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);
    /* 0x0447BC move.w d4,$44(a4) */
    wr16(m, a4 + 0x44u, (uint16_t)r->d[4]);
    if ((int16_t)rd16(m, a4 + 0x36u) >= 0) {            /* 0x0447C0 tst.w $36(a4) ; bmi $447e2 */
        if (rd32(m, a4 + 0x10u) == 0u) {                /* 0x0447C6 tst.l $10(a4) ; bne */
            /* 0x0447CC jsr $30738.l */
            push_long(m, r, 0x000447D2u);
            Gl_030738(m, r);
        } else {
            /* 0x0447D4..0x0447DC (no capture reaches it yet, not counted) */
            r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, a4 + 0x44u);
            r->d[2] = (r->d[2] & 0xFFFF0000u) | 6u;
            push_long(m, r, 0x000447E2u);
            Gl_03058A(m, r);
        }
    }

    /* 0x0447E2..0x044824: the ten optional sub-handler slots are idle in
     * every captured call (no capture reaches them yet, not counted). */
    if (rd16(m, a4 + 0x0F0u) != 0u)
        return -1;                                      /* 0x0447E2 jsr ([$f4,a4])  */
    if (rd16(m, a4 + 0x138u) != 0u)
        return -1;                                      /* 0x0447EE jsr ([$13c,a4]) */
    if (rd16(m, a4 + 0x180u) != 0u)
        return -1;                                      /* 0x0447FA jsr ([$184,a4]) */
    if (rd16(m, a4 + 0x1B0u) != 0u)
        return -1;                                      /* 0x044806 jsr ([$1b4,a4]) */
    if (rd16(m, a4 + 0x1E0u) != 0u)
        return -1;                                      /* 0x044812 jsr ([$1e4,a4]) */
    if (rd16(m, a4 + 0x210u) != 0u)
        return -1;                                      /* 0x04481E jsr ([$214,a4]) */

    /* 0x04482A jsr ([$94,a4]) */
    t = rd32(m, a4 + 0x94u);
    push_long(m, r, 0x00044830u);
    if (t == 0x00047A70u) {
        if (sub_047A70(m, r, a4, a5) < 0)
            return -1;
    } else {
        return -1;
    }
    /* 0x044830 jsr ([$c4,a4]) */
    t = rd32(m, a4 + 0xC4u);
    push_long(m, r, 0x00044836u);
    if (t == 0x00047C96u) {
        if (sub_047C96(m, r, a4, a5) < 0)
            return -1;
    } else {
        return -1;
    }

    if (rd16(m, a4 + 0x2C0u) != 0u) {                   /* 0x044836 tst.w $2c0(a4) ; beq */
        t = rd32(m, a4 + 0x2C8u);                       /* 0x04483E jsr ([$2c8,a4]) */
        push_long(m, r, 0x00044844u);
        if (t == 0x0004508Cu || t == 0x000450A2u) {
            if (sub_04508C(m, r, a4, a5) < 0)
                return -1;
        } else {
            return -1;
        }
    }
    if (rd16(m, a4 + 0x240u) != 0u)
        return -1;                                      /* 0x044844 jsr ([$248,a4]) */
    if (rd16(m, a4 + 0x260u) != 0u)
        return -1;                                      /* 0x044852 jsr ([$268,a4]) */
    if (rd16(m, a4 + 0x280u) != 0u)
        return -1;                                      /* 0x044860 jsr ([$288,a4]) */
    if (rd16(m, a4 + 0x2A0u) != 0u)
        return -1;                                      /* 0x04486E jsr ([$2a8,a4]) */

    r->a[7] += 4u;                                      /* 0x04487C rts */
    return 0;

L_4487E:
    /* 0x04487E..0x044960: hp ran out; this path starts with the untranslated
     * 0x01F24 (no capture reaches it yet, not counted). */
    return -1;
}
