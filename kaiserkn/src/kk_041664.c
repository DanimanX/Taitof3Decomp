/* ROM 0x041664: set up the stage-transition sky/globe layer, decompress tiles, and zoom it into position. */
#include "kk_auto.h"

static int yield_041664(const f3mem_t *m, f3regs_t *r, uint16_t frames, uint32_t resume)
{
    push_word(m, r, frames);
    push_long(m, r, resume);
    r->pc = 0x000A86u;
    return 0;
}

/* ROM 0x040E46: queue palette upload via Kk_0027FA (yields via 0x000A86 if all 16 DMA slots are full). */
static int sKk_040E46(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc)
{
    push_long(m, r, ret_pc);
    push_long(m, r, 0x00040E4Au);                                  /* 0x040E46 jsr $27fa.w */
    if (Kk_0027FA(m, r) != 0)
        return -1;
    if ((uint16_t)r->d[1] == 0xFFFFu) {                            /* 0x040E4A beq.b $40e58 */
        /* 0x040E4C (no capture reaches it yet, not counted) */
        return -1;
    }
    r->a[7] += 4u;                                                 /* 0x040E58 rts */
    return 0;
}

int Kk_041664(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x041664u: goto L_041664;
    case 0x041714u: goto L_041714;
    case 0x04172Au: goto L_04172A;
    case 0x041834u: goto L_041834;
    case 0x041932u: goto L_041932;
    case 0x041972u: goto L_041972;
    case 0x04198Cu: goto L_04198C;
    default: return -1;
    }

L_041664:
    /* 0x041664 link.w a6, #$ff50 */
    push_long(m, r, r->a[6]);
    r->a[6] = r->a[7];
    r->a[7] = (uint32_t)(r->a[7] + (uint32_t)(int32_t)(int16_t)0xFF50u);

    wr8(m, r->a[6] - 0x10u, 0x00u);                                /* 0x041668 sf.b -$10(a6) */
    {
        uint16_t d2w = rd16(m, a5 + 0x45AEu);                      /* 0x04166C move.w $45ae(a5),d2 */
        r->d[2] = set_word(r->d[2], d2w);
        int16_t idx = (int16_t)d2w;

        uint32_t d0 = (uint32_t)rd16(m, 0x00041636u + (uint32_t)(idx * 4)); /* 0x041670..0x041672 */
        d0 = (d0 << 16);                                           /* 0x041676 swap d0 */
        d0 = (uint32_t)((int32_t)d0 << 3);                         /* 0x041678 asl.l #$3,d0 */
        wr32(m, r->a[6] - 0x2Cu, d0);                              /* 0x04167A move.l d0,-$2c(a6) */

        d0 = (uint32_t)rd16(m, 0x00041634u + (uint32_t)(idx * 4)); /* 0x04167E..0x041680 */
        d0 = (d0 << 16);                                           /* 0x041684 swap d0 */
        uint32_t d1 = (uint32_t)(0u - d0) & 0x001F0000u;           /* 0x041686..0x04168A */
        wr32(m, a5 - 0x7EC4u, d1);                                 /* 0x041690 move.l d1,-$7ec4(a5) */
        wr32(m, r->a[6] - 0x40u, d1);                              /* 0x041694 move.l d1,-$40(a6) */
        d1 = (d1 >> 16) | (d1 << 16);                              /* 0x041698 swap d1 */
        wr16(m, r->a[6] - 0x20u, (uint16_t)d1);                    /* 0x04169A move.w d1,-$20(a6) */

        int16_t sw = (int16_t)(d0 >> 16);                          /* 0x04169E swap d0 */
        sw = (int16_t)(0 - sw);                                    /* 0x0416A0 neg.w d0 */
        sw = (int16_t)(sw >> 5);                                   /* 0x0416A2 asr.w #$5,d0 */
        int32_t sl = (int32_t)sw;                                  /* 0x0416A4 ext.l d0 */
        if (sl >= 0) {                                             /* 0x0416A6 bmi.b $416b0 */
            /* 0x0416A8 (no capture reaches it yet, not counted) */
            uint32_t u = (uint32_t)sl;
            uint16_t q = (uint16_t)(u / 10u);
            uint16_t rem = (uint16_t)(u % 10u);
            d0 = ((uint32_t)rem << 16) | q;                        /* 0x0416A8 divu.w #$a,d0 */
            d0 = (d0 >> 16) | (d0 << 16);                          /* 0x0416AC swap d0 */
        } else {
            uint32_t u = (uint32_t)(0 - sl);                       /* 0x0416B0 neg.l d0 */
            uint16_t q = (uint16_t)(u / 10u);
            uint16_t rem = (uint16_t)(u % 10u);                    /* 0x0416B2 divu.w #$a,d0 */
            d0 = ((uint32_t)rem << 16) | q;
            d0 = (d0 >> 16) | (d0 << 16);                          /* 0x0416B6 swap d0 */
            uint16_t dw = (uint16_t)(0 - (int16_t)d0);             /* 0x0416B8 neg.w d0 */
            dw = (uint16_t)(dw + 0x000Au);                         /* 0x0416BA addi.w #$a,d0 */
            d0 = set_word(d0, dw);
        }
        r->d[0] = d0;
        r->d[1] = d1;
        wr16(m, r->a[6] - 0x3Au, (uint16_t)d0);                    /* 0x0416BE move.w d0,-$3a(a6) */
        wr16(m, r->a[6] - 0x3Cu, 0x0000u);                         /* 0x0416C2 clr.w -$3c(a6) */
    }

    wr8(m, a5 + 0x40E8u, 0x50u);                                   /* 0x0416C6 move.b #$50,$40e8(a5) */
    r->d[0] = 0x0C00001Fu;                                         /* 0x0416CC move.l #$c00001f,d0 */
    r->a[0] = 0x0003F02Cu;                                         /* 0x0416D2 lea.l $3f02c(pc),a0 */
    if (sKk_040E46(m, r, 0x000416DAu) < 0)                         /* 0x0416D6 jsr $40e46(pc) */
        return -1;

    {
        uint16_t d6w = rd16(m, r->a[6] - 0x3Au);                   /* 0x0416DA move.w -$3a(a6),d6 */
        uint16_t d7w = 0x000Au;                                    /* 0x0416DE moveq #$a,d7 */
        uint32_t a2 = 0x00612E08u;                                 /* 0x0416E0 lea.l $612e08.l,a2 */
        r->d[6] = set_word(r->d[6], d6w);
        r->d[7] = 0x0000000Au;
        r->a[2] = a2;

        for (;;) {
            push_word(m, r, 0xC4C0u);                              /* 0x0416E6 move.w #$c4c0,-(a7) */
            push_long(m, r, r->a[2]);                              /* 0x0416EA move.l a2,-(a7) */
            uint32_t src = rd32(m, 0x0004160Cu + (uint32_t)((int16_t)r->d[6] * 4)); /* 0x0416EC */
            push_long(m, r, src);
            push_long(m, r, 0x000416F6u);                          /* 0x0416F2 jsr $3fbe.w */
            if (Kk_003FBE(m, r) != 0)
                return -1;
            r->a[7] += 10u;                                        /* 0x0416F6 adda.l #$a,a7 */

            d6w = (uint16_t)(r->d[6] + 1u);                        /* 0x0416FC addq.w #$1,d6 */
            if (d6w >= 0x000Au) {                                  /* 0x0416FE..0x041702 bcs.b $41706 */
                r->d[6] = 0u;                                      /* 0x041704 moveq #$0,d6 */
            } else {
                r->d[6] = set_word(r->d[6], d6w);
            }
            r->a[2] += 8u;                                         /* 0x041706 addq.l #$8,a2 */
            d7w = (uint16_t)(d7w - 1u);                            /* 0x041708 dbra d7,$416e6 */
            r->d[7] = set_word(r->d[7], d7w);
            if (d7w == 0xFFFFu)
                break;
        }
    }
    return yield_041664(m, r, 0x0001u, 0x00041714u);               /* 0x04170C..0x041710 */

L_041714:
    r->a[7] += 2u;                                                 /* 0x041714 addq.l #$2,a7 */
    wr8(m, a5 + 0x40E8u, 0x70u);                                   /* 0x041716 move.b #$70,$40e8(a5) */
    wr32(m, a5 + 0x4568u, 0x00000000u);                            /* 0x04171C clr.l $4568(a5) */
    goto L_04172C;                                                 /* 0x041720 bra.b $4172c */

L_04172A:
    r->a[7] += 2u;                                                 /* 0x04172A addq.l #$2,a7 */
L_04172C:
    {
        int32_t d1 = (int32_t)rd32(m, a5 + 0x4568u);               /* 0x04172C move.l $4568(a5),d1 */
        int32_t d0 = 0x07400000 - d1;                              /* 0x041730..0x041736 */
        d0 >>= 4;                                                  /* 0x041738 asr.l #$4,d0 */
        d1 += d0;                                                  /* 0x04173A add.l d0,d1 */
        if (d1 > 0x07000000) {                                     /* 0x04173C..0x041742 */
            d1 = 0x07000000;                                       /* 0x041744 move.l #$7000000,d1 */
        }
        wr32(m, a5 + 0x4568u, (uint32_t)d1);                       /* 0x04174A move.l d1,$4568(a5) */

        d1 = (int32_t)rd32(m, r->a[6] - 0x2Cu);                    /* 0x04174E move.l -$2c(a6),d1 */
        if (d1 != 0) {                                             /* 0x041752 beq.b $41792 */
            if (d1 > 0) {                                          /* 0x041754 bmi.b $4177e */
                d0 = (int32_t)0xFFF00000u - d1;                    /* 0x041756..0x04175C */
                d0 >>= 4;                                          /* 0x04175E asr.l #$4,d0 */
                if (rd16(m, a5 + 0x45AEu) == 0x000Bu && d0 < (int32_t)0xFFE40000u) { /* 0x041760..0x04176E */
                    /* 0x041770 (no capture reaches it yet, not counted) */
                    d0 = (int32_t)0xFFE40000u;
                }
                d1 += d0;                                          /* 0x041776 add.l d0,d1 */
                if (d1 < 0)                                        /* 0x041778 bpl.b $4178e */
                    d1 = 0;                                        /* 0x04177A moveq #$0,d1 */
            } else {
                /* 0x04177E (no capture reaches it yet, not counted) */
                d0 = 0x00100000 - d1;
                d0 >>= 4;
                d1 += d0;
                if (d1 >= 0)
                    d1 = 0;
            }
            wr32(m, r->a[6] - 0x2Cu, (uint32_t)d1);                /* 0x04178E move.l d1,-$2c(a6) */
        }
        r->d[0] = (uint32_t)d0;
        r->d[1] = (uint32_t)d1;
    }

    wr32(m, a5 - 0x7EC4u, (uint32_t)(rd32(m, a5 - 0x7EC4u) - 0x3000u)); /* 0x041792 subi.l #$3000,-$7ec4(a5) */
    push_long(m, r, 0x0004179Eu);                                  /* 0x04179A jsr $419ac(pc) */
    if (Kk_0419AC(m, r) != 0)
        return -1;
    push_long(m, r, 0x000417A2u);                                  /* 0x04179E jsr $41ba6(pc) */
    if (Kk_041BA6(m, r) != 0)
        return -1;

    if (rd32(m, a5 + 0x4568u) != 0x07000000u || rd8(m, a5 + 0x4562u) != 0x01u) { /* 0x0417A2..0x0417B4 */
        return yield_041664(m, r, 0x0001u, 0x0004172Au);           /* 0x041722..0x041726 */
    }
    /* 0x0417B8 (no capture reaches it yet, not counted) */
    return -1;

L_041834:
    /* 0x041834 (no capture reaches it yet, not counted) */
    return -1;

L_041932:
    /* 0x041932 (no capture reaches it yet, not counted) */
    return -1;

L_041972:
    /* 0x041972 (no capture reaches it yet, not counted) */
    return -1;

L_04198C:
    /* 0x04198C (no capture reaches it yet, not counted) */
    return -1;
}
