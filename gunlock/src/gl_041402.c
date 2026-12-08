/* ROM 0x041402: (re)initialise this effect object (A4) from its spawn
 * parameters: velocity from the cos/sin tables, animation pointer from
 * $42(a4), target slot and angle via 0x041B78, effect slots cleared (0x41A3E),
 * then branch on state $43(a4) into the ==3 and ==4 variants before the main
 * frame body (0x041878 then 0x04192C) runs. */
#include "gl_auto.h"

/* 0x009E4E: word table at 0x9EF6 indexed by the byte in D0, sign-extended */
static int h_9E4E(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, 0x9EF6u + (uint32_t)((r->d[0] & 0xFFu) * 2u));
    r->a[7] += 4u;                                      /* 0x009E5C rts */
    return 0;
}

/* 0x009E5E: word table at 0x9F76 indexed by the byte in D0, sign-extended */
static int h_9E5E(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, 0x9F76u + (uint32_t)((r->d[0] & 0xFFu) * 2u));
    r->a[7] += 4u;                                      /* 0x009E6C rts */
    return 0;
}

/* 0x03A606: find a free 0x80-byte effect slot (forward scan from 0x41C608 or
 * backward from 0x41DE08 depending on A5+0x620D's toggled bit) and set it up
 * from D0-D4; A1 = slot or 0. */
/* 0x03A606: find a free 0x80-byte effect slot (forward scan from 0x41C608 or
 * backward from 0x41DE08 depending on A5+0x620D's toggled bit) and set it up
 * from D0-D4; A1 = slot or 0. */
static int h_3A606(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1;
    uint16_t d7;
    uint8_t nb;
    int i, found = 0;

    r->a[7] -= 4u;                                      /* 0x03A606 move.l d7,-(a7) */
    wr32(m, r->a[7], r->d[7]);
    nb = (uint8_t)~rd8(m, a5 + 0x620Du);                /* 0x03A608 not.b $620d(a5) */
    wr8(m, a5 + 0x620Du, nb);

    if ((nb & 0x80u) != 0u) {                           /* 0x03A60C bmi.b $3a62c */
        a1 = 0x0041DE08u;
        d7 = 0x2Fu;
        for (i = 0; i < 48; i++) {                      /* 0x03A636..0x03A63E */
            a1 -= 0x80u;
            if (rd16(m, a1) == 0u) { found = 1; break; }
            d7 = (uint16_t)(d7 - 1u);
        }
    } else {
        a1 = 0x0041C608u;                               /* 0x03A60E */
        d7 = 0x2Fu;
        for (i = 0; i < 48; i++) {                      /* 0x03A618..0x03A620 */
            if (rd16(m, a1) == 0u) { found = 1; break; }
            a1 += 0x80u;
            d7 = (uint16_t)(d7 - 1u);
        }
    }
    r->d[7] = (r->d[7] & 0xFFFF0000u) | d7;

    if (!found) {                                       /* 0x03A624 / 0x03A642 */
        r->d[7] = rd32(m, r->a[7]);                     /* move.l (a7)+,d7 */
        r->a[7] += 8u;                                  /* pop d7 + rts */
        r->a[1] = 0u;                                   /* suba.l a1,a1 */
        return 0;                                       /* Z set */
    }

    wr16(m, a1, (uint16_t)r->d[3]);                     /* 0x03A64A move.w d3,(a1) */
    /* 0x03A64C move.l (0x394B4,PC,d3.w*4),$4(a1) */
    wr32(m, a1 + 0x04u, rd32(m, 0x00394B4u + (uint32_t)((r->d[3] & 0xFFFFu) * 4u)));
    wr32(m, a1 + 0x08u, r->d[0]);                       /* 0x03A654 movem.l d0-d2,8(a1) */
    wr32(m, a1 + 0x0Cu, r->d[1]);
    wr32(m, a1 + 0x10u, r->d[2]);
    wr32(m, a1 + 0x40u, r->d[4]);                       /* 0x03A65A */
    wr32(m, a1 + 0x3Cu, 0u);                            /* 0x03A65E */
    wr16(m, a1 + 0x34u, 0u);                            /* 0x03A662 */
    wr16(m, a1 + 0x3Au, 0u);                            /* 0x03A666 */
    wr16(m, a1 + 0x24u, 0x07FFu);                       /* 0x03A66A */
    wr16(m, a1 + 0x26u, 0x07FFu);                       /* 0x03A670 */
    r->d[7] = rd32(m, r->a[7]);                         /* 0x03A676 move.l (a7)+,d7 */
    r->a[7] += 8u;                                      /* pop d7 + rts */
    r->a[1] = a1;                                       /* 0x03A678 tst.l a1 */
    return 1;                                           /* Z clear */
}

/* 0x0B562A: sound-request gate for the effect ids; the real per-command
 * handler dispatch at 0x0B568E is not decompiled yet. */
static int h_B562A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint16_t id;

    if ((rd8(m, a5 - 0x5D1Cu) & 0x80u) == 0u) {         /* 0x0B562A tst.b ; bmi */
        if (rd8(m, a5 - 0x5D50u) == 0u) {               /* 0x0B5630 beq.b rts */
            r->a[7] += 4u;
            return 0;
        }
        if (rd8(m, a5 - 0x5CF7u) == 0u) {               /* 0x0B5636 bne.b */
            r->a[7] += 4u;
            return 0;
        }
    }
    if ((rd8(m, a5 - 0x7F5Cu) & 0x80u) != 0u) {         /* 0x0B563E tst.b ; bmi rts */
        r->a[7] += 4u;
        return 0;
    }

    r->a[7] = sp - 24u;                                 /* 0x0B5644 movem.l d0-d2/a0-a2 */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->a[0]);
    wr32(m, r->a[7] + 16u, r->a[1]);
    wr32(m, r->a[7] + 20u, r->a[2]);

    id = (uint16_t)rd16(m, sp + 0x1Cu);                 /* 0x0B564E move.w $1c(a7),d0 */
    /* 0x0B5648 bne.b $b5688 (queue busy) / 0x0B5652 bmi / 0x0B565C bgt id-max */
    if (rd8(m, a5 + 0x70A0u) == 0u &&
        (int16_t)id >= 0 &&
        (int16_t)id <= (int16_t)rd16(m, 0x000B5EB4u)) {
        /* 0x0B565E..0x0B5684: dispatch through 0x0B568E, not decompiled;
         * still unwind the frame and the return address so the caller's stack
         * stays balanced, and report the gap. */
        (void)id;
        r->d[0] = rd32(m, r->a[7] + 0u);
        r->d[1] = rd32(m, r->a[7] + 4u);
        r->d[2] = rd32(m, r->a[7] + 8u);
        r->a[0] = rd32(m, r->a[7] + 12u);
        r->a[1] = rd32(m, r->a[7] + 16u);
        r->a[2] = rd32(m, r->a[7] + 20u);
        r->a[7] = sp + 4u;
        return -1;
    }

    r->d[0] = rd32(m, r->a[7] + 0u);                    /* 0x0B5688 movem.l (a7)+ */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[1] = rd32(m, r->a[7] + 16u);
    r->a[2] = rd32(m, r->a[7] + 20u);
    r->a[7] = sp + 4u;                                  /* 0x0B568C rts */
    return 0;
}

int h_4192C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a1;
    uint16_t w;

    /* 0x04192C..0x04193E: every 8th frame, refresh the target angle */
    if ((int16_t)rd16(m, a4 + 0x70u) < 0)
        goto L41968;
    wr8(m, a4 + 0x69u, (uint8_t)(rd8(m, a4 + 0x69u) + 1u));   /* 0x041934 addq.b */
    wr8(m, a4 + 0x69u, (uint8_t)(rd8(m, a4 + 0x69u) & 0x07u)); /* 0x041938 andi.b */
    if (rd8(m, a4 + 0x69u) != 0u)                       /* 0x04193E bne.b */
        goto L41968;
    a1 = rd32(m, a4 + 0x64u);                           /* 0x041940 tst.b 0x29(a1) */
    if (rd8(m, a1 + 0x29u) != 0u)
        goto L41968;

    r->d[0] = rd32(m, a4 + 0x08u);                      /* 0x04194A movem.l 8(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a1 + 0x08u);                      /* 0x041950 movem.l 8(a1),d2-d3 */
    r->d[3] = rd32(m, a1 + 0x0Cu);
    push_long(m, r, 0x041960u);                         /* 0x04195A jsr 0A6C2 */
    Gl_00A6C2(m, r);
    wr8(m, a4 + 0x68u, (uint8_t)r->d[0]);               /* 0x041960 */
    wr16(m, a4 + 0x6Au, (uint16_t)r->d[1]);             /* 0x041964 */

L41968:
    push_long(m, r, 0x04196Eu);                         /* 0x041968 jsr 025632 */
    Gl_025632(m, r);

    if ((uint16_t)r->d[0] != 0u)                        /* 0x04196E bne.w $41a54 */
        goto L41A54;

    r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[1] & 0xFFFFu); /* 0x041972 move.w d1,d0 */
    if ((uint16_t)r->d[1] == 0u)                        /* 0x041974 beq.b $4198e */
        goto L4198E;

    r->d[0] = (r->d[0] & 0xFFFF0000u) | ((r->d[0] & 0xFFFFu) & 0x3FFFu); /* 0x041976 */
    w = (uint16_t)(rd16(m, a4 + 0x36u) - (uint16_t)r->d[0]); /* 0x04197A sub.w */
    wr16(m, a4 + 0x36u, w);
    if ((w & 0x8000u) != 0u)                            /* 0x04197E bmi.w $41a54 */
        goto L41A54;
    if ((int16_t)rd16(m, a4 + 0x3Au) < 0)               /* 0x041982 tst.w ; bpl */
        wr16(m, a4 + 0x3Au, 2u);                        /* 0x041988 move.w #2 */

L4198E:
    r->d[5] = 0u;                                       /* 0x04198E moveq #0,d5 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | rd8(m, a4 + 0x38u); /* 0x041990 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | ((uint8_t)((r->d[5] & 0xFFu) + 4u)); /* 0x041994 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | ((uint8_t)((r->d[5] & 0xFFu) >> 3)); /* 0x041996 */

    r->a[0] = rd32(m, a4 + 0x74u);                      /* 0x041998 movea.l $74(a4),a0 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x46u); /* 0x04199C move.w $46(a4),d3 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x3Au); /* 0x0419A0 move.w $3a(a4),d0 */
    if ((int16_t)rd16(m, a4 + 0x3Au) >= 0) {            /* 0x0419A4 bmi */
        uint16_t d0w = (uint16_t)(rd16(m, a4 + 0x3Au) - 1u); /* 0x0419A6 subq.w */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
        wr16(m, a4 + 0x3Au, d0w);                       /* 0x0419A8 */
        if ((d0w & 0x8000u) == 0u)                      /* 0x0419AC bmi */
            r->d[3] = (r->d[3] & 0xFFFF0000u) | 2u;     /* 0x0419AE moveq #2,d3 */
    }

    r->d[0] = rd32(m, a4 + 0x08u);                      /* 0x0419B0 move.l 8(a4),d0 */
    r->d[1] = rd32(m, a4 + 0x0Cu);                      /* 0x0419B4 */
    if (rd8(m, a4 + 0x42u) == 0u) {                     /* 0x0419B8 tst.b ; bne */
        push_long(m, r, 0x0419C4u);                     /* 0x0419BE jsr 02D784 */
        Gl_02D784(m, r);
    } else {
        push_long(m, r, 0x0419CCu);                     /* 0x0419C6 jsr 02D844 */
        Gl_02D844(m, r);
    }
    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);             /* 0x0419CC */
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);             /* 0x0419D0 */

    w = (uint16_t)((uint16_t)r->d[0] + 0x00B8u);        /* 0x0419D4 addi.w #$b8,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
    if (w > 0x0170u)                                    /* 0x0419D8 cmpi.w ; bhi */
        goto L41A9C;
    w = (uint16_t)((uint16_t)r->d[1] + 0x0100u);        /* 0x0419E0 addi.w #$100,d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | w;
    if (w > 0x0200u)                                    /* 0x0419E4 cmpi.w ; bhi */
        goto L41A9C;

    r->a[0] = 0x00041BE8u;                              /* 0x0419EC lea $41be8(pc),a0 */
    push_long(m, r, 0x0419F6u);                         /* 0x0419F0 jsr 02947A */
    Gl_02947A(m, r);
    r->a[7] += 4u;                                      /* 0x0419F6 rts */
    return 0;

L41A54:
    r->d[0] = 0x00000100u;                              /* 0x041A54 move.l #$100,d0 */
    push_long(m, r, 0x041A60u);                         /* 0x041A5A jsr 001F24 */
    Gl_001F24(m, r);

    r->d[0] = rd32(m, a4 + 0x08u);                      /* 0x041A60 */
    r->d[1] = rd32(m, a4 + 0x0Cu);                      /* 0x041A64 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | 2u;             /* 0x041A68 move.w #2,d3 */
    if (rd8(m, a4 + 0x42u) == 2u)                       /* 0x041A6C cmpi.b #2 ; bne */
        r->d[3] = (r->d[3] & 0xFFFF0000u) | 1u;         /* 0x041A74 */

    push_long(m, r, 0x041A7Eu);                         /* 0x041A78 jsr 03A606 */
    {
        int got = h_3A606(m, r);
        if (got) {                                      /* 0x041A7E beq.b $41a9c */
            a1 = r->a[1];
            wr32(m, a1 + 0x18u, rd32(m, a4 + 0x18u));   /* 0x041A80 */
            wr32(m, a1 + 0x1Cu, rd32(m, a4 + 0x1Cu));   /* 0x041A86 */
            wr32(m, a1 + 0x20u, 0u);                    /* 0x041A8C clr.l */
            push_word(m, r, 0x0031u);                   /* 0x041A90 move.w #$31,-(a7) */
            push_long(m, r, 0x041A9Au);                 /* 0x041A94 jsr 0B562A */
            h_B562A(m, r);
            r->a[7] += 2u;                              /* 0x041A9A addq.l #2,a7 */
        }
    }

L41A9C:
    r->a[0] = 0x00041BE8u;                              /* 0x041A9C lea $41be8(pc),a0 */
    push_long(m, r, 0x041AA6u);                         /* 0x041AA0 jsr 02947A */
    Gl_02947A(m, r);
    wr16(m, a4 + 0x7Cu, 0xFFFFu);                       /* 0x041AA6 move.w #$ffff */
    wr32(m, a4 + 0x04u, 0x00041AB6u);                   /* 0x041AAC move.l #$41ab6,$4(a4) */
    r->a[7] += 4u;                                      /* 0x041AB4 rts */
    return 0;
}
int h_4181A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint8_t d4b;

    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x0080u;        /* 0x04181A move.w #$80,d1 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | rd8(m, a4 + 0x68u); /* 0x04181E move.b $68(a4),d2 */
    push_long(m, r, 0x041828u);                         /* 0x041822 jsr 03A9AE */
    Gl_03A9AE(m, r);

    d4b = rd8(m, a4 + 0x38u);                           /* 0x041828 move.b $38(a4),d4 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | d4b;

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d4b;            /* 0x04182C move.b d4,d0 */
    push_long(m, r, 0x041834u);                         /* 0x04182E jsr 9E5E */
    h_9E5E(m, r);
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 6);        /* 0x041834 asr.l #$6,d0 */
    r->d[0] = (uint32_t)((int32_t)(int16_t)(r->d[0] & 0xFFFFu) *
                         (int32_t)(int16_t)rd16(m, a4 + 0x80u)); /* 0x041836 muls.w */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 4);        /* 0x04183A asr.l #$4,d0 */
    r->d[0] -= rd32(m, a4 + 0x18u);                     /* 0x04183C sub.l $18(a4),d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 4);        /* 0x041840 asr.l #$4,d0 */
    wr32(m, a4 + 0x18u, rd32(m, a4 + 0x18u) + r->d[0]); /* 0x041842 add.l d0,$18(a4) */

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d4b;            /* 0x041846 move.b d4,d0 */
    push_long(m, r, 0x04184Eu);                         /* 0x041848 jsr 9E4E */
    h_9E4E(m, r);
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 6);        /* 0x04184E asr.l #$6,d0 */
    r->d[0] = (uint32_t)((int32_t)(int16_t)(r->d[0] & 0xFFFFu) *
                         (int32_t)(int16_t)rd16(m, a4 + 0x80u)); /* 0x041850 muls.w */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 4);        /* 0x041854 asr.l #$4,d0 */
    r->d[0] -= rd32(m, a4 + 0x1Cu);                     /* 0x041856 sub.l $1c(a4),d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 4);        /* 0x04185A asr.l #$4,d0 */
    wr32(m, a4 + 0x1Cu, rd32(m, a4 + 0x1Cu) + r->d[0]); /* 0x04185C add.l d0,$1c(a4) */

    r->d[0] = rd32(m, a4 + 0x18u);                      /* 0x041860 move.l $18(a4),d0 */
    wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + r->d[0]); /* 0x041864 add.l d0,$8(a4) */
    r->d[0] = rd32(m, a4 + 0x1Cu);                      /* 0x041868 move.l $1c(a4),d0 */
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + r->d[0]); /* 0x04186C add.l d0,$c(a4) */

    push_long(m, r, 0x041874u);                         /* 0x041870 jsr $41878(pc) */
    Gl_041878(m, r);

    return h_4192C(m, r);                             /* 0x041874 bra.w $4192c */
}

static int h_417B4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint8_t d0b;

    d0b = (uint8_t)(rd8(m, a4 + 0x68u) - rd8(m, a4 + 0x38u)); /* 0x0417B4/0x0417B8 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
    if ((d0b & 0x80u) != 0u)                            /* 0x0417BC bpl.b */
        d0b = (uint8_t)(-(int8_t)d0b);                  /* 0x0417BE neg.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;

    if (d0b > 4u) {                                     /* 0x0417C0 cmpi.b #$4,d0 ; bls.b */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x82u); /* 0x0417C6 */
        r->d[2] = (r->d[2] & 0xFFFFFF00u) |
                  (uint8_t)(rd8(m, a4 + 0x38u) + rd8(m, a4 + 0x84u)); /* 0x0417CA/0x0417CE */
        push_long(m, r, 0x0417D8u);                     /* 0x0417D2 jsr 03A9AE */
        Gl_03A9AE(m, r);

        r->d[0] = rd32(m, a4 + 0x18u);                  /* 0x0417D8 move.l $18(a4),d0 */
        r->d[0] = (uint32_t)((int32_t)r->d[0] >> 6);    /* 0x0417DC asr.l #$6 */
        wr32(m, a4 + 0x18u, rd32(m, a4 + 0x18u) - r->d[0]); /* 0x0417DE sub.l d0,$18(a4) */
        r->d[0] = rd32(m, a4 + 0x18u);                  /* 0x0417E2 */
        wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + r->d[0]); /* 0x0417E6 */
        r->d[0] = rd32(m, a4 + 0x1Cu);                  /* 0x0417EA */
        r->d[0] = (uint32_t)((int32_t)r->d[0] >> 6);    /* 0x0417EE */
        wr32(m, a4 + 0x1Cu, rd32(m, a4 + 0x1Cu) - r->d[0]); /* 0x0417F0 */
        r->d[0] = rd32(m, a4 + 0x1Cu);                  /* 0x0417F4 */
        wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + r->d[0]); /* 0x0417F8 */

        return h_4192C(m, r);                           /* 0x0417FC bra.w $4192c */
    }

    wr16(m, a4 + 0x7Au, 0xFFFFu);                       /* 0x041800 move.w #$ffff,$7a(a4) */
    push_word(m, r, 0x0026u);                           /* 0x041806 move.w #$26,-(a7) */
    push_long(m, r, 0x041810u);                         /* 0x04180A jsr 0B562A */
    h_B562A(m, r);
    r->a[7] += 2u;                                      /* 0x041810 addq.l #$2,a7 */
    wr32(m, a4 + 0x04u, 0x0004181Au);                   /* 0x041812 move.l #$4181a,$4(a4) */
    return h_4181A(m, r);                               /* falls into 0x04181A */
}

static int h_41752(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    if ((int16_t)rd16(m, a4 + 0x78u) < 0)               /* 0x041752 tst.w $78(a4) ; bmi */
        goto L417A8;

    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x82u); /* 0x041758 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) |
              (uint8_t)(rd8(m, a4 + 0x38u) + rd8(m, a4 + 0x84u)); /* 0x04175C/0x041760 */
    push_long(m, r, 0x04176Au);                         /* 0x041764 jsr 03A9AE */
    Gl_03A9AE(m, r);

    r->d[0] = rd32(m, a4 + 0x18u);                      /* 0x04176A move.l $18(a4),d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 5);        /* 0x04176E asr.l #$5 */
    r->d[1] = r->d[0];                                  /* 0x041770 move.l d0,d1 */
    r->d[1] = (uint32_t)((int32_t)r->d[1] >> 1);        /* 0x041772 asr.l #$1 */
    r->d[0] += r->d[1];                                 /* 0x041774 add.l d1,d0 */
    wr32(m, a4 + 0x18u, rd32(m, a4 + 0x18u) - r->d[0]); /* 0x041776 sub.l d0,$18(a4) */
    r->d[0] = rd32(m, a4 + 0x18u);                      /* 0x04177A */
    wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + r->d[0]); /* 0x04177E */

    r->d[0] = rd32(m, a4 + 0x1Cu);                      /* 0x041782 move.l $1c(a4),d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 5);        /* 0x041786 */
    r->d[1] = r->d[0];                                  /* 0x041788 */
    r->d[1] = (uint32_t)((int32_t)r->d[1] >> 1);        /* 0x04178A */
    r->d[0] += r->d[1];                                 /* 0x04178C */
    wr32(m, a4 + 0x1Cu, rd32(m, a4 + 0x1Cu) - r->d[0]); /* 0x04178E */
    r->d[0] = rd32(m, a4 + 0x1Cu);                      /* 0x041792 */
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + r->d[0]); /* 0x041796 */

    wr16(m, a4 + 0x78u, (uint16_t)(rd16(m, a4 + 0x78u) - 1u)); /* 0x04179A subq.w #1 */
    wr16(m, a4 + 0x82u, (uint16_t)(rd16(m, a4 + 0x82u) - 0x00E8u)); /* 0x04179E subi.w */
    return h_4192C(m, r);                               /* 0x0417A4 bra.w $4192c */

L417A8:
    push_long(m, r, 0x0417ACu);                         /* 0x0417A8 jsr $41b78(pc) */
    Gl_041B78(m, r);
    wr32(m, a4 + 0x04u, 0x000417B4u);                   /* 0x0417AC move.l #$417b4,$4(a4) */
    return h_417B4(m, r);                               /* falls into 0x0417B4 */
}

/* 0x41A3E: clear the 10 effect slots at A4+0xA0 (0x14 bytes each). */
static int h_41A3E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[4] + 0xA0u;                      /* 0x041A3E lea $a0(a4),a0 */
    uint16_t d0 = 0x0009u;                              /* 0x041A42 move.w #$9,d0 */

    r->d[1] = (r->d[1] & 0xFFFF0000u);                  /* 0x041A46 clr.w d1 */
    for (;;) {                                          /* 0x041A48..0x041A4E dbra */
        wr16(m, a0, (uint16_t)r->d[1]);
        a0 += 0x14u;
        if (d0 == 0u)
            break;
        d0 = (uint16_t)(d0 - 1u);
    }
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;             /* dbra counter ends 0xFFFF */
    r->a[0] = a0;
    r->a[7] += 4u;                                      /* 0x041A52 rts */
    return 0;
}

int Gl_041402(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5], a3;
    uint8_t d0b, d4b;
    uint16_t w;

    d0b = (uint8_t)(rd8(m, a5 - 0x34EFu) & 0x03u);      /* 0x041402/0x041406 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
    if (d0b == 0u) {                                    /* 0x04140A bne.b $41410 */
        wr16(m, a4, 0u);                                /* 0x04140C clr.w (a4) */
        r->a[7] += 4u;                                  /* 0x04140E rts */
        return 0;
    }

    wr32(m, a4 + 0x10u, 0u);                            /* 0x041410 clr.l $10(a4) */
    wr16(m, a4 + 0x46u, 0x010Eu);                       /* 0x041414 move.w #$10e,$46(a4) */
    r->d[0] = 0x00000800u;                              /* 0x04141A move.l #$800,d0 */
    wr32(m, a4 + 0x28u, 0x00000800u);                   /* 0x041420 */
    wr32(m, a4 + 0x2Cu, 0x00000800u);                   /* 0x041424 */
    wr16(m, a4 + 0x36u, 5u);                            /* 0x041428 move.w #$5,$36(a4) */
    wr8(m, a4 + 0x38u, rd8(m, a4 + 0x41u));             /* 0x04142E/0x041432 */
    wr8(m, a4 + 0x39u, 0u);                             /* 0x041436 clr.b $39(a4) */
    wr32(m, a4 + 0x74u, 0x000C1556u);                   /* 0x04143A */
    d0b = rd8(m, a4 + 0x42u);                           /* 0x041442 move.b $42(a4),d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
    if (d0b != 0u) {                                    /* 0x041446 beq.b $4145e */
        wr32(m, a4 + 0x74u, 0x000C15D8u);               /* 0x041448 */
        if (d0b != 1u)                                  /* 0x041450 cmpi.b #$1 ; beq */
            wr32(m, a4 + 0x74u, 0x000C1698u);           /* 0x041456 */
    }

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x38u); /* 0x04145E */
    push_long(m, r, 0x041468u);                         /* 0x041462 jsr 9E5E */
    h_9E5E(m, r);
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 4);        /* 0x041468 asr.l #$4,d0 */
    wr32(m, a4 + 0x18u, r->d[0]);                       /* 0x04146A */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x38u); /* 0x04146E */
    push_long(m, r, 0x041478u);                         /* 0x041472 jsr 9E4E */
    h_9E4E(m, r);
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 4);        /* 0x041478 */
    wr32(m, a4 + 0x1Cu, r->d[0]);                       /* 0x04147A */
    wr32(m, a4 + 0x20u, 0u);                            /* 0x04147E clr.l $20(a4) */

    w = rd16(m, a5 - 0x5CF0u);                          /* 0x041486 move.w -$5cf0(a5),d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
    wr16(m, a4 + 0x80u, rd16(m, 0x00041BC8u +
         (uint32_t)((uint32_t)(int32_t)(int16_t)w * 2u))); /* 0x041482/0x04148A */

    push_long(m, r, 0x041494u);                         /* 0x041490 jsr $41b78(pc) */
    Gl_041B78(m, r);

    d0b = (uint8_t)(rd8(m, a5 - 0x34EFu) & 0x03u);      /* 0x041494/0x041498 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
    if (d0b == 0u)                                      /* 0x04149C tst.b ; bne.b */
        wr8(m, a4 + 0x68u, rd8(m, a4 + 0x38u));         /* 0x0414A0 */

    wr16(m, a4 + 0x7Au, 0x0028u);                       /* 0x0414A6 */
    wr16(m, a4 + 0x70u, 0x01E0u);                       /* 0x0414AC */
    if (rd8(m, a4 + 0x43u) == 1u)                       /* 0x0414B2 cmpi.b #$1 ; bne */
        wr16(m, a4 + 0x70u, 0x00B4u);                   /* 0x0414BA */
    wr16(m, a4 + 0x78u, 0x000Cu);                       /* 0x0414C0 */
    push_long(m, r, 0x0414CAu);                         /* 0x0414C6 jsr $41a3e(pc) */
    h_41A3E(m, r);
    wr8(m, a4 + 0x7Cu, 1u);                             /* 0x0414CA move.b #$1,$7c(a4) */

    if (rd8(m, a4 + 0x43u) == 3u)                       /* 0x0414D0 beq.w $41646 */
        goto L41646;
    if (rd8(m, a4 + 0x43u) == 4u)                       /* 0x0414DA beq.w $4171a */
        goto L4171A;

    /* ---- main state: 0x0414E4 ---- */
    push_word(m, r, 0x0025u);                           /* 0x0414E4 move.w #$25,-(a7) */
    push_long(m, r, 0x0414EEu);                         /* 0x0414E8 jsr 0B562A */
    h_B562A(m, r);
    r->a[7] += 2u;                                      /* 0x0414EE addq.l #$2,a7 */
    wr32(m, a4 + 0x04u, 0x000414F8u);                   /* 0x0414F0 */

    a3 = rd32(m, a4 + 0x64u);                           /* 0x0414F8 movea.l $64(a4),a3 */
    r->d[1] = (r->d[1] & 0xFFFF0000u);                  /* 0x0414FC move.w #$0,d1 */

    if ((int8_t)rd8(m, a4 + 0x43u) >= 0) {              /* 0x041500 tst.b ; bmi.b */
        if ((int16_t)rd16(m, a4 + 0x70u) < 0)           /* 0x041506 tst.w ; bmi.w */
            goto L41618;
        w = (uint16_t)(rd16(m, a4 + 0x70u) - 1u);       /* 0x04150E subq.w #$1 */
        wr16(m, a4 + 0x70u, w);
        if ((w & 0x8000u) != 0u) {                      /* 0x041512 bpl.b */
            if (rd8(m, a4 + 0x43u) != 0u)               /* 0x041514 cmpi.b #0 ; bne.w */
                goto L41618;
            wr16(m, a4 + 0x7Cu, 0xFFFFu);               /* 0x04151E */
            goto L41618;                                /* 0x041524 bra.w */
        }
    }

    if (rd8(m, a3 + 0x29u) == 0u)                       /* 0x041528 tst.b 0x29(a3) ; beq.w */
        goto L41546;
    d0b = (uint8_t)(rd8(m, a5 - 0x34EFu) & 0x03u);      /* 0x041530/0x041534 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
    if (d0b == 0u)                                      /* 0x041538 ; beq.w */
        goto L415AA;
    push_long(m, r, 0x041542u);                         /* 0x04153E jsr $41b78(pc) */
    Gl_041B78(m, r);
    a3 = rd32(m, a4 + 0x64u);                           /* 0x041542 movea.l $64(a4),a3 */

L41546:
    w = (uint16_t)(rd16(m, a4 + 0x24u) + 0x0080u);      /* 0x041546 addi.w #$80 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
    if (w > 0x0100u)                                    /* 0x04154E cmpi.w #$100 ; bhi.w */
        goto L41628;
    w = (uint16_t)(rd16(m, a4 + 0x26u) + 0x00B0u);      /* 0x041556 addi.w #$b0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
    if (w > 0x0160u)                                    /* 0x04155E cmpi.w #$160 ; bhi.w */
        goto L41628;

    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x0600u;        /* 0x041566 move.w #$600,d1 */
    if ((int16_t)rd16(m, a4 + 0x7Au) >= 0) {            /* 0x04156A tst.w ; bmi.b */
        w = (uint16_t)(rd16(m, a4 + 0x7Au) - 1u);
        wr16(m, a4 + 0x7Au, w);                         /* 0x041570 subq.w #$1 */
        if ((w & 0x8000u) == 0u)                        /* 0x041574 bpl.w */
            goto L41592;
    }
    if ((int16_t)rd16(m, a4 + 0x78u) < 0)               /* 0x041578 tst.w ; bmi.b */
        goto L41582;
    wr16(m, a4 + 0x78u, (uint16_t)(rd16(m, a4 + 0x78u) - 1u)); /* 0x04157E */
L41582:
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x0500u;        /* 0x041582 move.w #$500,d1 */
    if (rd8(m, a4 + 0x43u) == 2u)                       /* 0x041586 cmpi.b #$2 ; bne */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x0060u;    /* 0x04158E */

L41592:
    push_word(m, r, rd16(m, a4 + 0x38u));               /* 0x041592 move.w $38(a4),-(a7) */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | rd8(m, a4 + 0x68u); /* 0x041596 */
    push_long(m, r, 0x0415A0u);                         /* 0x04159A jsr 03A9AE */
    Gl_03A9AE(m, r);
    {
        uint16_t pushed = rd16(m, r->a[7]);             /* 0x0415A0 sub.w (a7)+,d0 */
        r->a[7] += 2u;
        w = (uint16_t)(rd16(m, a4 + 0x38u) - pushed);
        r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
        wr16(m, a4 + 0x7Eu, w);                         /* 0x0415A6 */
    }

L415AA:
    if ((int16_t)rd16(m, a4 + 0x7Au) < 0) {             /* 0x0415AA tst.w ; bpl.b */
        /* 0x0415B0: fast turn, scaled by $80(a4) */
        d4b = rd8(m, a4 + 0x38u);
        r->d[4] = (r->d[4] & 0xFFFFFF00u) | d4b;
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | d4b;        /* 0x0415B4 */
        push_long(m, r, 0x0415BCu);                     /* 0x0415B6 jsr 9E5E */
        h_9E5E(m, r);
        r->d[0] = (uint32_t)((int32_t)r->d[0] >> 6);    /* 0x0415BC asr.l #$6 */
        r->d[0] = (uint32_t)((int32_t)(int16_t)(r->d[0] & 0xFFFFu) *
                             (int32_t)(int16_t)rd16(m, a4 + 0x80u)); /* 0x0415BE */
        r->d[0] = (uint32_t)((int32_t)r->d[0] >> 4);    /* 0x0415C2 */
        r->d[0] -= rd32(m, a4 + 0x18u);                 /* 0x0415C4 */
        r->d[0] = (uint32_t)((int32_t)r->d[0] >> 4);    /* 0x0415C8 */
        wr32(m, a4 + 0x18u, rd32(m, a4 + 0x18u) + r->d[0]); /* 0x0415CA */

        r->d[0] = (r->d[0] & 0xFFFFFF00u) | d4b;        /* 0x0415CE move.b d4,d0 */
        push_long(m, r, 0x0415D6u);                     /* 0x0415D0 jsr 9E4E */
        h_9E4E(m, r);
        r->d[0] = (uint32_t)((int32_t)r->d[0] >> 6);    /* 0x0415D6 */
        r->d[0] = (uint32_t)((int32_t)(int16_t)(r->d[0] & 0xFFFFu) *
                             (int32_t)(int16_t)rd16(m, a4 + 0x80u)); /* 0x0415D8 */
        r->d[0] = (uint32_t)((int32_t)r->d[0] >> 4);    /* 0x0415DC */
        r->d[0] -= rd32(m, a4 + 0x1Cu);                 /* 0x0415DE */
        r->d[0] = (uint32_t)((int32_t)r->d[0] >> 4);    /* 0x0415E2 */
        wr32(m, a4 + 0x1Cu, rd32(m, a4 + 0x1Cu) + r->d[0]); /* 0x0415E4 */
        goto L41628;                                    /* 0x0415E8 bra.b */
    }

    /* 0x0415EA: gentle turn */
    d4b = rd8(m, a4 + 0x38u);
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | d4b;
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d4b;            /* 0x0415EE */
    push_long(m, r, 0x0415F6u);                         /* 0x0415F0 jsr 9E5E */
    h_9E5E(m, r);
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 4);        /* 0x0415F6 */
    r->d[0] -= rd32(m, a4 + 0x18u);                     /* 0x0415F8 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 5);        /* 0x0415FC */
    wr32(m, a4 + 0x18u, rd32(m, a4 + 0x18u) + r->d[0]); /* 0x0415FE */

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d4b;            /* 0x041602 */
    push_long(m, r, 0x04160Au);                         /* 0x041604 jsr 9E4E */
    h_9E4E(m, r);
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 4);        /* 0x04160A */
    r->d[0] -= rd32(m, a4 + 0x1Cu);                     /* 0x04160C */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 5);        /* 0x041610 */
    wr32(m, a4 + 0x1Cu, rd32(m, a4 + 0x1Cu) + r->d[0]); /* 0x041612 */
    goto L41628;                                        /* 0x041616 bra.b */

L41618:
    if (rd8(m, a4 + 0x43u) != 0u)                       /* 0x041618 cmpi.b #0 ; bne.b */
        goto L415AA;
    w = rd16(m, a4 + 0x7Eu);                            /* 0x041620 move.w $7e(a4),d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
    wr16(m, a4 + 0x38u, (uint16_t)(rd16(m, a4 + 0x38u) + w)); /* 0x041624 add.w d0,$38(a4) */

L41628:
    if ((int8_t)rd8(m, a4 + 0x43u) >= 0) {              /* 0x041628 tst.b ; bmi.b */
        r->d[0] = rd32(m, a4 + 0x18u);                  /* 0x04162E */
        wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + r->d[0]);
        r->d[0] = rd32(m, a4 + 0x1Cu);                  /* 0x041636 */
        wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + r->d[0]);
    }
    push_long(m, r, 0x041642u);                         /* 0x04163E jsr $41878(pc) */
    Gl_041878(m, r);
    return h_4192C(m, r);                               /* 0x041642 bra.w $4192c */

    /* ---- state $43(a4) == 3: 0x041646 ---- */
L41646:
    r->d[0] = rd32(m, a4 + 0x18u);                      /* 0x041646 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 1);        /* 0x04164A asr.l #$1 */
    wr32(m, a4 + 0x18u, r->d[0]);                       /* 0x04164C */
    r->d[0] = rd32(m, a4 + 0x1Cu);                      /* 0x041650 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 1);        /* 0x041654 */
    wr32(m, a4 + 0x1Cu, r->d[0]);                       /* 0x041656 */

    push_word(m, r, 0x0025u);                           /* 0x04165A */
    push_long(m, r, 0x041664u);                         /* 0x04165E jsr 0B562A */
    h_B562A(m, r);
    r->a[7] += 2u;                                      /* 0x041664 */
    wr32(m, a4 + 0x04u, 0x0004166Eu);                   /* 0x041666 */

    r->d[1] = (r->d[1] & 0xFFFF0000u);                  /* 0x04166E move.w #$0,d1 */
    w = (uint16_t)(rd16(m, a4 + 0x24u) + 0x0080u);      /* 0x041672 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
    if (w > 0x0100u)                                    /* 0x04167A bhi.w */
        goto L41702;
    w = (uint16_t)(rd16(m, a4 + 0x26u) + 0x00B0u);      /* 0x041682 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
    if (w > 0x0160u)                                    /* 0x04168E bhi.b */
        goto L41702;

    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x0600u;        /* 0x041690 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | 0x00C0u;        /* 0x041694 move.b #$c0,d2 */
    push_long(m, r, 0x04169Eu);                         /* 0x041698 jsr 03A9AE */
    Gl_03A9AE(m, r);

    if (rd8(m, a4 + 0x38u) == 0xC0u) {                  /* 0x04169E cmpi.b #$c0 ; bne */
        wr16(m, a4 + 0x7Au, 0xFFFFu);                   /* 0x0416A6 */
        wr16(m, a4 + 0x78u, 0xFFFFu);                   /* 0x0416AC */
        goto L416E2;                                    /* 0x0416B2 bra.b */
    }

    d4b = rd8(m, a4 + 0x38u);                           /* 0x0416B4 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | d4b;
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d4b;            /* 0x0416B8 */
    push_long(m, r, 0x0416C0u);                         /* 0x0416BA jsr 9E5E */
    h_9E5E(m, r);
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 4);        /* 0x0416C0 */
    r->d[0] -= rd32(m, a4 + 0x18u);                     /* 0x0416C2 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 5);        /* 0x0416C6 */
    wr32(m, a4 + 0x18u, rd32(m, a4 + 0x18u) + r->d[0]); /* 0x0416C8 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d4b;            /* 0x0416CC */
    push_long(m, r, 0x0416D4u);                         /* 0x0416CE jsr 9E4E */
    h_9E4E(m, r);
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 4);        /* 0x0416D4 */
    r->d[0] -= rd32(m, a4 + 0x1Cu);                     /* 0x0416D6 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 5);        /* 0x0416DA */
    wr32(m, a4 + 0x1Cu, rd32(m, a4 + 0x1Cu) + r->d[0]); /* 0x0416DC */
    goto L41702;                                        /* 0x0416E0 bra.b */

L416E2:
    r->d[0] = rd32(m, a4 + 0x18u);                      /* 0x0416E2 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 4);        /* 0x0416E6 */
    wr32(m, a4 + 0x18u, rd32(m, a4 + 0x18u) - r->d[0]); /* 0x0416E8 */
    r->d[0] = 0xFFFFFF00u;                              /* 0x0416EC move.l #$ffffff00,d0 */
    r->d[0] = (uint32_t)((int32_t)(int16_t)(r->d[0] & 0xFFFFu) *
                         (int32_t)(int16_t)rd16(m, a4 + 0x80u)); /* 0x0416F2 muls.w */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 4);        /* 0x0416F6 */
    r->d[0] -= rd32(m, a4 + 0x1Cu);                     /* 0x0416F8 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 4);        /* 0x0416FC */
    wr32(m, a4 + 0x1Cu, rd32(m, a4 + 0x1Cu) + r->d[0]); /* 0x0416FE */

L41702:
    r->d[0] = rd32(m, a4 + 0x18u);                      /* 0x041702 */
    wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + r->d[0]);
    r->d[0] = rd32(m, a4 + 0x1Cu);                      /* 0x04170A */
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + r->d[0]);
    push_long(m, r, 0x041716u);                         /* 0x041712 jsr $41878(pc) */
    Gl_041878(m, r);
    return h_4192C(m, r);                               /* 0x041716 bra.w $4192c */

    /* ---- state $43(a4) == 4: 0x04171A ---- */
L4171A:
    push_word(m, r, 0x0025u);                           /* 0x04171A */
    push_long(m, r, 0x041724u);                         /* 0x04171E jsr 0B562A */
    h_B562A(m, r);
    r->a[7] += 2u;                                      /* 0x041724 */

    d0b = 0x40u;                                        /* 0x041726 move.b #$40,d0 */
    r->d[1] = rd32(m, a5 - 0x7F0Au);                    /* 0x04172A move.l -$7f0a(a5),d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) |
              (uint16_t)((uint16_t)r->d[1] + rd16(m, a4 + 0x02u)); /* 0x04172E add.w */
    if ((r->d[1] & 0x1u) != 0u)                        /* 0x041732 btst.b #$0,d1 ; beq */
        d0b = (uint8_t)(-(int8_t)d0b);                  /* 0x041738 neg.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
    wr8(m, a4 + 0x84u, d0b);                            /* 0x04173A move.b d0,$84(a4) */
    wr16(m, a4 + 0x78u, 0x001Eu);                       /* 0x04173E */
    wr16(m, a4 + 0x82u, 0x2000u);                       /* 0x041744 */
    wr32(m, a4 + 0x04u, 0x00041752u);                   /* 0x04174A */
    return h_41752(m, r);                               /* falls into 0x041752 */
}
