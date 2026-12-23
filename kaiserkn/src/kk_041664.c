/* ROM 0x041664: set up the stage-transition sky/globe layer, decompress tiles, and zoom it into position. */
/* DATA 0x04160C-0x041633: 10 text pointers, read by move.l ($4160c,pc,d6.w*4),-(a7) at 0x0416EC and 0x041BFA (after the jsr $cfe at 0x041608, which never returns) */
/* DATA 0x041634-0x041663: x,y word pairs, read by ($41634,pc,d0.w*4) at 0x0417C6 and 0x0417DA */
#include "kk_auto.h"

static int yield_041664(const f3mem_t *m, f3regs_t *r, uint16_t frames, uint32_t resume)
{
    push_word(m, r, frames);
    push_long(m, r, resume);
    r->pc = 0x000A86u;
    return 0;
}

/* ROM 0x040E46: queue a palette upload (0x0027FA). While all 16 DMA slots are used the task waits one frame and tries again: it
 * leaves with r->pc = 0x000A86 and goes on at 0x040E54. Otherwise r->pc = the return address. */
static int queue_040E46(const f3mem_t *m, f3regs_t *r)
{
    int free_slot = 0;
    for (uint32_t i = 0; i < 16u; i++)
        free_slot |= rd32(m, r->a[5] - 0x028Cu + i * 0x12u) == 0u;
    push_long(m, r, 0x00040E4Au);                                       /* 0x040E46 jsr $27fa.w */
    if (Kk_0027FA(m, r) < 0) return -1;
    if (!free_slot) {                                                   /* 0x040E4A beq.b $40e58 */
        push_word(m, r, 1u);                                            /* 0x040E4C move.w #$1, -(a7) */
        push_long(m, r, 0x00040E54u);                                   /* 0x040E50 jsr $a86.w */
        r->pc = 0x000A86u;
        return 0;
    }
    r->pc = rd32(m, r->a[7]);                                           /* 0x040E58 rts */
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x096D0A: gate sound-command dispatch on A5+0x1398 bit 7 or A5+0x3156 bit 6, tailing into Kk_096D1A. */
static int sound_096D0A(const f3mem_t *m, f3regs_t *r)
{
    if ((int8_t)rd8(m, r->a[5] + 0x1398u) < 0 || (rd8(m, r->a[5] + 0x3156u) & 0x40u) != 0u)
        return Kk_096D1A(m, r);
    r->a[7] += 4u;
    return 0;
}

/* 68020 divu.w/divs.w: quotient in the low word, remainder in the high word; returns 1 (register kept) on overflow. */
static int divu_w(uint32_t *d, uint16_t by)
{
    uint32_t q = *d / by;
    if (q > 0xFFFFu) return 1;
    *d = ((*d % by) << 16) | q;
    return 0;
}

static int divs_w(uint32_t *d, uint16_t by)
{
    int64_t n = (int32_t)*d, q = n / (int16_t)by;
    if (q < -32768 || q > 32767) return 1;
    *d = ((uint32_t)(n % (int16_t)by) << 16) | (uint16_t)q;
    return 0;
}

int Kk_041664(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x00040E54u:                                                   /* the frame of the wait for a DMA slot is over */
        r->a[7] += 2u;                                                  /* 0x040E54 addq.l #$2, a7 ; 0x040E56 bra.b $40e46 */
        if (queue_040E46(m, r) < 0) return -1;
        switch (r->pc) {
        case 0x000416DAu:
            return Kk_041664(m, r);
        default:                                                        /* yielded, or $40e46 called from another place */
            return 0;
        }
    case 0x041664u: goto L_041664;
    case 0x0416DAu: goto L_0416DA;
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
            uint32_t u = (uint32_t)sl;
            uint16_t q = (uint16_t)(u / 10u);
            uint16_t rem = (uint16_t)(u % 10u);
            d0 = ((uint32_t)rem << 16) | q;                        /* 0x0416A8 divu.w #$a,d0 */
            d0 = (d0 >> 16) | (d0 << 16);                          /* 0x0416AC swap d0; 0x0416AE bra.b $416be */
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
    push_long(m, r, 0x000416DAu);                                  /* 0x0416D6 jsr $40e46(pc) */
    if (queue_040E46(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
L_0416DA:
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
    r->a[7] += 2u;                                                      /* 0x041714 addq.l #2,a7 */
    wr8(m, r->a[5] + 0x40E8u, 0x70u);                                   /* 0x041716 move.b #$70,$40e8(a5) */
    wr32(m, r->a[5] + 0x4568u, 0u);                                     /* 0x04171C clr.l $4568(a5) */
    goto L_04172C;                                                      /* 0x041720 bra $4172c */
L_041722:
    push_word(m, r, 0x0001u);                                           /* 0x041722 move.w #$1,-(a7) */
    push_long(m, r, 0x0004172Au); r->pc = 0x00000A86u; return 0;        /* 0x041726 jsr $a86.w */
L_04172A:
    r->a[7] += 2u;                                                      /* 0x04172A addq.l #2,a7 */
L_04172C:
    r->d[1] = rd32(m, r->a[5] + 0x4568u);                               /* 0x04172C move.l $4568(a5),d1 */
    r->d[0] = 0x07400000u;                                              /* 0x041730 move.l #$7400000,d0 */
    r->d[0] = r->d[0] - r->d[1];                                        /* 0x041736 sub.l d1,d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 4);                        /* 0x041738 asr.l #4,d0 */
    r->d[1] = r->d[1] + r->d[0];                                        /* 0x04173A add.l d0,d1 */
    if ((int32_t)r->d[1] <= (int32_t)0x07000000u) goto L_04174A;        /* 0x04173C cmpi.l #$7000000,d1; 0x041742 ble $4174a */
    r->d[1] = 0x07000000u;                                              /* 0x041744 move.l #$7000000,d1 */
L_04174A:
    wr32(m, r->a[5] + 0x4568u, r->d[1]);                                /* 0x04174A move.l d1,$4568(a5) */
    r->d[1] = rd32(m, r->a[6] - 0x2Cu);                                 /* 0x04174E move.l -$2c(a6),d1 */
    if (r->d[1] == 0u) goto L_041792;                                   /* 0x041752 beq $41792 */
    if ((int32_t)r->d[1] < 0) goto L_04177E;                            /* 0x041754 bmi $4177e */
    r->d[0] = 0xFFF00000u;                                              /* 0x041756 move.l #$fff00000,d0 */
    r->d[0] = r->d[0] - r->d[1];                                        /* 0x04175C sub.l d1,d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 4);                        /* 0x04175E asr.l #4,d0 */
    if (rd16(m, r->a[5] + 0x45AEu) != 0x000Bu) goto L_041776;           /* 0x041760 cmpi.w #$b,$45ae(a5); 0x041766 bne $41776 */
    if ((int32_t)r->d[0] >= (int32_t)0xFFE40000u) goto L_041776;        /* 0x041768 cmpi.l #$ffe40000,d0; 0x04176E bge $41776 */
    r->d[0] = 0xFFE40000u;                                              /* 0x041770 move.l #$ffe40000,d0 */
L_041776:
    r->d[1] = r->d[1] + r->d[0];                                        /* 0x041776 add.l d0,d1 */
    if ((int32_t)r->d[1] >= 0) goto L_04178E;                           /* 0x041778 bpl $4178e */
    r->d[1] = 0u;                                                       /* 0x04177A moveq #$0,d1 */
    goto L_04178E;                                                      /* 0x04177C bra $4178e */
L_04177E:
    r->d[0] = 0x00100000u;                                              /* 0x04177E move.l #$100000,d0 */
    r->d[0] = r->d[0] - r->d[1];                                        /* 0x041784 sub.l d1,d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 4);                        /* 0x041786 asr.l #4,d0 */
    r->d[1] = r->d[1] + r->d[0];                                        /* 0x041788 add.l d0,d1 */
    if ((int32_t)r->d[1] < 0) goto L_04178E;                            /* 0x04178A bmi $4178e */
    r->d[1] = 0u;                                                       /* 0x04178C moveq #$0,d1 */
L_04178E:
    wr32(m, r->a[6] - 0x2Cu, r->d[1]);                                  /* 0x04178E move.l d1,-$2c(a6) */
L_041792:
    wr32(m, r->a[5] - 0x7EC4u, rd32(m, r->a[5] - 0x7EC4u) - 0x00003000u); /* 0x041792 subi.l #$3000,-$7ec4(a5) */
    push_long(m, r, 0x0004179Eu); if (Kk_0419AC(m, r) < 0) return -1;   /* 0x04179A jsr $419ac(pc) */
    push_long(m, r, 0x000417A2u); if (Kk_041BA6(m, r) < 0) return -1;   /* 0x04179E jsr $41ba6(pc) */
    if (rd32(m, r->a[5] + 0x4568u) != 0x07000000u) goto L_041722;       /* 0x0417A2 cmpi.l #$7000000,$4568(a5); 0x0417AA bne $41722 */
    if (rd8(m, r->a[5] + 0x4562u) != 0x01u) goto L_041722;              /* 0x0417AE cmpi.b #$1,$4562(a5); 0x0417B4 bne $41722 */
    r->d[2] = 0u;                                                       /* 0x0417B8 moveq #$0,d2 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[6] - 0x20u));              /* 0x0417BA move.w -$20(a6),d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] - rd16(m, r->a[5] - 0x7EC4u))); /* 0x0417BE sub.w -$7ec4(a5),d2 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x45AEu));            /* 0x0417C2 move.w $45ae(a5),d0 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + rd16(m, 0x00041634u + (uint32_t)(int32_t)(int16_t)r->d[0] * 4u))); /* 0x0417C6 add.w ($41634,d0.w*4),d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + 0x00A0u)); /* 0x0417CC addi.w #$a0,d2 */
    (void)divu_w(&r->d[2], 0x0140u);                                    /* 0x0417D0 divu.w #$140,d2 */
    r->d[2] = (r->d[2] >> 16) | (r->d[2] << 16);                        /* 0x0417D4 swap d2 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[5] + 0x45ACu));            /* 0x0417D6 move.w $45ac(a5),d1 */
    r->d[1] = set_word(r->d[1], rd16(m, 0x00041634u + (uint32_t)(int32_t)(int16_t)r->d[1] * 4u)); /* 0x0417DA move.w ($41634,d1.w*4),d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 0x00A0u)); /* 0x0417E0 addi.w #$a0,d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[1]);                     /* 0x0417E4 move.w d1,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - (uint16_t)r->d[2])); /* 0x0417E6 sub.w d2,d0 */
    if ((int16_t)(uint16_t)r->d[0] < 0) goto L_0417FA;                  /* 0x0417E8 bmi $417fa */
    if ((int16_t)r->d[0] <= 160) goto L_041808;                         /* 0x0417EA cmpi.w #$a0,d0; 0x0417EE ble $41808 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + 0x0140u)); /* 0x0417F0 addi.w #$140,d2 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[1]);                     /* 0x0417F4 move.w d1,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - (uint16_t)r->d[2])); /* 0x0417F6 sub.w d2,d0 */
    goto L_041808;                                                      /* 0x0417F8 bra $41808 */
L_0417FA:
    if ((int16_t)r->d[0] >= -160) goto L_041808;                        /* 0x0417FA cmpi.w #$ff60,d0; 0x0417FE bge $41808 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] - 0x0140u)); /* 0x041800 subi.w #$140,d2 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[1]);                     /* 0x041804 move.w d1,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - (uint16_t)r->d[2])); /* 0x041806 sub.w d2,d0 */
L_041808:
    r->d[6] = set_word(r->d[6], rd16(m, r->a[5] - 0x7EC4u));            /* 0x041808 move.w -$7ec4(a5),d6 */
    r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] - (uint16_t)r->d[0])); /* 0x04180C sub.w d0,d6 */
    r->d[6] = (r->d[6] >> 16) | (r->d[6] << 16);                        /* 0x04180E swap d6 */
    r->d[6] = set_word(r->d[6], 0u);                                    /* 0x041810 clr.w d6 */
    r->d[7] = set_word(r->d[7], rd16(m, r->a[5] + 0x45ACu));            /* 0x041812 move.w $45ac(a5),d7 */
    r->d[7] = set_word(r->d[7], rd16(m, 0x00041636u + (uint32_t)(int32_t)(int16_t)r->d[7] * 4u)); /* 0x041816 move.w ($41636,d7.w*4),d7 */
    r->d[7] = (r->d[7] >> 16) | (r->d[7] << 16);                        /* 0x04181C swap d7 */
    r->d[7] = set_word(r->d[7], 0u);                                    /* 0x04181E clr.w d7 */
    r->d[7] = r->d[7] << 3;                                             /* 0x041820 asl.l #3,d7 */
    r->d[3] = 0u;                                                       /* 0x041822 moveq #$0,d3 */
    r->d[4] = 0xFFFFD000u;                                              /* 0x041824 move.l #$ffffd000,d4 */
    r->d[5] = 0u;                                                       /* 0x04182A moveq #$0,d5 */
L_04182C:
    push_word(m, r, 0x0001u);                                           /* 0x04182C move.w #$1,-(a7) */
    push_long(m, r, 0x00041834u); r->pc = 0x00000A86u; return 0;        /* 0x041830 jsr $a86.w */
L_041834:
    r->a[7] += 2u;                                                      /* 0x041834 addq.l #2,a7 */
    if (rd8(m, r->a[5] + 0x4562u) >= 0x03u) goto L_041922;              /* 0x041836 cmpi.b #$3,$4562(a5); 0x04183C bcc $41922 */
    r->d[0] = r->d[6];                                                  /* 0x041840 move.l d6,d0 */
    r->d[1] = rd32(m, r->a[5] - 0x7EC4u);                               /* 0x041842 move.l -$7ec4(a5),d1 */
    r->d[0] = r->d[0] - r->d[1];                                        /* 0x041846 sub.l d1,d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 4);                        /* 0x041848 asr.l #4,d0 */
    if ((int32_t)r->d[0] < 0) goto L_041856;                            /* 0x04184A bmi $41856 */
    if ((int32_t)r->d[0] <= (int32_t)r->d[4]) goto L_041860;            /* 0x04184C cmp.l d4,d0; 0x04184E ble $41860 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 5);                        /* 0x041850 asr.l #5,d0 */
    r->d[4] = r->d[4] + r->d[0];                                        /* 0x041852 add.l d0,d4 */
    goto L_041862;                                                      /* 0x041854 bra $41862 */
L_041856:
    if ((int32_t)r->d[0] >= (int32_t)r->d[4]) goto L_041860;            /* 0x041856 cmp.l d4,d0; 0x041858 bge $41860 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 5);                        /* 0x04185A asr.l #5,d0 */
    r->d[4] = r->d[4] + r->d[0];                                        /* 0x04185C add.l d0,d4 */
    goto L_041862;                                                      /* 0x04185E bra $41862 */
L_041860:
    r->d[4] = r->d[0];                                                  /* 0x041860 move.l d0,d4 */
L_041862:
    wr32(m, r->a[5] - 0x7EC4u, rd32(m, r->a[5] - 0x7EC4u) + r->d[4]);   /* 0x041862 add.l d4,-$7ec4(a5) */
    r->d[0] = r->d[7];                                                  /* 0x041866 move.l d7,d0 */
    r->d[1] = rd32(m, r->a[6] - 0x2Cu);                                 /* 0x041868 move.l -$2c(a6),d1 */
    r->d[0] = r->d[0] - r->d[1];                                        /* 0x04186C sub.l d1,d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 4);                        /* 0x04186E asr.l #4,d0 */
    if ((int32_t)r->d[0] < 0) goto L_04187C;                            /* 0x041870 bmi $4187c */
    if ((int32_t)r->d[0] <= (int32_t)r->d[5]) goto L_041886;            /* 0x041872 cmp.l d5,d0; 0x041874 ble $41886 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 5);                        /* 0x041876 asr.l #5,d0 */
    r->d[5] = r->d[5] + r->d[0];                                        /* 0x041878 add.l d0,d5 */
    goto L_041888;                                                      /* 0x04187A bra $41888 */
L_04187C:
    if ((int32_t)r->d[0] >= (int32_t)r->d[5]) goto L_041886;            /* 0x04187C cmp.l d5,d0; 0x04187E bge $41886 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 5);                        /* 0x041880 asr.l #5,d0 */
    r->d[5] = r->d[5] + r->d[0];                                        /* 0x041882 add.l d0,d5 */
    goto L_041888;                                                      /* 0x041884 bra $41888 */
L_041886:
    r->d[5] = r->d[0];                                                  /* 0x041886 move.l d0,d5 */
L_041888:
    wr32(m, r->a[6] - 0x2Cu, rd32(m, r->a[6] - 0x2Cu) + r->d[5]);       /* 0x041888 add.l d5,-$2c(a6) */
    if (rd16(m, r->a[5] + 0x45ACu) != 0x000Bu) goto L_0418B8;           /* 0x04188C cmpi.w #$b,$45ac(a5); 0x041892 bne $418b8 */
    r->d[0] = r->d[6];                                                  /* 0x041894 move.l d6,d0 */
    r->d[0] = r->d[0] - rd32(m, r->a[5] - 0x7EC4u);                     /* 0x041896 sub.l -$7ec4(a5),d0 */
    if ((int32_t)r->d[0] >= 0) goto L_04189E;                           /* 0x04189A bpl $4189e */
    r->d[0] = 0u - r->d[0];                                             /* 0x04189C neg.l d0 */
L_04189E:
    if (r->d[0] > 0x00700000u) goto L_0418E2;                           /* 0x04189E cmpi.l #$700000,d0; 0x0418A4 bhi $418e2 */
    r->d[0] = r->d[7];                                                  /* 0x0418A6 move.l d7,d0 */
    r->d[0] = r->d[0] - rd32(m, r->a[6] - 0x2Cu);                       /* 0x0418A8 sub.l -$2c(a6),d0 */
    if ((int32_t)r->d[0] >= 0) goto L_0418B0;                           /* 0x0418AC bpl $418b0 */
    r->d[0] = 0u - r->d[0];                                             /* 0x0418AE neg.l d0 */
L_0418B0:
    if (r->d[0] > 0x03800000u) goto L_0418E2;                           /* 0x0418B0 cmpi.l #$3800000,d0; 0x0418B6 bhi $418e2 */
L_0418B8:
    r->d[3] = r->d[3] + 0x00005000u;                                    /* 0x0418B8 addi.l #$5000,d3 */
    if (r->d[3] < 0x00180000u) goto L_0418CC;                           /* 0x0418BE cmpi.l #$180000,d3; 0x0418C4 bcs $418cc */
    r->d[3] = 0x00180000u;                                              /* 0x0418C6 move.l #$180000,d3 */
L_0418CC:
    wr32(m, r->a[5] + 0x4568u, rd32(m, r->a[5] + 0x4568u) - r->d[3]);   /* 0x0418CC sub.l d3,$4568(a5) */
    if ((int32_t)rd32(m, r->a[5] + 0x4568u) >= (int32_t)0xFF400000u) goto L_0418E2; /* 0x0418D0 cmpi.l #$ff400000,$4568(a5); 0x0418D8 bge $418e2 */
    wr32(m, r->a[5] + 0x4568u, 0xFF400000u);                            /* 0x0418DA move.l #$ff400000,$4568(a5) */
L_0418E2:
    push_long(m, r, r->d[7]); push_long(m, r, r->d[6]); push_long(m, r, r->d[5]); push_long(m, r, r->d[4]); push_long(m, r, r->d[3]); /* 0x0418E2 movem.l d3/d4/d5/d6/d7,-(a7) */
    push_long(m, r, 0x000418EAu); if (Kk_0419AC(m, r) < 0) return -1;   /* 0x0418E6 jsr $419ac(pc) */
    push_long(m, r, 0x000418EEu); if (Kk_041BA6(m, r) < 0) return -1;   /* 0x0418EA jsr $41ba6(pc) */
    r->d[3] = rd32(m, r->a[7]); r->d[4] = rd32(m, r->a[7] + 0x4u); r->d[5] = rd32(m, r->a[7] + 0x8u); r->d[6] = rd32(m, r->a[7] + 0xCu); r->d[7] = rd32(m, r->a[7] + 0x10u); r->a[7] += 20u; /* 0x0418EE movem.l (a7)+,d3/d4/d5/d6/d7 */
    if (rd8(m, r->a[6] - 0x10u) != 0u) goto L_041910;                   /* 0x0418F2 tst.b -$10(a6); 0x0418F6 bne $41910 */
    if ((int16_t)rd16(m, r->a[5] + 0x4568u) > 960) goto L_041910;       /* 0x0418F8 cmpi.w #$3c0,$4568(a5); 0x0418FE bgt $41910 */
    push_word(m, r, 0x01F2u);                                           /* 0x041900 move.w #$1f2,-(a7) */
    push_long(m, r, 0x0004190Au); if (sound_096D0A(m, r) < 0) return -1; /* 0x041904 jsr $96d0a.l */
    r->a[7] += 2u;                                                      /* 0x04190A addq.l #2,a7 */
    wr8(m, r->a[6] - 0x10u, 0xFFu);                                     /* 0x04190C st -$10(a6) */
L_041910:
    if ((int16_t)rd16(m, r->a[5] + 0x4568u) > 384) goto L_04191E;       /* 0x041910 cmpi.w #$180,$4568(a5); 0x041916 bgt $4191e */
    wr8(m, r->a[5] + 0x4562u, 0x02u);                                   /* 0x041918 move.b #$2,$4562(a5) */
L_04191E:
    goto L_04182C;                                                      /* 0x04191E bra $4182c */
L_041922:
    if (rd8(m, r->a[5] + 0x45B8u) != 0u) goto L_0419A8;                 /* 0x041922 tst.b $45b8(a5); 0x041926 bne $419a8 */
    push_word(m, r, 0x0004u);                                           /* 0x04192A move.w #$4,-(a7) */
    push_long(m, r, 0x00041932u); r->pc = 0x00000A86u; return 0;        /* 0x04192E jsr $a86.w */
L_041932:
    r->a[7] += 2u;                                                      /* 0x041932 addq.l #2,a7 */
    r->a[0] = 0x00624400u;                                              /* 0x041934 lea $624400.l,a0 */
    r->a[0] += (uint32_t)(int32_t)(int16_t)rd16(m, r->a[5] - 0x7EF8u);  /* 0x04193A adda.w -$7ef8(a5),a0 */
    r->a[1] = r->a[0] + 0x4000u;                                        /* 0x04193E lea $4000(a0),a1 */
    r->a[2] = r->a[0] + 0x6000u;                                        /* 0x041942 lea $6000(a0),a2 */
    r->d[0] = 0u;                                                       /* 0x041946 moveq #$0,d0 */
    r->d[1] = 0x00800080u;                                              /* 0x041948 move.l #$800080,d1 */
    r->d[2] = 0x003F003Fu;                                              /* 0x04194E move.l #$3f003f,d2 */
    r->d[7] = set_word(r->d[7], 0x006Fu);                               /* 0x041954 move.w #$6f,d7 */
L_041958:
    wr32(m, r->a[0], r->d[0]); r->a[0] += 4u;                           /* 0x041958 move.l d0,(a0)+ */
    wr32(m, r->a[1], r->d[1]); r->a[1] += 4u;                           /* 0x04195A move.l d1,(a1)+ */
    wr32(m, r->a[2], r->d[2]); r->a[2] += 4u;                           /* 0x04195C move.l d2,(a2)+ */
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));              /* 0x04195E dbra d7,$41958 */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_041958;                    /* dbra taken */
    wr32(m, r->a[5] - 0x7EC4u, 0u);                                     /* 0x041962 clr.l -$7ec4(a5) */
    wr32(m, r->a[5] - 0x7ECCu, 0u);                                     /* 0x041966 clr.l -$7ecc(a5) */
    push_word(m, r, 0x0001u);                                           /* 0x04196A move.w #$1,-(a7) */
    push_long(m, r, 0x00041972u); r->pc = 0x00000A86u; return 0;        /* 0x04196E jsr $a86.w */
L_041972:
    r->a[7] += 2u;                                                      /* 0x041972 addq.l #2,a7 */
    r->a[0] = 0x00612000u;                                              /* 0x041974 lea $612000.l,a0 */
    r->d[1] = 0x00001000u;                                              /* 0x04197A move.l #$1000,d1 */
    push_long(m, r, 0x00041984u); if (Kk_001FC4(m, r) < 0) return -1;   /* 0x041980 jsr $1fc4.w */
    push_word(m, r, 0x0001u);                                           /* 0x041984 move.w #$1,-(a7) */
    push_long(m, r, 0x0004198Cu); r->pc = 0x00000A86u; return 0;        /* 0x041988 jsr $a86.w */
L_04198C:
    r->a[7] += 2u;                                                      /* 0x04198C addq.l #2,a7 */
    push_word(m, r, 0xC474u);                                           /* 0x04198E move.w #$c474,-(a7) */
    push_long(m, r, 0x00612750u);                                       /* 0x041992 pea $612750.l */
    push_long(m, r, 0x0010A472u);                                       /* 0x041998 pea $10a472.l */
    push_long(m, r, 0x000419A2u); if (Kk_003FBE(m, r) < 0) return -1;   /* 0x04199E jsr $3fbe.w */
    r->a[7] += 0x0000000Au;                                             /* 0x0419A2 adda.l #$a,a7 */
L_0419A8:
    push_long(m, r, 0x000419ACu); r->pc = 0x00000CFEu; return 0;        /* 0x0419A8 jsr $cfe.w */
}
