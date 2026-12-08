/* ROM 0x04192C: per-frame body for this enemy object: periodic target-angle
 * refresh, player collision (0x025632) with damage to $36(a4), sprite/frame
 * bookkeeping and screen-range test, and on death the explosion spawn
 * (0x03A606) + sound, then queue the object for rendering (0x02947A). */
#include "gl_auto.h"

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

int Gl_04192C(const f3mem_t *m, f3regs_t *r)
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
