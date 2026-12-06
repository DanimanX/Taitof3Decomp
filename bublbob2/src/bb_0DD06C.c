/* ROM 0x0DD06C: object state-0 initializer for the object at A6: set the
 * alive/visible bits, run 0x0DC7EE (sprite/anim reset + 0xA01F palette copy),
 * seed the position/script fields (+6/+A/+22/+26/+2A/+2E), clear bit 5 of +2,
 * dispatch kernel command 0x5B (handler 0x0C8014, which allocates the 0x8C
 * effect slot and points it at this object), drop the 16 argument bytes and
 * bump the state byte +0x73. 
 * Fixed: wrote the 0x0174B2 movem.l d0-d2/a0 save and let 0x0C8014 publish a0/a6 (its movem/frame bytes).
 */
#include "bb_auto.h"

/* ROM 0x0D1768: reset boss sub-sprite table state at A5+0x6F0E..0x6F1A. */
static void h_0D1768(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    wr8(m, a5 + 0x6F1Au, 5u);                        /* 0x0D1768 */
    wr8(m, a5 + 0x6F0Eu, 0u);                        /* 0x0D176E */
    wr8(m, a5 + 0x6F0Fu, 0u);                        /* 0x0D1772 */
    wr32(m, a5 + 0x6F10u, 0x00610108u);              /* 0x0D1776 */
    wr8(m, a5 + 0x6F14u, 0u);                        /* 0x0D177E */
    wr8(m, a5 + 0x6F16u, 0u);                        /* 0x0D1782 */
    r->a[7] += 4u;                                   /* 0x0D1786 rts */
}

/* ROM 0x0CD5FE: pick the per-level word from the table at 0x0CD626 (index =
 * word A5+0xF6) and derive the three copies (raw, /2, /4) into A5+0x6EEE,
 * 0x6EF2 and 0x6EF0; D0/D1 are saved and restored. */
static void h_0CD5FE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], E = r->a[7];
    uint16_t d1;

    wr32(m, E - 8u, r->d[0]);                        /* 0x0CD5FE movem.l d0-d1,-(a7) */
    wr32(m, E - 4u, r->d[1]);
    r->d[0] = 0u;                                    /* 0x0CD602 moveq #$0, d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a5 + 0xF6u); /* 0x0CD604 move.w $f6(a5), d0 */
    d1 = rd16(m, 0x000CD626u + (uint32_t)(int32_t)(int16_t)r->d[0] * 2u); /* 0x0CD608 move.w $cd626(pc,d0.w), d1 */
    wr16(m, a5 + 0x6EEEu, d1);                       /* 0x0CD610 move.w d1, $6eee(a5) */
    d1 = (uint16_t)(d1 >> 1);                        /* 0x0CD614 lsr.w #$1, d1 */
    wr16(m, a5 + 0x6EF2u, d1);                       /* 0x0CD616 move.w d1, $6ef2(a5) */
    d1 = (uint16_t)(d1 >> 1);                        /* 0x0CD61A lsr.w #$1, d1 */
    wr16(m, a5 + 0x6EF0u, d1);                       /* 0x0CD61C move.w d1, $6ef0(a5) */
    r->d[0] = rd32(m, E - 8u);                       /* 0x0CD620 movem.l (a7)+, d0-d1 */
    r->d[1] = rd32(m, E - 4u);
    r->a[7] = E + 4u;                                /* 0x0CD624 rts */
}

/* Line-A 0xA01F (service 0x1F = 0x0ED85C, palette copy job queue): the 68020
 * format-0 frame is SR, PC, 0x0028; the service trampoline 0x0EA2BC links A6 on
 * it and saves D0/A0 at A6-8/A6-4, so the caller's six pushed words start at
 * A6+0xC. Returns with the frame popped; D0/A0/A6 restored. */
static int sLineA_a01f(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc)
{
    uint32_t sv_a6 = r->a[6], frame;

    r->a[7] -= 8u;                                   /* 0x0EA2BC exception frame */
    wr16(m, r->a[7] + 0u, (uint16_t)r->sr);
    wr32(m, r->a[7] + 2u, ret_pc);
    wr16(m, r->a[7] + 6u, 0x0028u);
    push_long(m, r, sv_a6);                          /* 0x0EA2BC link.w a6,#0 */
    frame = r->a[7];
    r->a[6] = frame;
    r->a[7] -= 8u;                                   /* 0x0EA2C0 movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[0]);
    push_long(m, r, 0x000EA2DAu);                    /* 0x0EA2D4 jsr ([$ea2e4,pc,d0.w*4]) */
    if (Bb_0ED85C(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, frame - 8u);                   /* 0x0EA2DC movem.l (a7)+, d0/a0 */
    r->a[0] = rd32(m, frame - 4u);
    r->a[6] = rd32(m, frame);                        /* 0x0EA2E0 unlk a6 ; 0x0EA2E2 rte */
    r->a[7] = frame + 12u;
    return 0;
}

/* ROM 0x0DC7EE: object sprite/anim reset: 0x0D1768, 0x0CD5FE, level-scaled
 * counters in A5+0x6EEE..0x6F40, ~40 object/A5 fields cleared, and a Line-A
 * 0xA01F job copying 0x60 bytes from 0x0DCA6A to palette RAM 0x446A80. */
static int h_0DC7EE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];

    push_long(m, r, 0x000DC7F4u);                    /* 0x0DC7EE jsr $d1768.l */
    h_0D1768(m, r);
    push_long(m, r, 0x000DC7FAu);                    /* 0x0DC7F4 jsr $cd5fe.l */
    h_0CD5FE(m, r);

    wr8(m, a5 + 0x6F1Au, 2u);                        /* 0x0DC7FA move.b #$2, $6f1a(a5) */
    wr16(m, a5 + 0x6F0Cu, rd16(m, a5 + 0x6EEEu));    /* 0x0DC800 move.w $6eee(a5), $6f0c(a5) */
    r->d[0] = 0u;                                    /* 0x0DC806 moveq #$0, d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a5 + 0x6EEEu); /* 0x0DC808 move.w $6eee(a5), d0 */
    r->d[0] = r->d[0] / 3u;                          /* 0x0DC80C divu.l #$3, d0 */
    wr16(m, a5 + 0x6EF2u, (uint16_t)r->d[0]);        /* 0x0DC814 move.w d0, $6ef2(a5) */
    wr8(m, a6 + 1u, (uint8_t)(rd8(m, a6 + 1u) & 0x7Fu)); /* 0x0DC818 bclr.b #$7, $1(a6) */
    wr8(m, a6 + 2u, (uint8_t)(rd8(m, a6 + 2u) | 0x40u)); /* 0x0DC81E bset.b #$6, $2(a6) */
    wr8(m, a6 + 3u, (uint8_t)(rd8(m, a6 + 3u) | 0x80u)); /* 0x0DC824 bset.b #$7, $3(a6) */
    wr8(m, a5 + 0x6F2Cu, 0u);                        /* 0x0DC82A clr.b $6f2c(a5) */
    wr16(m, a5 + 0x6F2Eu, 0u);                       /* 0x0DC82E clr.w $6f2e(a5) */
    wr16(m, a5 + 0x6F30u, 0u);                       /* 0x0DC832 clr.w $6f30(a5) */
    wr16(m, a5 + 0x6F34u, 0u);                       /* 0x0DC836 clr.w $6f34(a5) */
    wr16(m, a5 + 0x6F32u, 0u);                       /* 0x0DC83A clr.w $6f32(a5) */
    wr32(m, a5 + 0x6E98u, 0u);                       /* 0x0DC83E clr.l $6e98(a5) */
    wr32(m, a5 + 0x6E9Cu, 0u);                       /* 0x0DC842 clr.l $6e9c(a5) */
    wr16(m, a5 + 0x6F3Au, rd16(m, a5 + 0x6EEEu));    /* 0x0DC846 move.w $6eee(a5), $6f3a(a5) */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a5 + 0x6EF2u); /* 0x0DC84C move.w $6ef2(a5), d0 */
    wr16(m, a5 + 0x6F3Au, (uint16_t)(rd16(m, a5 + 0x6F3Au) - (uint16_t)r->d[0])); /* 0x0DC850 sub.w d0, $6f3a(a5) */
    wr8(m, a5 + 0x6F3Eu, 0u);                        /* 0x0DC854 clr.b $6f3e(a5) */
    wr8(m, a5 + 0x6F3Fu, 0u);                        /* 0x0DC858 clr.b $6f3f(a5) */
    wr16(m, a6 + 0x60u, 0u);                         /* 0x0DC85C clr.w $60(a6) */
    wr8(m, a6 + 0x62u, 0u);                          /* 0x0DC860 clr.b $62(a6) */
    wr8(m, a6 + 0x63u, 0u);                          /* 0x0DC864 clr.b $63(a6) */
    wr16(m, a6 + 0x66u, 0u);                         /* 0x0DC868 clr.w $66(a6) */
    wr32(m, a6 + 0x68u, 0u);                         /* 0x0DC86C clr.l $68(a6) */
    wr32(m, a6 + 0x6Cu, 0u);                         /* 0x0DC870 clr.l $6c(a6) */
    wr8(m, a5 + 0x6F3Cu, 0u);                        /* 0x0DC874 clr.b $6f3c(a5) */
    wr8(m, a6 + 0x72u, 0u);                          /* 0x0DC878 clr.b $72(a6) */
    wr8(m, a6 + 0x73u, 0u);                          /* 0x0DC87C clr.b $73(a6) */
    wr8(m, a6 + 0x76u, 0u);                          /* 0x0DC880 clr.b $76(a6) */
    wr8(m, a6 + 0x77u, 0u);                          /* 0x0DC884 clr.b $77(a6) */
    wr8(m, a6 + 0x74u, 0u);                          /* 0x0DC888 clr.b $74(a6) */
    wr8(m, a5 + 0x1FBu, 1u);                         /* 0x0DC88C move.b #$1, $1fb(a5) */
    wr8(m, a6 + 0x63u, 0u);                          /* 0x0DC892 clr.b $63(a6) */
    wr16(m, a6 + 0x60u, rd16(m, a5 + 0x6EEEu));      /* 0x0DC896 move.w $6eee(a5), $60(a6) */
    wr16(m, a6 + 0x78u, 0x0140u);                    /* 0x0DC89C move.w #$140, $78(a6) */
    wr16(m, a6 + 0x64u, rd16(m, a6 + 0x78u));        /* 0x0DC8A2 move.w $78(a6), $64(a6) */
    wr16(m, a5 + 0x6F2Eu, rd16(m, a6 + 0x60u));      /* 0x0DC8A8 move.w $60(a6), $6f2e(a5) */
    wr16(m, a5 + 0x6F2Eu, (uint16_t)(rd16(m, a5 + 0x6F2Eu) - 3u)); /* 0x0DC8AE subq.w #$3, $6f2e(a5) */
    wr16(m, a6 + 0x18u, 0x7D7Eu);                    /* 0x0DC8B2 move.w #$7d7e, $18(a6) */
    wr32(m, a5 + 0x6F36u, rd32(m, a5 + 0x272u));     /* 0x0DC8B8 move.l $272(a5), $6f36(a5) */
    wr16(m, a5 + 0x6F40u, rd16(m, a5 - 0x7D60u));    /* 0x0DC8BE move.w -$7d60(a5), $6f40(a5) */

    push_long(m, r, 0x000DCA6Au);                    /* 0x0DC8C4 pea.l $dca6a(pc) */
    push_long(m, r, 0x00446A80u);                    /* 0x0DC8CA pea.l $446a80.l */
    push_word(m, r, 0x0060u);                        /* 0x0DC8D0 move.w #$60, -(a7) */
    push_word(m, r, 4u);                             /* 0x0DC8D4 move.w #$4, -(a7) */
    push_word(m, r, 4u);                             /* 0x0DC8D8 move.w #$4, -(a7) */
    push_word(m, r, 4u);                             /* 0x0DC8DC move.w #$4, -(a7) */
    /* 0x0DC8E0 dc.w $a01f: palette-copy job, resumes at 0x0DC8E4 */
    if (sLineA_a01f(m, r, 0x000DC8E4u) < 0)
        return -1;
    r->a[7] += 0x10u;                                /* 0x0DC8E4 adda.w #$10, a7 */
    r->a[7] += 4u;                                   /* 0x0DC8E8 rts */
    return 0;
}

/* ROM 0x0174B2: take the first free record of a pool (byte 0 bit 7 clear) at
 * the base passed on the stack: clear bytes 0-3/+0xF, store the record pointer
 * in the caller's result slot and the index in its count slot. D0-D2/A0 are
 * saved and restored. Args: ret, +4 result.l, +8 dbra count-1.w, +10 stride.w,
 * +12 base.l. */
static void h_0174B2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t E = r->a[7];
    uint32_t a0 = rd32(m, E + 12u);                  /* 0x0174B6 movea.l $1c(a7), a0 */
    uint16_t d0 = rd16(m, E + 8u);                   /* 0x0174BA move.w $18(a7), d0 */
    uint16_t d1 = rd16(m, E + 10u);                  /* 0x0174BE move.w $1a(a7), d1 */
    uint32_t d2 = 0u;                                /* 0x0174C2 moveq #$0, d2 */

    wr32(m, E - 16u, r->d[0]);                       /* 0x0174B2 movem.l d0-d2/a0,-(a7) */
    wr32(m, E - 12u, r->d[1]);
    wr32(m, E - 8u, r->d[2]);
    wr32(m, E - 4u, r->a[0]);
    r->a[7] = E - 16u;
    for (;;) {
        if ((rd8(m, a0) & 0x80u) == 0u) {            /* 0x0174C4 btst.b #$7, (a0) */
            wr8(m, a0 + 0u, 0u);                     /* 0x0174CA */
            wr8(m, a0 + 1u, 0u);                     /* 0x0174CE */
            wr8(m, a0 + 2u, 0u);                     /* 0x0174D4 */
            wr8(m, a0 + 3u, 0u);                     /* 0x0174DA */
            wr8(m, a0 + 0x0Fu, 0u);                  /* 0x0174E0 */
            wr32(m, E + 4u, a0);                     /* 0x0174E6 move.l a0, $14(a7) */
            wr16(m, E + 8u, (uint16_t)d2);           /* 0x0174EA move.w d2, $18(a7) */
            break;                                   /* 0x0174EE bra $174f8 */
        }
        a0 += (uint32_t)(int32_t)(int16_t)d1;        /* 0x0174F0 adda.w d1, a0 */
        d2 += 1u;                                    /* 0x0174F2 addq.l #$1, d2 */
        d0 = (uint16_t)(d0 - 1u);                    /* 0x0174F4 dbra d0 */
        if (d0 == 0xFFFFu)
            break;
    }
    /* 0x0174F8 movem.l (a7)+, d0-d2/a0 restores every register touched above */
    r->a[7] = E + 4u;                                /* 0x0174FC rts */
}

/* ROM 0x0C8014: allocate the 0x8C effect record for the object passed by the
 * kernel dispatcher, link it back to the object (bit 5 of +2 set on failure),
 * arm its animation script 0x0C36B0 (0x0431AE) and copy +6/+A from the object.
 * Args: ret, +4 cmd.w, +6 y.l, +10 x.l, +14 update fn.l, +18 object.l. */
static int h_0C8014(const f3mem_t *m, f3regs_t *r)
{
    uint32_t E = r->a[7];
    uint32_t sv_d0 = r->d[0], sv_d1 = r->d[1], sv_a0 = r->a[0], sv_a6 = r->a[6];
    uint32_t a0, a6;

    wr32(m, E - 16u, sv_d0);                         /* 0x0C8014 movem.l d0-d1/a0/a6,-(a7) */
    wr32(m, E - 12u, sv_d1);
    wr32(m, E - 8u, sv_a0);
    wr32(m, E - 4u, sv_a6);
    r->a[7] = E - 16u;
    a0 = rd32(m, r->a[7] + 0x22u);                   /* 0x0C8018 movea.l $22(a7), a0 */
    r->a[0] = a0;
    push_long(m, r, r->a[5] - 0x60B8u);              /* 0x0C801C pea.l -$60b8(a5) */
    push_word(m, r, 0x0040u);                        /* 0x0C8020 move.w #$40, -(a7) */
    push_word(m, r, 0x002Bu);                        /* 0x0C8024 move.w #$2b, -(a7) */
    push_long(m, r, 0u);                             /* 0x0C8028 move.l #$0, -(a7) */
    push_long(m, r, 0x000C8034u);                    /* 0x0C802E jsr $174b2.l */
    h_0174B2(m, r);
    a6 = rd32(m, r->a[7]);                           /* 0x0C8034 movea.l (a7), a6 */
    r->a[6] = a6;
    r->a[7] += 0x0Cu;                                /* 0x0C8036 lea $c(a7), a7 */
    if (a6 == 0u) {                                  /* 0x0C803A cmpa.l #$0, a6 ; bne */
        wr8(m, a0 + 2u, (uint8_t)(rd8(m, a0 + 2u) | 0x20u)); /* 0x0C8042 bset.b #$5, $2(a0) */
    } else {
        wr8(m, a6 + 0u, 0x8Cu);                      /* 0x0C804C move.b #$8c, (a6) */
        wr8(m, a6 + 1u, 0u);                         /* 0x0C8050 move.b #$0, $1(a6) */
        wr8(m, a6 + 2u, 0u);                         /* 0x0C8056 move.b #$0, $2(a6) */
        wr16(m, a6 + 4u, 0u);                        /* 0x0C805C move.w #$0, $4(a6) */
        wr16(m, a6 + 0x10u, 0u);                     /* 0x0C8062 move.w #$0, $10(a6) */
        wr16(m, a6 + 0x18u, 0x2828u);                /* 0x0C8068 move.w #$2828, $18(a6) */
        wr16(m, a6 + 0x16u, 0u);                     /* 0x0C806E move.w #$0, $16(a6) */
        wr16(m, a6 + 0x12u, rd16(m, a0 + 0x12u));    /* 0x0C8074 move.w $12(a0), $12(a6) */
        wr16(m, a6 + 0x12u, (uint16_t)(rd16(m, a6 + 0x12u) - 2u)); /* 0x0C807A subq.w #$2, $12(a6) */
        wr8(m, a6 + 0x0Eu, 0xAAu);                   /* 0x0C807E move.b #$aa, $e(a6) */
        wr8(m, a6 + 1u, (uint8_t)(rd8(m, a6 + 1u) | 0x80u)); /* 0x0C8084 bset.b #$7, $1(a6) */
        wr8(m, a6 + 2u, (uint8_t)(rd8(m, a6 + 2u) | 0x40u)); /* 0x0C808A bset.b #$6, $2(a6) */
        wr8(m, a6 + 3u, (uint8_t)(rd8(m, a6 + 3u) | 0x40u)); /* 0x0C8090 bset.b #$6, $3(a6) */
        wr32(m, a6 + 0x38u, 0x000C36B0u);            /* 0x0C8096 move.l #$c36b0, $38(a6) */
        wr16(m, a6 + 0x3Eu, 0xFFFFu);                /* 0x0C809E move.w #$ffff, $3e(a6) */
        wr16(m, a6 + 0x3Cu, 0u);                     /* 0x0C80A4 clr.w $3c(a6) */
        wr32(m, a6 + 0x30u, a0);                     /* 0x0C80A8 move.l a0, $30(a6) */
        wr32(m, a6 + 0x34u, rd32(m, r->a[7] + 0x1Eu)); /* 0x0C80AC move.l $1e(a7), $34(a6) */
        wr8(m, a6 + 0x14u, rd8(m, r->a[7] + 0x15u)); /* 0x0C80B2 move.b $15(a7), $14(a6) */
        wr8(m, a6 + 0x22u, 7u);                      /* 0x0C80B8 move.b #$7, $22(a6) */
        push_long(m, r, a6);                         /* 0x0C80BE pea.l (a6) */
        push_long(m, r, 0x000C80C6u);                /* 0x0C80C0 jsr $431ae.l */
        if (Bb_0431AE(m, r) < 0)
            return -1;
        r->a[7] += 4u;                               /* 0x0C80C6 adda.w #$4, a7 */
        wr32(m, a6 + 6u, rd32(m, r->a[7] + 0x1Au));  /* 0x0C80CA move.l $1a(a7), $6(a6) */
        wr32(m, a6 + 0xAu, rd32(m, r->a[7] + 0x16u)); /* 0x0C80D0 move.l $16(a7), $a(a6) */
        wr16(m, a6 + 0xAu, (uint16_t)(rd16(m, a6 + 0xAu) - 0x24u)); /* 0x0C80D6 subi.w #$24, $a(a6) */
    }
    r->d[0] = sv_d0;                                 /* 0x0C80DC movem.l (a7)+, d0-d1/a0/a6 */
    r->d[1] = sv_d1;
    r->a[0] = sv_a0;
    r->a[6] = sv_a6;
    r->a[7] = E + 4u;                                /* 0x0C80E0 rts */
    return 0;
}

/* ROM 0x042694: kernel command dispatcher: push the descriptor's extra words,
 * hand (a1[0]=update fn, a1[1]=handler) the command with the two longs and the
 * object, call the handler and restore D0-D4/A0-A2/A6. */
static int sDispatch(const f3mem_t *m, f3regs_t *r)
{
    f3regs_t saved = *r;
    uint32_t sp = r->a[7];
    uint16_t command;
    uint32_t descriptor;

    push_movem(m, r, 0x471Fu);                       /* 0x042694 movem.l d0-d4/a0-a2/a6,-(a7) */
    r->a[6] = rd32(m, sp + 6u);                      /* 0x042698 movea.l $2a(a7), a6 */
    command = rd16(m, sp + 4u);                      /* 0x04269C move.w $28(a7), d0 */
    r->d[0] = set_word(r->d[0], command);
    descriptor = 0x0426DEu + (uint32_t)((int32_t)(int16_t)command * 8); /* 0x0426A0 lea $426de(pc,d0.w), a0 */
    r->a[1] = rd32(m, descriptor);                   /* 0x0426A4 movea.l (a0)+, a1 */
    r->a[0] = descriptor + 4u;
    r->d[1] = rd32(m, sp + 14u);                     /* 0x0426A6 move.l $32(a7), d1 */
    r->d[2] = rd32(m, sp + 10u);                     /* 0x0426AA move.l $2e(a7), d2 */
    uint32_t extra = sp + 20u;                       /* 0x0426AE lea $36(a7), a2 */
    uint16_t count = rd16(m, sp + 18u);              /* 0x0426B6 move.w (a2)+, d3 */
    r->a[2] = extra;
    for (unsigned i = count; i != 0u; --i)           /* 0x0426B8-0x0426C4 */
        push_word(m, r, rd16(m, extra + (i - 1u) * 2u));
    r->d[3] = set_word(r->d[3], 0xFFFFu);
    r->d[4] = set_word(r->d[4], (uint16_t)(18u + 2u * count)); /* 0x0426B2 move.w #$12, d4 */
    push_long(m, r, r->a[6]);                        /* 0x0426C8 */
    push_long(m, r, r->a[1]);                        /* 0x0426CA */
    push_long(m, r, r->d[1]);                        /* 0x0426CC */
    push_long(m, r, r->d[2]);                        /* 0x0426CE */
    push_word(m, r, command);                        /* 0x0426D0 */
    push_long(m, r, 0x0426D6u);                      /* 0x0426D2 jsr ([a0]) */
    if (rd32(m, r->a[0]) != 0x000C8014u)
        return -1;
    if (h_0C8014(m, r) < 0)
        return -1;
    r->a[7] += (r->d[4] & 0xFFFFu);                  /* 0x0426D6 adda.w d4, a7 */
    for (unsigned i = 0; i < 5; ++i)                 /* 0x0426D8 movem.l (a7)+ */
        r->d[i] = saved.d[i];
    for (unsigned i = 0; i < 3; ++i)
        r->a[i] = saved.a[i];
    r->a[6] = saved.a[6];
    r->a[7] = sp + 4u;                               /* 0x0426DC rts */
    return 0;
}

int Bb_0DD06C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    wr8(m, a6 + 3u, (uint8_t)(rd8(m, a6 + 3u) | 0x40u)); /* 0x0DD06C bset.b #$6, $3(a6) */
    wr8(m, a6 + 2u, (uint8_t)(rd8(m, a6 + 2u) | 0x40u)); /* 0x0DD072 bset.b #$6, $2(a6) */
    wr8(m, a6 + 1u, (uint8_t)(rd8(m, a6 + 1u) | 0x80u)); /* 0x0DD078 bset.b #$7, $1(a6) */
    wr8(m, a6 + 0u, (uint8_t)(rd8(m, a6 + 0u) | 0x04u)); /* 0x0DD07E bset.b #$2, (a6) */
    push_long(m, r, 0x000DD086u);                    /* 0x0DD082 bsr.w $dc7ee */
    if (h_0DC7EE(m, r) < 0)
        return -1;

    wr16(m, a6 + 6u, 0xFF98u);                       /* 0x0DD086 move.w #$ff98, $6(a6) */
    wr16(m, a6 + 0x0Au, 0x00B0u);                    /* 0x0DD08C move.w #$b0, $a(a6) */
    wr32(m, a6 + 0x22u, 0x000DC5ECu);                /* 0x0DD092 move.l #$dc5ec, $22(a6) */
    wr32(m, a6 + 0x26u, 0x000DC684u);                /* 0x0DD09A move.l #$dc684, $26(a6) */
    wr32(m, a6 + 0x2Au, rd32(m, a6 + 0x26u));        /* 0x0DD0A2 move.l $26(a6), $2a(a6) */
    wr16(m, a6 + 0x2Eu, 0u);                         /* 0x0DD0A8 clr.w $2e(a6) */
    wr8(m, a6 + 2u, (uint8_t)(rd8(m, a6 + 2u) & 0xDFu)); /* 0x0DD0AC bclr.b #$5, $2(a6) */

    push_word(m, r, 0u);                             /* 0x0DD0B2 move.w #$0, -(a7) */
    push_long(m, r, rd32(m, a6 + 6u));               /* 0x0DD0B6 move.l $6(a6), -(a7) */
    push_long(m, r, rd32(m, a6 + 0x0Au));            /* 0x0DD0BA move.l $a(a6), -(a7) */
    push_long(m, r, a6);                             /* 0x0DD0BE pea.l (a6) */
    push_word(m, r, 0x005Bu);                        /* 0x0DD0C0 move.w #$5b, -(a7) */
    push_long(m, r, 0x000DD0CAu);                    /* 0x0DD0C4 jsr $42694.l */
    if (sDispatch(m, r) < 0)
        return -1;
    r->a[7] += 0x10u;                                /* 0x0DD0CA lea.l $10(a7), a7 */
    wr8(m, a6 + 0x73u, (uint8_t)(rd8(m, a6 + 0x73u) + 1u)); /* 0x0DD0CE addq.b #$1, $73(a6) */
    r->a[7] += 4u;                                   /* 0x0DD0D2 rts */
    return 0;
}
