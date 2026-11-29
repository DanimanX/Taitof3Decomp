/* ROM 0x16F018: re-arm the stage "script 0x2A" spawn: clear the word at
 * A5+0x4E04, stage a zero origin (A5-0x60C6 / A5-0x60C4) and the object id
 * 0x2A (A5-0x60C2), then run the spawner 0x003E90.
 *
 *   16F018  clr.w $4e04(a5)
 *   16F01C  move.w #$0,-$60c6(a5) ; move.w #$0,-$60c4(a5)
 *   16F028  move.w #$2a,-$60c2(a5)
 *   16F02E  jsr $3e90.l ; 16F034 rts
 *
 * 0x003E90 is carried locally: the accepted Ea_003E90 stops before the start
 * script dispatch for any id other than 2, and this routine uses id 0x2A whose
 * script is 0x16F0D2 (table 0x0A62A2, index 0x29 -> +0xA4). */
#include "ea_auto.h"

/* 0x003F26: clear the 0x80 words at A4 through A4+0xFE. */
static void s_3f26(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[4];                       /* 0x003F26 movea.l a4,a0 */
    uint32_t d1 = 0u;                            /* 0x003F2C moveq #$0,d1 */
    uint16_t d2 = 0x007Fu;                       /* 0x003F28 move.w #$7f,d2 */

    for (;;) {
        wr16(m, a0, (uint16_t)d1);               /* 0x003F2E move.w d1,(a0)+ */
        a0 += 2u;
        d2 = (uint16_t)(d2 - 1u);                /* 0x003F30 dbra d2 */
        if (d2 == 0xFFFFu)
            break;
    }
    r->d[1] = d1;
    r->d[2] = set_word(r->d[2], d2);
}

/* 0x003F06: pop an object block off the A5-0x60D2 free list (list end
 * 0x401F90) into A4, clear it with 0x3F26; D0 = the block, 0 when exhausted. */
static void s_3f06(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    r->a[0] = rd32(m, a5 - 0x60D2u);             /* 0x003F06 movea.l -$60d2(a5),a0 */
    if (r->a[0] >= 0x00401F90u) {                /* 0x003F0A cmpa.l #$401f90,a0 ; bcc */
        r->d[0] = 0u;                            /* 0x003F22 moveq #$0,d0 */
        return;
    }
    r->a[4] = rd32(m, r->a[0]);                  /* 0x003F12 movea.l (a0),a4 */
    r->d[0] = r->a[4];                           /* 0x003F14 move.l a4,d0 */
    wr32(m, r->a[0], 0u);                        /* 0x003F16 clr.l (a0)+ */
    r->a[0] += 4u;
    wr32(m, a5 - 0x60D2u, r->a[0]);              /* 0x003F18 move.l a0,-$60d2(a5) */
    s_3f26(m, r);                                /* 0x003F1C bsr.w $3f26 */
}

/* 0x0A68FE: pop a sprite/animation block off the A5-0xAE8 free list (end
 * 0x407518) into A1, hang it on A4+4 and clear it; D0 = the block. */
static void s_a68fe(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a4 = r->a[4];

    r->a[0] = rd32(m, a5 - 0x0AE8u);             /* 0x0A68FE movea.l -$ae8(a5),a0 */
    if (r->a[0] >= 0x00407518u) {                /* 0x0A6902 cmpa.l #$407518,a0 ; bcc */
        r->d[0] = 0u;                            /* 0x0A6936 moveq #$0,d0 */
        return;
    }
    r->a[1] = rd32(m, r->a[0]);                  /* 0x0A690A movea.l (a0),a1 */
    r->d[0] = r->a[1];                           /* 0x0A690C move.l a1,d0 */
    wr32(m, r->a[0], 0u);                        /* 0x0A690E clr.l (a0)+ */
    r->a[0] += 4u;
    wr32(m, a5 - 0x0AE8u, r->a[0]);              /* 0x0A6910 move.l a0,-$ae8(a5) */
    wr32(m, a4 + 0x0004u, r->a[1]);              /* 0x0A6914 move.l a1,$4(a4) */
    wr16(m, r->a[1] + 0x0000u, 0u);              /* 0x0A6918 clr.w (a1) */
    wr16(m, r->a[1] + 0x0008u, 0u);              /* 0x0A691A */
    wr16(m, r->a[1] + 0x0004u, 0u);              /* 0x0A691E */
    wr16(m, r->a[1] + 0x000Cu, 0u);              /* 0x0A6922 */
    wr16(m, r->a[1] + 0x0010u, 0u);              /* 0x0A6926 */
    wr8(m, r->a[1] + 0x0012u, 0xFFu);            /* 0x0A692A move.b #$ff,$12(a1) */
    wr8(m, r->a[1] + 0x0013u, 0x00u);            /* 0x0A6930 clr.b $13(a1) */
}

/* 0x004D70: install the four step handlers and clear the 0x70..0x78 words. */
static void s_4d70(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr32(m, a4 + 0x000Cu, 0x00003FD8u);          /* 0x004D70 */
    wr32(m, a4 + 0x0010u, 0x00003FDEu);          /* 0x004D78 */
    wr32(m, a4 + 0x0014u, 0x00003FE4u);          /* 0x004D80 */
    wr32(m, a4 + 0x0018u, 0x00003FEAu);          /* 0x004D88 */
    wr16(m, a4 + 0x0070u, 0u);                   /* 0x004D90 */
    wr16(m, a4 + 0x0072u, 0u);                   /* 0x004D94 */
    wr16(m, a4 + 0x0074u, 0u);                   /* 0x004D98 */
    wr16(m, a4 + 0x0076u, 0u);                   /* 0x004D9C */
    wr16(m, a4 + 0x0078u, 0u);                   /* 0x004DA0 */
}

/* 0x003F92: arm the fresh object - count it in the A5-0x60D4/0x60D6 pair, set
 * its handlers, hang the work area A4+0x34 on A4+0x20 and set its step entry
 * (A4) = 0x3FBE. Reached by the start script's jmp, so its rts returns to
 * 0x003EFC. */
static void s_3f92(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t d2 = r->d[2];

    if ((int16_t)rd16(m, a4 + 0x005Cu) < 0) {    /* 0x003F92 tst.w $5c(a4) ; blt */
        wr16(m, a5 - 0x60D4u,
             (uint16_t)(rd16(m, a5 - 0x60D4u) + 1u)); /* 0x003FA2 addq.w #$1 */
    } else {
        d2 = set_word(d2, rd16(m, a5 - 0x60D6u)); /* 0x003F98 move.w -$60d6(a5),d2 */
        d2 = set_word(d2, (uint16_t)((uint16_t)d2 - rd16(m, a5 - 0x60D4u)));
        r->d[2] = d2;                             /* 0x003F9C sub.w -$60d4(a5),d2 */
    }
    wr16(m, a5 - 0x60D6u,
         (uint16_t)(rd16(m, a5 - 0x60D6u) + 1u)); /* 0x003FA6 addq.w #$1 */
    s_4d70(m, r);                                /* 0x003FAA jsr $4d70.w */
    r->a[0] = a4 + 0x0034u;                      /* 0x003FAE lea.l $34(a4),a0 */
    wr32(m, a4 + 0x0020u, r->a[0]);              /* 0x003FB2 move.l a0,$20(a4) */
    r->a[6] = 0x00003FBEu;                       /* 0x003FB6 lea.l $3fbe(pc),a6 */
    wr32(m, a4 + 0x0000u, r->a[6]);              /* 0x003FBA move.l a6,(a4) */
    r->a[7] += 4u;                               /* 0x003FBC rts -> 0x003EFC */
}

/* 0x16F0D2: start script of object id 0x2A - publish the two A5+0x4E0A /
 * 0x4E0E words, point the script field at 0x16F894 and fall into 0x3F92. */
static void s_16f0d2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    wr16(m, a5 + 0x4E0Au, 0x002Du);              /* 0x16F0D2 move.w #$2d,$4e0a(a5) */
    wr16(m, a5 + 0x4E0Eu, 0x1518u);              /* 0x16F0D8 move.w #$1518,$4e0e(a5) */
    wr32(m, r->a[4] + 0x001Cu, 0x0016F894u);     /* 0x16F0DE move.l #$16f894,$1c(a4) */
    s_3f92(m, r);                                /* 0x16F0E6 jmp $3f92.w */
}

/* 0x003E90: spawn the staged object (block 0x3F06 + anim block 0x0A68FE),
 * link it into the A5-0x60BA list, copy the staged words and run the start
 * script selected by A5-0x60C2 from the table at 0x0A62A2. D0 = the object. */
static void s_3e90(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a4, d1;

    /* 0x003E90 movem.l d1-d2/a0-a2/a4,-(a7) (6 longs) */
    r->a[7] -= 24u;
    wr32(m, r->a[7] + 0u, r->d[1]);
    wr32(m, r->a[7] + 4u, r->d[2]);
    wr32(m, r->a[7] + 8u, r->a[0]);
    wr32(m, r->a[7] + 12u, r->a[1]);
    wr32(m, r->a[7] + 16u, r->a[2]);
    wr32(m, r->a[7] + 20u, r->a[4]);

    s_3f06(m, r);                                /* 0x003E94 bsr.w $3f06 */
    if (r->d[0] == 0u)                           /* 0x003E98 tst.l d0 ; beq.w $3f00 */
        goto L_003F00;
    s_a68fe(m, r);                               /* 0x003E9E jsr $a68fe.l */
    if (r->d[0] == 0u)                           /* 0x003EA4 tst.l d0 ; beq.w $3f00 */
        goto L_003F00;

    a4 = r->a[4];
    wr32(m, a4 + 0x0038u, 0u);                   /* 0x003EAA move.l #$0,$38(a4) */
    d1 = rd32(m, a5 - 0x60BAu);                  /* 0x003EB2 move.l -$60ba(a5),d1 */
    r->d[1] = d1;
    if (d1 == 0u)                                /* 0x003EB6 bne.b $3ebc */
        wr32(m, a5 - 0x60BEu, a4);               /* 0x003EB8 */
    wr32(m, a5 - 0x60BAu, a4);                   /* 0x003EBC move.l a4,-$60ba(a5) */
    wr32(m, a4 + 0x0034u, d1);                   /* 0x003EC0 move.l d1,$34(a4) */
    if (d1 != 0u) {                              /* 0x003EC4 beq.b $3ecc */
        r->a[0] = d1;                            /* 0x003EC6 movea.l d1,a0 */
        wr32(m, r->a[0] + 0x0038u, a4);          /* 0x003EC8 move.l a4,$38(a0) */
    }
    wr16(m, a4 + 0x0046u, rd16(m, a5 - 0x60C6u)); /* 0x003ECC */
    wr16(m, a4 + 0x004Au, rd16(m, a5 - 0x60C4u)); /* 0x003ED2 */
    wr16(m, a4 + 0x005Cu, rd16(m, a5 - 0x60C0u)); /* 0x003ED8 */

    /* 0x003EDE move.w -$60c2(a5),d1 ; 0x003EE2 move.w d1,$5a(a4) ;
     * 0x003EE6 subq.w #$1,d1 ; 0x003EEE lsl.w #$2,d1 ;
     * 0x003EF0 movea.l (a0,d1.w),a1 with a0 = 0x0A62A2 */
    d1 = set_word(r->d[1], rd16(m, a5 - 0x60C2u));
    r->d[1] = d1;
    wr16(m, a4 + 0x005Au, (uint16_t)d1);
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 - 1u));
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 << 2));
    r->d[1] = d1;
    r->a[0] = 0x000A62A2u;
    r->a[1] = rd32(m, 0x000A62A2u + (uint32_t)(int32_t)(int16_t)d1);

    r->d[0] = a4;                                /* 0x003EF4 move.l a4,d0 */
    push_long(m, r, r->d[0]);                    /* 0x003EF6 movem.l d0,-(a7) */
    push_long(m, r, 0x00003EFCu);                /* 0x003EFA jsr (a1) */
    if (r->a[1] == 0x0016F0D2u)
        s_16f0d2(m, r);                          /* id 0x2A start script */
    else
        r->a[7] += 4u;                           /* any other id: not carried */
    r->d[0] = rd32(m, r->a[7]);                  /* 0x003EFC movem.l (a7)+,d0 */
    r->a[7] += 4u;

L_003F00:
    /* 0x003F00 movem.l (a7)+,d1-d2/a0-a2/a4 */
    r->d[1] = rd32(m, r->a[7] + 0u);
    r->d[2] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[1] = rd32(m, r->a[7] + 12u);
    r->a[2] = rd32(m, r->a[7] + 16u);
    r->a[4] = rd32(m, r->a[7] + 20u);
    r->a[7] += 24u;
    r->a[7] += 4u;                               /* 0x003F04 rts */
}

int Ea_16F018(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    wr16(m, a5 + 0x4E04u, 0u);                   /* 0x16F018 clr.w $4e04(a5) */
    wr16(m, a5 - 0x60C6u, 0u);                   /* 0x16F01C move.w #$0,-$60c6(a5) */
    wr16(m, a5 - 0x60C4u, 0u);                   /* 0x16F022 move.w #$0,-$60c4(a5) */
    wr16(m, a5 - 0x60C2u, 0x002Au);              /* 0x16F028 move.w #$2a,-$60c2(a5) */

    push_long(m, r, 0x0016F034u);                /* 0x16F02E jsr $3e90.l */
    s_3e90(m, r);

    r->a[7] += 4u;                               /* 0x16F034 rts */
    return 0;
}
