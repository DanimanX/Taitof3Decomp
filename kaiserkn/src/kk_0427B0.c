/* ROM 0x0427B0: project and draw the 9-character 3D select ring for side A6-0x40 using trig (0x02A182/0x02A1E0), palette fade (0x02A060), and sprite draw (0x003E3C). */
#include "kk_auto.h"

/* 68020 divs.w: quotient in the low word, remainder in the high word; returns 1 (register kept) on overflow. */
static int divs_w(uint32_t *d, uint16_t by)
{
    int64_t n = (int32_t)*d, q = n / (int16_t)by;
    if (q < -32768 || q > 32767) return 1;
    *d = ((uint32_t)(n % (int16_t)by) << 16) | (uint16_t)q;
    return 0;
}


static int run(const f3mem_t *m, f3regs_t *r)
{

    if (r->pc == 0x0004295Au) goto L_04295A;
    r->d[0] = set_word(r->d[0], rd16(m, r->a[6] - 0x3Au));              /* 0x0427B0 move.w -$3a(a6),d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0001u)); /* 0x0427B4 addq.w #1,d0 */
    if ((uint16_t)r->d[0] < 0x0009u) goto L_0427BE;                     /* 0x0427B6 cmpi.w #$9,d0; 0x0427BA bcs $427be */
    r->d[0] = 0u;                                                       /* 0x0427BC moveq #$0,d0 */
L_0427BE:
    wr16(m, r->a[6] - 0x3Au, (uint16_t)r->d[0]);                        /* 0x0427BE move.w d0,-$3a(a6) */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[6] - 0x14u));              /* 0x0427C2 move.w -$14(a6),d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[0])); /* 0x0427C6 add.w d0,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[0])); /* 0x0427C8 add.w d0,d0 */
    wr16(m, r->a[6] - 0x4u, (uint16_t)r->d[0]);                         /* 0x0427CA move.w d0,-$4(a6) */
    r->d[7] = 0u;                                                       /* 0x0427CE moveq #$0,d7 */
    r->a[3] = 0x0003F1ACu;                                              /* 0x0427D0 lea $3f1ac(pc),a3 */
L_0427D4:
    r->d[6] = rd32(m, r->a[6] - 0x1Cu);                                 /* 0x0427D4 move.l -$1c(a6),d6 */
    r->d[6] = r->d[6] + 0x00008000u;                                    /* 0x0427D8 addi.l #$8000,d6 */
    r->d[6] = (r->d[6] >> 16) | (r->d[6] << 16);                        /* 0x0427DE swap d6 */
    r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] - rd16(m, 0x00042000u + (uint32_t)(int32_t)(int16_t)r->d[7] * 2u))); /* 0x0427E0 sub.w ($42000,d7.w*2),d6 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[6] - 0x18u));              /* 0x0427E6 move.w -$18(a6),d0 */
    push_long(m, r, 0x000427F0u); if (Kk_02A1E0(m, r) < 0) return -1;   /* 0x0427EA jsr $2a1e0.l */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 6);                        /* 0x0427F0 asr.l #6,d0 */
    r->d[4] = r->d[0];                                                  /* 0x0427F2 move.l d0,d4 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[6]);                     /* 0x0427F4 move.w d6,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0300u)); /* 0x0427F6 addi.w #$300,d0 */
    push_long(m, r, 0x00042800u); if (Kk_02A182(m, r) < 0) return -1;   /* 0x0427FA jsr $2a182.l */
    r->d[0] = (uint32_t)((int32_t)(int16_t)r->d[0] * (int16_t)(uint16_t)r->d[4]); /* 0x042800 muls.w d4,d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 8);                        /* 0x042802 asr.l #8,d0 */
    r->d[0] = (uint32_t)((int32_t)(int16_t)r->d[0] * (int16_t)rd16(m, r->a[6] - 0x4u)); /* 0x042804 muls.w -$4(a6),d0 */
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                        /* 0x042808 swap d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[0]);                     /* 0x04280A move.w d0,d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + rd16(m, r->a[6] - 0x7u))); /* 0x04280C add.w -$7(a6),d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 0x0100u)); /* 0x042810 addi.w #$100,d1 */
    if ((uint16_t)r->d[1] == 0u) goto L_042966;                         /* 0x042814 beq $42966 */
    if ((int16_t)(uint16_t)r->d[1] < 0) goto L_042966;                  /* 0x042818 bmi $42966 */
    if (rd16(m, r->a[5] + 0x455Cu) == 0u) goto L_042836;                /* 0x04281C tst.w $455c(a5); 0x042820 beq $42836 */
    if (rd16(m, r->a[6] - 0x40u) != 0u) goto L_042830;                  /* 0x042822 tst.w -$40(a6); 0x042826 bne $42830 */
    if ((uint16_t)r->d[7] == rd16(m, r->a[5] + 0x454Eu)) goto L_04283E; /* 0x042828 cmp.w $454e(a5),d7; 0x04282C beq $4283e */
    goto L_042836;                                                      /* 0x04282E bra $42836 */
L_042830:
    if ((uint16_t)r->d[7] == rd16(m, r->a[5] + 0x454Cu)) goto L_04283E; /* 0x042830 cmp.w $454c(a5),d7; 0x042834 beq $4283e */
L_042836:
    if ((uint16_t)r->d[7] != rd16(m, r->a[6] - 0x3Au)) goto L_0428A6;   /* 0x042836 cmp.w -$3a(a6),d7; 0x04283A bne $428a6 */
L_04283E:
    push_long(m, r, r->d[1]);                                           /* 0x04283E move.l d1,-(a7) */
    if ((int8_t)rd8(m, r->a[5] + 0x4558u) < 0) goto L_04284C;           /* 0x042840 tst.b $4558(a5); 0x042844 bmi $4284c */
    if ((int8_t)rd8(m, r->a[5] + 0x4559u) >= 0) goto L_04285E;          /* 0x042846 tst.b $4559(a5); 0x04284A bpl $4285e */
L_04284C:
    r->a[0] = rd32(m, rd32(m, r->a[3]) + 0xCu);                         /* 0x04284C movea.l ([$0,a3],$c),a0 */
    r->d[1] = set_word(r->d[1], rd16(m, rd32(m, r->a[3])));             /* 0x042852 move.w ([$0,a3],$0),d1 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x45BCu));            /* 0x042856 move.w $45bc(a5),d0 */
    if ((r->d[0] & (1u << (r->d[1] & 31u))) != 0u) goto L_04286E;       /* 0x04285A btst d1,d0; 0x04285C bne $4286e */
L_04285E:
    r->a[0] = rd32(m, rd32(m, r->a[3]) + 0x8u);                         /* 0x04285E movea.l ([$0,a3],$8),a0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[6] - 0x40u));              /* 0x042864 move.w -$40(a6),d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[7]);                     /* 0x042868 move.w d7,d1 */
    push_long(m, r, 0x0004286Eu); if (Kk_0432CA(m, r) < 0) return -1;   /* 0x04286A jsr $432ca(pc) */
L_04286E:
    r->a[0] += 2u;                                                      /* 0x04286E addq.l #2,a0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[7]);                     /* 0x042870 move.w d7,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] << 7));    /* 0x042872 lsl.w #7,d0 */
    r->a[1] = 0x0041AD50u;                                              /* 0x042874 lea $41ad50.l,a1 */
    r->a[1] += (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0];           /* 0x04287A adda.w d0,a1 */
    if (rd16(m, r->a[6] - 0x40u) != 0u) goto L_042888;                  /* 0x04287C tst.w -$40(a6); 0x042880 bne $42888 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x6084u)); /* 0x042882 addi.w #$6084,d0 */
    goto L_042890;                                                      /* 0x042886 bra $42890 */
L_042888:
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x6504u)); /* 0x042888 addi.w #$6504,d0 */
    r->a[1] = r->a[1] + 0x480u;                                         /* 0x04288C lea $480(a1),a1 */
L_042890:
    r->d[2] = rd32(m, r->a[7]);                                         /* 0x042890 move.l (a7),d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] - 0x0200u)); /* 0x042892 subi.w #$200,d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((int16_t)r->d[2] >> 2));     /* 0x042896 asr.w #2,d2 */
    if ((int16_t)(uint16_t)r->d[2] >= 0) goto L_04289C;                 /* 0x042898 bpl $4289c */
    r->d[2] = 0u;                                                       /* 0x04289A moveq #$0,d2 */
L_04289C:
    r->d[1] = 0x0000001Eu;                                              /* 0x04289C moveq #$1e,d1 */
    push_long(m, r, 0x000428A4u); if (Kk_02A060(m, r) < 0) return -1;   /* 0x04289E jsr $2a060.l */
    r->d[1] = rd32(m, r->a[7]); r->a[7] += 4u;                          /* 0x0428A4 move.l (a7)+,d1 */
L_0428A6:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[6] - 0x18u));              /* 0x0428A6 move.w -$18(a6),d0 */
    push_long(m, r, 0x000428B0u); if (Kk_02A182(m, r) < 0) return -1;   /* 0x0428AA jsr $2a182.l */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 6);                        /* 0x0428B0 asr.l #6,d0 */
    r->d[4] = r->d[0];                                                  /* 0x0428B2 move.l d0,d4 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[6]);                     /* 0x0428B4 move.w d6,d0 */
    push_long(m, r, 0x000428BCu); if (Kk_02A1E0(m, r) < 0) return -1;   /* 0x0428B6 jsr $2a1e0.l */
    r->d[0] = (uint32_t)((int32_t)(int16_t)r->d[0] * (int16_t)(uint16_t)r->d[4]); /* 0x0428BC muls.w d4,d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 8);                        /* 0x0428BE asr.l #8,d0 */
    r->d[0] = (uint32_t)((int32_t)(int16_t)r->d[0] * (int16_t)rd16(m, r->a[6] - 0x4u)); /* 0x0428C0 muls.w -$4(a6),d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 8);                        /* 0x0428C4 asr.l #8,d0 */
    r->d[0] = r->d[0] + rd32(m, r->a[6] - 0x10u);                       /* 0x0428C6 add.l -$10(a6),d0 */
    r->d[2] = r->d[0];                                                  /* 0x0428CA move.l d0,d2 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[6]);                     /* 0x0428CC move.w d6,d0 */
    push_long(m, r, 0x000428D4u); if (Kk_02A182(m, r) < 0) return -1;   /* 0x0428CE jsr $2a182.l */
    r->d[0] = (uint32_t)((int32_t)(int16_t)r->d[0] * (int16_t)rd16(m, r->a[6] - 0x4u)); /* 0x0428D4 muls.w -$4(a6),d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 8);                        /* 0x0428D8 asr.l #8,d0 */
    r->d[0] = r->d[0] + rd32(m, r->a[6] - 0xCu);                        /* 0x0428DA add.l -$c(a6),d0 */
    r->d[3] = r->d[0];                                                  /* 0x0428DE move.l d0,d3 */
    divs_w(&r->d[2], (uint16_t)r->d[1]);                          /* 0x0428E0 divs.w d1,d2 */
    if (rd16(m, r->a[6] - 0x40u) != 0u) goto L_0428EA;                  /* 0x0428E2 tst.w -$40(a6); 0x0428E6 bne $428ea */
    r->d[2] = set_word(r->d[2], (uint16_t)(0u - (uint16_t)r->d[2]));    /* 0x0428E8 neg.w d2 */
L_0428EA:
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + 0x00A0u)); /* 0x0428EA addi.w #$a0,d2 */
    divs_w(&r->d[3], (uint16_t)r->d[1]);                          /* 0x0428EE divs.w d1,d3 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + 0x0080u)); /* 0x0428F0 addi.w #$80,d3 */
    r->d[0] = 0x00020000u;                                              /* 0x0428F4 move.l #$20000,d0 */
    divs_w(&r->d[0], (uint16_t)r->d[1]);                          /* 0x0428FA divs.w d1,d0 */
    r->d[4] = set_word(r->d[4], 0x0100u);                               /* 0x0428FC move.w #$100,d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)((uint16_t)r->d[4] - (uint16_t)r->d[0])); /* 0x042900 sub.w d0,d4 */
    if ((int16_t)(uint16_t)r->d[4] >= 0) goto L_042906;                 /* 0x042902 bpl $42906 */
    r->d[4] = 0u;                                                       /* 0x042904 moveq #$0,d4 */
L_042906:
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)r->d[4];               /* 0x042906 move.b d4,d0 */
    r->d[4] = set_word(r->d[4], (uint16_t)((uint16_t)r->d[4] << 8));    /* 0x042908 lsl.w #8,d4 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | (uint8_t)r->d[0];               /* 0x04290A move.b d0,d4 */
    r->d[4] = (r->d[4] >> 16) | (r->d[4] << 16);                        /* 0x04290C swap d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)r->d[1]);                     /* 0x04290E move.w d1,d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)(0u - (uint16_t)r->d[4]));    /* 0x042910 neg.w d4 */
    if ((uint16_t)r->d[7] != rd16(m, r->a[6] - 0x3Eu)) goto L_04292E;   /* 0x042912 cmp.w -$3e(a6),d7; 0x042916 bne $4292e */
    if (rd8(m, r->a[6] - 0x3Bu) == 0u) goto L_04292E;                   /* 0x042918 tst.b -$3b(a6); 0x04291C beq $4292e */
    r->d[5] = set_word(r->d[5], 0x0324u);                               /* 0x04291E move.w #$324,d5 */
    if (rd16(m, r->a[6] - 0x40u) == 0u) goto L_042942;                  /* 0x042922 tst.w -$40(a6); 0x042926 beq $42942 */
    r->d[5] = set_word(r->d[5], 0x0226u);                               /* 0x042928 move.w #$226,d5 */
    goto L_042942;                                                      /* 0x04292C bra $42942 */
L_04292E:
    r->d[5] = set_word(r->d[5], (uint16_t)r->d[7]);                     /* 0x04292E move.w d7,d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[5] + (uint16_t)r->d[5])); /* 0x042930 add.w d5,d5 */
    if (rd16(m, r->a[6] - 0x40u) != 0u) goto L_04293E;                  /* 0x042932 tst.w -$40(a6); 0x042936 bne $4293e */
    r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[5] + 0x0382u)); /* 0x042938 addi.w #$382,d5 */
    goto L_042942;                                                      /* 0x04293C bra $42942 */
L_04293E:
    r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[5] + 0x0294u)); /* 0x04293E addi.w #$294,d5 */
L_042942:
    if (rd16(m, 0x001FFFFEu) == 0x0001u) goto L_04295A;                 /* 0x042942 cmpi.w #$1,$1ffffe.l; 0x04294A beq $4295a */
    r->d[0] = set_word(r->d[0], rd16(m, rd32(m, r->a[3]) + 0x4u));      /* 0x04294C move.w ([$0,a3],$4),d0 */
    push_long(m, r, 0x00042958u); if (Kk_003E3C(m, r) < 0) return -1;   /* 0x042952 jsr $3e3c.l */
    goto L_042966;                                                      /* 0x042958 bra $42966 */
L_04295A:
    r->d[0] = set_word(r->d[0], rd16(m, rd32(m, r->a[3]) + 0x2u));      /* 0x04295A move.w ([$0,a3],$2),d0 */
    push_long(m, r, 0x00042966u); if (Kk_003E3C(m, r) < 0) return -1;   /* 0x042960 jsr $3e3c.l */
L_042966:
    r->a[3] += 4u;                                                      /* 0x042966 addq.l #4,a3 */
    r->d[7] = set_word(r->d[7], (uint16_t)((uint16_t)r->d[7] + 0x0001u)); /* 0x042968 addq.w #1,d7 */
    if ((uint16_t)r->d[7] < 0x0009u) goto L_0427D4;                     /* 0x04296A cmpi.w #$9,d7; 0x04296E bcs $427d4 */
    r->a[7] += 4u; return 0;                                            /* 0x042972 rts */
}

/* Region 1 only; the ROM region word 0x1FFFFE is 3, so the game never gets there: 0x04295A is entered directly, and pc is then where the rts returned to. */
int Kk_0427B0(const f3mem_t *m, f3regs_t *r)
{
    const int direct = r->pc == 0x0004295Au;
    const int rc = run(m, r);

    if (direct && rc == 0) r->pc = rd32(m, r->a[7] - 4u);
    return rc;
}
