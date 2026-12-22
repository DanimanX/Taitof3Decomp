/* ROM 0x0419AC: build perspective floor scroll/zoom/palette tables in 0x41A004..0x41A54B from A5+0x4568 height and A6-0x2C Z offset. */
#include "kk_auto.h"

/* 68020 divs.w: quotient in the low word, remainder in the high word; returns 1 (register kept) on overflow. */
static int divs_w(uint32_t *d, uint16_t by)
{
    int64_t n = (int32_t)*d, q = n / (int16_t)by;
    if (q < -32768 || q > 32767) return 1;
    *d = ((uint32_t)(n % (int16_t)by) << 16) | (uint16_t)q;
    return 0;
}

int Kk_0419AC(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x4568u));            /* 0x0419AC move.w $4568(a5),d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0100u)); /* 0x0419B0 addi.w #$100,d0 */
    wr16(m, r->a[6] - 0x28u, (uint16_t)r->d[0]);                        /* 0x0419B4 move.w d0,-$28(a6) */
    r->d[3] = 0x00080000u;                                              /* 0x0419B8 move.l #$80000,d3 */
    (void)divs_w(&r->d[3], rd16(m, r->a[6] - 0x28u));                   /* 0x0419BE divs.w -$28(a6),d3 */
    r->d[2] = set_word(r->d[2], (uint16_t)r->d[3]);                     /* 0x0419C2 move.w d3,d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + (uint16_t)r->d[2])); /* 0x0419C4 add.w d2,d2 */
    r->a[1] = r->a[6] - 0xB0u;                                          /* 0x0419C6 lea -$b0(a6),a1 */
    r->d[7] = 0x0000006Fu;                                              /* 0x0419CA moveq #$6f,d7 */
    r->d[6] = 0u;                                                       /* 0x0419CC moveq #$0,d6 */
    r->d[5] = 0x00024924u;                                              /* 0x0419CE move.l #$24924,d5 */
L_0419D4:
    r->d[0] = r->d[6];                                                  /* 0x0419D4 move.l d6,d0 */
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                        /* 0x0419D6 swap d0 */
    push_long(m, r, 0x000419DEu); if (Kk_02A182(m, r) < 0) return -1;   /* 0x0419D8 jsr $2a182.l */
    r->d[0] = (uint32_t)((int32_t)(int16_t)r->d[0] * (int16_t)(uint16_t)r->d[2]); /* 0x0419DE muls.w d2,d0 */
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                        /* 0x0419E0 swap d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[3])); /* 0x0419E2 add.w d3,d0 */
    r->d[1] = 0x00010000u;                                              /* 0x0419E4 move.l #$10000,d1 */
    (void)divs_w(&r->d[1], (uint16_t)r->d[0]);                          /* 0x0419EA divs.w d0,d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(0u - (uint16_t)r->d[1]));    /* 0x0419EC neg.w d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 0x0100u)); /* 0x0419EE addi.w #$100,d1 */
    wr8(m, r->a[1], (uint8_t)r->d[1]); r->a[1] += 1u;                   /* 0x0419F2 move.b d1,(a1)+ */
    r->d[6] = r->d[6] + r->d[5];                                        /* 0x0419F4 add.l d5,d6 */
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));              /* 0x0419F6 dbra d7,$419d4 */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_0419D4;                    /* dbra taken */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[6] - 0x28u));              /* 0x0419FA move.w -$28(a6),d2 */
    r->d[6] = 0xFFFC8000u;                                              /* 0x0419FE move.l #$fffc8000,d6 */
    r->d[0] = rd32(m, r->a[6] - 0x2Cu);                                 /* 0x041A04 move.l -$2c(a6),d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 8);                        /* 0x041A08 asr.l #8,d0 */
    r->d[6] = r->d[6] - r->d[0];                                        /* 0x041A0A sub.l d0,d6 */
    r->d[5] = 0u;                                                       /* 0x041A0C moveq #$0,d5 */
    r->a[4] = 0x000439F8u;                                              /* 0x041A0E lea $439f8.l,a4 */
    r->d[3] = 0u;                                                       /* 0x041A14 moveq #$0,d3 */
    r->a[0] = 0x0041A004u;                                              /* 0x041A16 lea $41a004.l,a0 */
    r->a[1] = r->a[0] + 0x1C0u;                                         /* 0x041A1C lea $1c0(a0),a1 */
    r->d[4] = 0u;                                                       /* 0x041A20 moveq #$0,d4 */
    if (rd8(m, r->a[5] - 0x7EFAu) == 0u) goto L_041AE8;                 /* 0x041A22 tst.b -$7efa(a5); 0x041A26 beq $41ae8 */
    r->a[2] = r->a[6] - 0xB0u;                                          /* 0x041A2A lea -$b0(a6),a2 */
    r->a[3] = r->a[6] - 0x41u;                                          /* 0x041A2E lea -$41(a6),a3 */
L_041A32:
    r->d[1] = r->d[6];                                                  /* 0x041A32 move.l d6,d1 */
    (void)divs_w(&r->d[1], (uint16_t)r->d[2]);                          /* 0x041A34 divs.w d2,d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 0x0070u)); /* 0x041A36 addi.w #$70,d1 */
    if ((int16_t)r->d[1] <= (int16_t)r->d[3]) goto L_041A5E;            /* 0x041A3A cmp.w d3,d1; 0x041A3C ble $41a5e */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[3]);                     /* 0x041A3E move.w d3,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - (uint16_t)r->d[5])); /* 0x041A40 sub.w d5,d0 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, r->a[2]);                /* 0x041A42 move.b (a2),d4 */
L_041A44:
    wr8(m, r->a[0] + 0x388u, (uint8_t)r->d[4]);                         /* 0x041A44 move.b d4,$388(a0) */
    wr16(m, r->a[0] + 0x1C4u, rd16(m, r->a[4] + (uint32_t)(int32_t)(int16_t)r->d[4] * 2u)); /* 0x041A48 move.w $0(a4,d4.w*2),$1c4(a0) */
    wr16(m, r->a[0], (uint16_t)r->d[0]); r->a[0] += 2u;                 /* 0x041A4E move.w d0,(a0)+ */
    if (r->a[0] < r->a[1]) goto L_041A56;                               /* 0x041A50 cmpa.l a1,a0; 0x041A52 bcs $41a56 */
    r->a[7] += 4u; return 0;                                            /* 0x041A54 rts */
L_041A56:
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0001u)); /* 0x041A56 addq.w #1,d0 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + 0x0001u)); /* 0x041A58 addq.w #1,d3 */
    if ((int16_t)r->d[3] < (int16_t)r->d[1]) goto L_041A44;             /* 0x041A5A cmp.w d1,d3; 0x041A5C blt $41a44 */
L_041A5E:
    r->d[6] = r->d[6] + 0x00000800u;                                    /* 0x041A5E addi.l #$800,d6 */
    r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[5] + 0x0001u)); /* 0x041A64 addq.w #1,d5 */
    r->a[2] += 1u;                                                      /* 0x041A66 addq.l #1,a2 */
    if (r->a[2] <= r->a[3]) goto L_041A32;                              /* 0x041A68 cmpa.l a3,a2; 0x041A6A bls $41a32 */
    r->a[2] = r->a[6] - 0x41u;                                          /* 0x041A6C lea -$41(a6),a2 */
    r->a[3] = r->a[6] - 0xB0u;                                          /* 0x041A70 lea -$b0(a6),a3 */
L_041A74:
    r->d[1] = r->d[6];                                                  /* 0x041A74 move.l d6,d1 */
    (void)divs_w(&r->d[1], (uint16_t)r->d[2]);                          /* 0x041A76 divs.w d2,d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 0x0070u)); /* 0x041A78 addi.w #$70,d1 */
    if ((int16_t)r->d[1] <= (int16_t)r->d[3]) goto L_041AA0;            /* 0x041A7C cmp.w d3,d1; 0x041A7E ble $41aa0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[3]);                     /* 0x041A80 move.w d3,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - (uint16_t)r->d[5])); /* 0x041A82 sub.w d5,d0 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, r->a[2]);                /* 0x041A84 move.b (a2),d4 */
L_041A86:
    wr8(m, r->a[0] + 0x388u, (uint8_t)r->d[4]);                         /* 0x041A86 move.b d4,$388(a0) */
    wr16(m, r->a[0] + 0x1C4u, rd16(m, r->a[4] + (uint32_t)(int32_t)(int16_t)r->d[4] * 2u)); /* 0x041A8A move.w $0(a4,d4.w*2),$1c4(a0) */
    wr16(m, r->a[0], (uint16_t)r->d[0]); r->a[0] += 2u;                 /* 0x041A90 move.w d0,(a0)+ */
    if (r->a[0] < r->a[1]) goto L_041A98;                               /* 0x041A92 cmpa.l a1,a0; 0x041A94 bcs $41a98 */
    r->a[7] += 4u; return 0;                                            /* 0x041A96 rts */
L_041A98:
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0001u)); /* 0x041A98 addq.w #1,d0 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + 0x0001u)); /* 0x041A9A addq.w #1,d3 */
    if ((int16_t)r->d[3] < (int16_t)r->d[1]) goto L_041A86;             /* 0x041A9C cmp.w d1,d3; 0x041A9E blt $41a86 */
L_041AA0:
    r->d[6] = r->d[6] + 0x00000800u;                                    /* 0x041AA0 addi.l #$800,d6 */
    r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[5] + 0x0001u)); /* 0x041AA6 addq.w #1,d5 */
    r->a[2] -= 1u;                                                      /* 0x041AA8 subq.l #1,a2 */
    if (r->a[2] >= r->a[3]) goto L_041A74;                              /* 0x041AAA cmpa.l a3,a2; 0x041AAC bcc $41a74 */
    r->a[2] = r->a[6] - 0xB0u;                                          /* 0x041AAE lea -$b0(a6),a2 */
L_041AB2:
    r->d[1] = r->d[6];                                                  /* 0x041AB2 move.l d6,d1 */
    (void)divs_w(&r->d[1], (uint16_t)r->d[2]);                          /* 0x041AB4 divs.w d2,d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 0x0070u)); /* 0x041AB6 addi.w #$70,d1 */
    if ((int16_t)r->d[1] <= (int16_t)r->d[3]) goto L_041ADE;            /* 0x041ABA cmp.w d3,d1; 0x041ABC ble $41ade */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[3]);                     /* 0x041ABE move.w d3,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - (uint16_t)r->d[5])); /* 0x041AC0 sub.w d5,d0 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, r->a[2]);                /* 0x041AC2 move.b (a2),d4 */
L_041AC4:
    wr8(m, r->a[0] + 0x388u, (uint8_t)r->d[4]);                         /* 0x041AC4 move.b d4,$388(a0) */
    wr16(m, r->a[0] + 0x1C4u, rd16(m, r->a[4] + (uint32_t)(int32_t)(int16_t)r->d[4] * 2u)); /* 0x041AC8 move.w $0(a4,d4.w*2),$1c4(a0) */
    wr16(m, r->a[0], (uint16_t)r->d[0]); r->a[0] += 2u;                 /* 0x041ACE move.w d0,(a0)+ */
    if (r->a[0] < r->a[1]) goto L_041AD6;                               /* 0x041AD0 cmpa.l a1,a0; 0x041AD2 bcs $41ad6 */
    r->a[7] += 4u; return 0;                                            /* 0x041AD4 rts */
L_041AD6:
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0001u)); /* 0x041AD6 addq.w #1,d0 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + 0x0001u)); /* 0x041AD8 addq.w #1,d3 */
    if ((int16_t)r->d[3] < (int16_t)r->d[1]) goto L_041AC4;             /* 0x041ADA cmp.w d1,d3; 0x041ADC blt $41ac4 */
L_041ADE:
    r->d[6] = r->d[6] + 0x00000800u;                                    /* 0x041ADE addi.l #$800,d6 */
    r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[5] + 0x0001u)); /* 0x041AE4 addq.w #1,d5 */
    goto L_041AB2;                                                      /* 0x041AE6 bra $41ab2 */
L_041AE8:
    r->a[2] = r->a[6] - 0xB0u;                                          /* 0x041AE8 lea -$b0(a6),a2 */
    r->a[3] = r->a[6] - 0x41u;                                          /* 0x041AEC lea -$41(a6),a3 */
L_041AF0:
    r->d[1] = r->d[6];                                                  /* 0x041AF0 move.l d6,d1 */
    (void)divs_w(&r->d[1], (uint16_t)r->d[2]);                          /* 0x041AF2 divs.w d2,d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 0x0070u)); /* 0x041AF4 addi.w #$70,d1 */
    if ((int16_t)r->d[1] <= (int16_t)r->d[3]) goto L_041B1C;            /* 0x041AF8 cmp.w d3,d1; 0x041AFA ble $41b1c */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[5]);                     /* 0x041AFC move.w d5,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - (uint16_t)r->d[3])); /* 0x041AFE sub.w d3,d0 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, r->a[2]);                /* 0x041B00 move.b (a2),d4 */
L_041B02:
    wr8(m, r->a[0] + 0x388u, (uint8_t)r->d[4]);                         /* 0x041B02 move.b d4,$388(a0) */
    wr16(m, r->a[0] + 0x1C4u, rd16(m, r->a[4] + (uint32_t)(int32_t)(int16_t)r->d[4] * 2u)); /* 0x041B06 move.w $0(a4,d4.w*2),$1c4(a0) */
    wr16(m, r->a[0], (uint16_t)r->d[0]); r->a[0] += 2u;                 /* 0x041B0C move.w d0,(a0)+ */
    if (r->a[0] < r->a[1]) goto L_041B14;                               /* 0x041B0E cmpa.l a1,a0; 0x041B10 bcs $41b14 */
    r->a[7] += 4u; return 0;                                            /* 0x041B12 rts */
L_041B14:
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 0x0001u)); /* 0x041B14 subq.w #1,d0 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + 0x0001u)); /* 0x041B16 addq.w #1,d3 */
    if ((int16_t)r->d[3] < (int16_t)r->d[1]) goto L_041B02;             /* 0x041B18 cmp.w d1,d3; 0x041B1A blt $41b02 */
L_041B1C:
    r->d[6] = r->d[6] + 0x00000800u;                                    /* 0x041B1C addi.l #$800,d6 */
    r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[5] + 0x0001u)); /* 0x041B22 addq.w #1,d5 */
    r->a[2] += 1u;                                                      /* 0x041B24 addq.l #1,a2 */
    if (r->a[2] <= r->a[3]) goto L_041AF0;                              /* 0x041B26 cmpa.l a3,a2; 0x041B28 bls $41af0 */
    r->a[2] = r->a[6] - 0x41u;                                          /* 0x041B2A lea -$41(a6),a2 */
    r->a[3] = r->a[6] - 0xB0u;                                          /* 0x041B2E lea -$b0(a6),a3 */
L_041B32:
    r->d[1] = r->d[6];                                                  /* 0x041B32 move.l d6,d1 */
    (void)divs_w(&r->d[1], (uint16_t)r->d[2]);                          /* 0x041B34 divs.w d2,d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 0x0070u)); /* 0x041B36 addi.w #$70,d1 */
    if ((int16_t)r->d[1] <= (int16_t)r->d[3]) goto L_041B5E;            /* 0x041B3A cmp.w d3,d1; 0x041B3C ble $41b5e */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[5]);                     /* 0x041B3E move.w d5,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - (uint16_t)r->d[3])); /* 0x041B40 sub.w d3,d0 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, r->a[2]);                /* 0x041B42 move.b (a2),d4 */
L_041B44:
    wr8(m, r->a[0] + 0x388u, (uint8_t)r->d[4]);                         /* 0x041B44 move.b d4,$388(a0) */
    wr16(m, r->a[0] + 0x1C4u, rd16(m, r->a[4] + (uint32_t)(int32_t)(int16_t)r->d[4] * 2u)); /* 0x041B48 move.w $0(a4,d4.w*2),$1c4(a0) */
    wr16(m, r->a[0], (uint16_t)r->d[0]); r->a[0] += 2u;                 /* 0x041B4E move.w d0,(a0)+ */
    if (r->a[0] < r->a[1]) goto L_041B56;                               /* 0x041B50 cmpa.l a1,a0; 0x041B52 bcs $41b56 */
    r->a[7] += 4u; return 0;                                            /* 0x041B54 rts */
L_041B56:
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 0x0001u)); /* 0x041B56 subq.w #1,d0 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + 0x0001u)); /* 0x041B58 addq.w #1,d3 */
    if ((int16_t)r->d[3] < (int16_t)r->d[1]) goto L_041B44;             /* 0x041B5A cmp.w d1,d3; 0x041B5C blt $41b44 */
L_041B5E:
    r->d[6] = r->d[6] + 0x00000800u;                                    /* 0x041B5E addi.l #$800,d6 */
    r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[5] + 0x0001u)); /* 0x041B64 addq.w #1,d5 */
    r->a[2] -= 1u;                                                      /* 0x041B66 subq.l #1,a2 */
    if (r->a[2] >= r->a[3]) goto L_041B32;                              /* 0x041B68 cmpa.l a3,a2; 0x041B6A bcc $41b32 */
    r->a[2] = r->a[6] - 0xB0u;                                          /* 0x041B6C lea -$b0(a6),a2 */
L_041B70:
    r->d[1] = r->d[6];                                                  /* 0x041B70 move.l d6,d1 */
    (void)divs_w(&r->d[1], (uint16_t)r->d[2]);                          /* 0x041B72 divs.w d2,d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 0x0070u)); /* 0x041B74 addi.w #$70,d1 */
    if ((int16_t)r->d[1] <= (int16_t)r->d[3]) goto L_041B9C;            /* 0x041B78 cmp.w d3,d1; 0x041B7A ble $41b9c */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[5]);                     /* 0x041B7C move.w d5,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - (uint16_t)r->d[3])); /* 0x041B7E sub.w d3,d0 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, r->a[2]);                /* 0x041B80 move.b (a2),d4 */
L_041B82:
    wr8(m, r->a[0] + 0x388u, (uint8_t)r->d[4]);                         /* 0x041B82 move.b d4,$388(a0) */
    wr16(m, r->a[0] + 0x1C4u, rd16(m, r->a[4] + (uint32_t)(int32_t)(int16_t)r->d[4] * 2u)); /* 0x041B86 move.w $0(a4,d4.w*2),$1c4(a0) */
    wr16(m, r->a[0], (uint16_t)r->d[0]); r->a[0] += 2u;                 /* 0x041B8C move.w d0,(a0)+ */
    if (r->a[0] < r->a[1]) goto L_041B94;                               /* 0x041B8E cmpa.l a1,a0; 0x041B90 bcs $41b94 */
    r->a[7] += 4u; return 0;                                            /* 0x041B92 rts */
L_041B94:
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 0x0001u)); /* 0x041B94 subq.w #1,d0 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + 0x0001u)); /* 0x041B96 addq.w #1,d3 */
    if ((int16_t)r->d[3] < (int16_t)r->d[1]) goto L_041B82;             /* 0x041B98 cmp.w d1,d3; 0x041B9A blt $41b82 */
L_041B9C:
    r->d[6] = r->d[6] + 0x00000800u;                                    /* 0x041B9C addi.l #$800,d6 */
    r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[5] + 0x0001u)); /* 0x041BA2 addq.w #1,d5 */
    goto L_041B70;                                                      /* 0x041BA4 bra $41b70 */
}
