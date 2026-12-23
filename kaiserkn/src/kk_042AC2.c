/* ROM 0x042AC2: player 2 character portrait/scroll/zoom UI task on versus/select screen */
#include "kk_auto.h"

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

int Kk_042AC2(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x00040E54u:                                                   /* the frame of the wait for a DMA slot is over */
        r->a[7] += 2u;                                                  /* 0x040E54 addq.l #$2, a7 ; 0x040E56 bra.b $40e46 */
        if (queue_040E46(m, r) < 0) return -1;
        switch (r->pc) {
        case 0x00042B3Eu:
        case 0x00042B56u:
        case 0x00042C2Au:
            return Kk_042AC2(m, r);
        default:                                                        /* yielded, or $40e46 called from another place */
            return 0;
        }
    case 0x00042AC2u: goto L_042AC2;
    case 0x00042B7Eu: goto L_042B7E;
    case 0x00042C92u: goto L_042C92;
    case 0x00042CE8u: goto L_042CE8;
    case 0x00042CF8u: goto L_042CF8;
    case 0x00042D1Cu: goto L_042D1C;
    case 0x00042DC6u: goto L_042DC6;
    case 0x00042B3Eu: goto L_042B3E;
    case 0x00042B56u: goto L_042B56;
    case 0x00042C2Au: goto L_042C2A;
    case 0x00042AEAu: goto L_042AEA;                                    /* the other five starts of this task */
    default: return -1;
    }

L_042AC2:
    push_long(m, r, r->a[6]); r->a[6] = r->a[7]; r->a[7] -= 0x20u;      /* 0x042AC2 link.w a6,#-32 */
    wr32(m, r->a[6] - 0xCu, 0u);                                        /* 0x042AC6 clr.l -$c(a6) */
    wr8(m, r->a[6] - 0x2u, 0u);                                         /* 0x042ACA sf -$2(a6) */
    wr16(m, r->a[6] - 0x20u, 0x0001u);                                  /* 0x042ACE move.w #$1,-$20(a6) */
    wr32(m, r->a[6] - 0x1Cu, 0x004140EAu);                              /* 0x042AD4 move.l #$4140ea,-$1c(a6) */
    wr32(m, r->a[6] - 0x18u, 0x00613620u);                              /* 0x042ADC move.l #$613620,-$18(a6) */
    wr16(m, r->a[6] - 0x14u, 0xC6C4u);                                  /* 0x042AE4 move.w #$c6c4,-$14(a6) */
L_042AEA:
    if (rd8(m, r->a[5] + 0x4560u) == 0u) goto L_042AF4;                 /* 0x042AEA tst.b $4560(a5); 0x042AEE beq $42af4 */
    push_long(m, r, 0x00042AF4u); r->pc = 0x00000CFEu; return 0;        /* 0x042AF0 jsr $cfe.w */
L_042AF4:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[6] - 0x20u));              /* 0x042AF4 move.w -$20(a6),d0 */
    wr16(m, r->a[6] - 0x1Eu, rd16(m, r->a[5] + 0x454Cu + (uint32_t)(int32_t)(int16_t)r->d[0] * 2u)); /* 0x042AF8 move.w ($454c,a5,d0.w*2),-$1e(a6) */
    wr8(m, r->a[6] - 0x1u, 0u);                                         /* 0x042B00 sf -$1(a6) */
L_042B04:
    wr8(m, rd32(m, r->a[6] - 0x1Cu), 0x10u);                            /* 0x042B04 move.b #$10,([$ffe4,a6],$0) */
    r->d[6] = set_word(r->d[6], rd16(m, r->a[6] - 0x20u));              /* 0x042B0C move.w -$20(a6),d6 */
    r->d[6] = set_word(r->d[6], rd16(m, r->a[5] + 0x454Cu + (uint32_t)(int32_t)(int16_t)r->d[6] * 2u)); /* 0x042B10 move.w ($454c,a5,d6.w*2),d6 */
    r->a[3] = rd32(m, 0x0003F1ACu + (uint32_t)(int32_t)(int16_t)r->d[6] * 4u); /* 0x042B16 movea.l ($3f1ac,d6.w*4),a3 */
    r->a[0] = rd32(m, r->a[3] + 0x8u);                                  /* 0x042B1C movea.l $8(a3),a0 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[6]);                     /* 0x042B20 move.w d6,d1 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[6] - 0x20u));              /* 0x042B22 move.w -$20(a6),d0 */
    push_long(m, r, 0x00042B2Au); if (Kk_0432CA(m, r) < 0) return -1;   /* 0x042B26 jsr $432ca(pc) */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[6] - 0x14u));              /* 0x042B2A move.w -$14(a6),d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x01FFu)); /* 0x042B2E andi.w #$1ff,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] << 4));    /* 0x042B32 lsl.w #4,d0 */
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                        /* 0x042B34 swap d0 */
    r->d[0] = set_word(r->d[0], 0x001Fu);                               /* 0x042B36 move.w #$1f,d0 */
    push_long(m, r, 0x00042B3Eu); if (queue_040E46(m, r) < 0) return -1; /* 0x042B3A jsr $40e46(pc) */
    if (r->pc == 0x000A86u) return 0;
L_042B3E:
    r->a[0] = rd32(m, r->a[3] + 0x10u);                                 /* 0x042B3E movea.l $10(a3),a0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[6] - 0x20u));              /* 0x042B42 move.w -$20(a6),d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] << 5));    /* 0x042B46 lsl.w #5,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x1200u)); /* 0x042B48 addi.w #$1200,d0 */
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                        /* 0x042B4C swap d0 */
    r->d[0] = set_word(r->d[0], 0x001Fu);                               /* 0x042B4E move.w #$1f,d0 */
    push_long(m, r, 0x00042B56u); if (queue_040E46(m, r) < 0) return -1; /* 0x042B52 jsr $40e46(pc) */
    if (r->pc == 0x000A86u) return 0;
L_042B56:
    wr32(m, r->a[6] - 0x10u, 0x00C00000u);                              /* 0x042B56 move.l #$c00000,-$10(a6) */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[6] - 0x20u));              /* 0x042B5E move.w -$20(a6),d0 */
    wr16(m, r->a[6] - 0x4u, rd16(m, r->a[5] + 0x454Cu + (uint32_t)(int32_t)(int16_t)r->d[0] * 2u)); /* 0x042B62 move.w ($454c,a5,d0.w*2),-$4(a6) */
    wr32(m, r->a[6] - 0x8u, 0x00600000u);                               /* 0x042B6A move.l #$600000,-$8(a6) */
    push_long(m, r, 0x00042B76u); if (Kk_042DEA(m, r) < 0) return -1;   /* 0x042B72 jsr $42dea(pc) */
    push_word(m, r, 0x0001u);                                           /* 0x042B76 move.w #$1,-(a7) */
    push_long(m, r, 0x00042B7Eu); r->pc = 0x00000A86u; return 0;        /* 0x042B7A jsr $a86.w */
L_042B7E:
    r->a[7] += 2u;                                                      /* 0x042B7E addq.l #2,a7 */
    push_long(m, r, 0x00042B84u); if (Kk_042F0A(m, r) < 0) return -1;   /* 0x042B80 jsr $42f0a(pc) */
    wr8(m, rd32(m, r->a[6] - 0x1Cu), 0x30u);                            /* 0x042B84 move.b #$30,([$ffe4,a6],$0) */
    if (rd8(m, r->a[5] + 0x4560u) != 0u) goto L_042CDC;                 /* 0x042B8C tst.b $4560(a5); 0x042B90 bne $42cdc */
L_042B94:
    push_long(m, r, 0x00042B98u); if (Kk_042DEA(m, r) < 0) return -1;   /* 0x042B94 jsr $42dea(pc) */
    push_long(m, r, 0x00042B9Cu); if (Kk_042E4C(m, r) < 0) return -1;   /* 0x042B98 jsr $42e4c(pc) */
    r->d[0] = 0xFFFA0000u;                                              /* 0x042B9C move.l #$fffa0000,d0 */
    r->d[6] = rd32(m, r->a[6] - 0x8u);                                  /* 0x042BA2 move.l -$8(a6),d6 */
    r->d[0] = r->d[0] - r->d[6];                                        /* 0x042BA6 sub.l d6,d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 2);                        /* 0x042BA8 asr.l #2,d0 */
    r->d[6] = r->d[6] + r->d[0];                                        /* 0x042BAA add.l d0,d6 */
    if ((int32_t)r->d[6] >= 0) goto L_042BB0;                           /* 0x042BAC bpl $42bb0 */
    r->d[6] = 0u;                                                       /* 0x042BAE moveq #$0,d6 */
L_042BB0:
    wr32(m, r->a[6] - 0x8u, r->d[6]);                                   /* 0x042BB0 move.l d6,-$8(a6) */
    if (rd32(m, r->a[6] - 0xCu) != 0u) goto L_042BC6;                   /* 0x042BB4 tst.l -$c(a6); 0x042BB8 bne $42bc6 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[6] - 0x20u));              /* 0x042BBA move.w -$20(a6),d0 */
    if (rd8(m, r->a[5] + 0x455Au + (uint32_t)(int32_t)(int16_t)r->d[0]) == 0u) goto L_042BFA; /* 0x042BBE tst.b ($455a,a5,d0.w); 0x042BC4 beq $42bfa */
L_042BC6:
    r->d[0] = 0x00084000u;                                              /* 0x042BC6 move.l #$84000,d0 */
    r->d[1] = rd32(m, r->a[6] - 0xCu);                                  /* 0x042BCC move.l -$c(a6),d1 */
    r->d[0] = r->d[0] - r->d[1];                                        /* 0x042BD0 sub.l d1,d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 3);                        /* 0x042BD2 asr.l #3,d0 */
    r->d[1] = r->d[1] + r->d[0];                                        /* 0x042BD4 add.l d0,d1 */
    if ((int32_t)r->d[1] <= (int32_t)0x00070000u) goto L_042BE4;        /* 0x042BD6 cmpi.l #$70000,d1; 0x042BDC ble $42be4 */
    r->d[1] = 0x00070000u;                                              /* 0x042BDE move.l #$70000,d1 */
L_042BE4:
    wr32(m, r->a[6] - 0xCu, r->d[1]);                                   /* 0x042BE4 move.l d1,-$c(a6) */
    r->d[1] = (r->d[1] >> 16) | (r->d[1] << 16);                        /* 0x042BE8 swap d1 */
    if (rd16(m, r->a[6] - 0x20u) != 0u) goto L_042BF6;                  /* 0x042BEA tst.w -$20(a6); 0x042BEE bne $42bf6 */
    wr16(m, r->a[5] - 0x7EDCu, (uint16_t)(rd16(m, r->a[5] - 0x7EDCu) - (uint16_t)r->d[1])); /* 0x042BF0 sub.w d1,-$7edc(a5) */
    goto L_042BFA;                                                      /* 0x042BF4 bra $42bfa */
L_042BF6:
    wr16(m, r->a[5] - 0x7EBCu, (uint16_t)(rd16(m, r->a[5] - 0x7EBCu) - (uint16_t)r->d[1])); /* 0x042BF6 sub.w d1,-$7ebc(a5) */
L_042BFA:
    if (rd16(m, r->a[5] + 0x455Cu) == 0u) goto L_042C2A;                /* 0x042BFA tst.w $455c(a5); 0x042BFE beq $42c2a */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[6] - 0x20u));              /* 0x042C00 move.w -$20(a6),d0 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[5] + 0x454Cu + (uint32_t)(int32_t)(int16_t)r->d[0] * 2u)); /* 0x042C04 move.w ($454c,a5,d0.w*2),d1 */
    r->a[0] = rd32(m, rd32(m, 0x0003F1ACu + (uint32_t)(int32_t)(int16_t)r->d[1] * 4u) + 0x8u); /* 0x042C0A movea.l ([$3f1ac,d1.w*4],$8),a0 */
    push_long(m, r, 0x00042C16u); if (Kk_0432CA(m, r) < 0) return -1;   /* 0x042C12 jsr $432ca(pc) */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[6] - 0x14u));              /* 0x042C16 move.w -$14(a6),d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x01FFu)); /* 0x042C1A andi.w #$1ff,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] << 4));    /* 0x042C1E lsl.w #4,d0 */
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                        /* 0x042C20 swap d0 */
    r->d[0] = set_word(r->d[0], 0x001Fu);                               /* 0x042C22 move.w #$1f,d0 */
    push_long(m, r, 0x00042C2Au); if (queue_040E46(m, r) < 0) return -1; /* 0x042C26 jsr $40e46(pc) */
    if (r->pc == 0x000A86u) return 0;
L_042C2A:
    if (rd8(m, r->a[6] - 0x2u) == 0u) goto L_042C78;                    /* 0x042C2A tst.b -$2(a6); 0x042C2E beq $42c78 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[6] - 0x20u));              /* 0x042C30 move.w -$20(a6),d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(~(uint16_t)r->d[0]));        /* 0x042C34 not.w d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x0001u)); /* 0x042C36 andi.w #$1,d0 */
    if (rd8(m, r->a[5] + 0x455Au + (uint32_t)(int32_t)(int16_t)r->d[0]) == 0u) goto L_042C78; /* 0x042C3A tst.b ($455a,a5,d0.w); 0x042C40 beq $42c78 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[6] - 0x20u));              /* 0x042C42 move.w -$20(a6),d0 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[5] + 0x454Cu + (uint32_t)(int32_t)(int16_t)r->d[0] * 2u)); /* 0x042C46 move.w ($454c,a5,d0.w*2),d1 */
    r->a[0] = rd32(m, rd32(m, 0x0003F1ACu + (uint32_t)(int32_t)(int16_t)r->d[1] * 4u) + 0x8u); /* 0x042C4C movea.l ([$3f1ac,d1.w*4],$8),a0 */
    r->a[1] = r->a[0];                                                  /* 0x042C54 lea (a0),a1 */
    push_long(m, r, 0x00042C5Au); if (Kk_0432CA(m, r) < 0) return -1;   /* 0x042C56 jsr $432ca(pc) */
    if (r->a[0] != r->a[1]) goto L_042C6C;                              /* 0x042C5A cmpa.l a1,a0; 0x042C5C bne $42c6c */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[6] - 0x20u));              /* 0x042C5E move.w -$20(a6),d0 */
    wr8(m, r->a[5] + 0x455Au + (uint32_t)(int32_t)(int16_t)r->d[0], 0x01u); /* 0x042C62 move.b #$1,($455a,a5,d0.w) */
    goto L_042C78;                                                      /* 0x042C6A bra $42c78 */
L_042C6C:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[6] - 0x20u));              /* 0x042C6C move.w -$20(a6),d0 */
    wr8(m, r->a[5] + 0x455Au + (uint32_t)(int32_t)(int16_t)r->d[0], 0xFFu); /* 0x042C70 move.b #$ff,($455a,a5,d0.w) */
L_042C78:
    if (rd8(m, r->a[5] + 0x45B9u) == 0u) goto L_042C8A;                 /* 0x042C78 tst.b $45b9(a5); 0x042C7C beq $42c8a */
    wr8(m, rd32(m, r->a[6] - 0x1Cu), 0x70u);                            /* 0x042C7E move.b #$70,([$ffe4,a6],$0) */
    wr8(m, r->a[6] - 0x1u, 0xFFu);                                      /* 0x042C86 st -$1(a6) */
L_042C8A:
    push_word(m, r, 0x0001u);                                           /* 0x042C8A move.w #$1,-(a7) */
    push_long(m, r, 0x00042C92u); r->pc = 0x00000A86u; return 0;        /* 0x042C8E jsr $a86.w */
L_042C92:
    r->a[7] += 2u;                                                      /* 0x042C92 addq.l #2,a7 */
    if (rd8(m, r->a[6] - 0x1u) == 0u) goto L_042CA8;                    /* 0x042C94 tst.b -$1(a6); 0x042C98 beq $42ca8 */
    wr8(m, r->a[6] - 0x1u, 0u);                                         /* 0x042C9A sf -$1(a6) */
    wr8(m, r->a[6] - 0x14u, (uint8_t)(rd8(m, r->a[6] - 0x14u) & ~0x02u)); /* 0x042C9E bclr #1,-$14(a6) */
    push_long(m, r, 0x00042CA8u); if (Kk_042F0A(m, r) < 0) return -1;   /* 0x042CA4 jsr $42f0a(pc) */
L_042CA8:
    if (rd8(m, r->a[5] + 0x4562u) != 0x10u) goto L_042CB6;              /* 0x042CA8 cmpi.b #$10,$4562(a5); 0x042CAE bne $42cb6 */
    if (rd16(m, r->a[6] - 0x20u) == 0u) goto L_042CFC;                  /* 0x042CB0 tst.w -$20(a6); 0x042CB4 beq $42cfc */
L_042CB6:
    if (rd8(m, r->a[5] + 0x4562u) != 0x11u) goto L_042CC4;              /* 0x042CB6 cmpi.b #$11,$4562(a5); 0x042CBC bne $42cc4 */
    if (rd16(m, r->a[6] - 0x20u) != 0u) goto L_042CFC;                  /* 0x042CBE tst.w -$20(a6); 0x042CC2 bne $42cfc */
L_042CC4:
    if (rd8(m, r->a[5] + 0x4560u) != 0u) goto L_042CDC;                 /* 0x042CC4 tst.b $4560(a5); 0x042CC8 bne $42cdc */
    if (rd8(m, r->a[5] + 0x4563u) != 0u) goto L_042D08;                 /* 0x042CCA tst.b $4563(a5); 0x042CCE bne $42d08 */
    push_long(m, r, 0x00042CD4u); if (Kk_042DD4(m, r) < 0) return -1;   /* 0x042CD0 jsr $42dd4(pc) */
    if ((r->sr & 0x0004u) == 0u) goto L_042B04;                         /* 0x042CD4 bne $42b04 (flags of $42dd4) */
    goto L_042B94;                                                      /* 0x042CD8 bra $42b94 */
L_042CDC:
    push_long(m, r, 0x00042CE0u); if (Kk_042E4C(m, r) < 0) return -1;   /* 0x042CDC jsr $42e4c(pc) */
    push_word(m, r, 0x0001u);                                           /* 0x042CE0 move.w #$1,-(a7) */
    push_long(m, r, 0x00042CE8u); r->pc = 0x00000A86u; return 0;        /* 0x042CE4 jsr $a86.w */
L_042CE8:
    r->a[7] += 2u;                                                      /* 0x042CE8 addq.l #2,a7 */
    goto L_042CDC;                                                      /* 0x042CEA bra $42cdc */
L_042CEC:
    push_long(m, r, 0x00042CF0u); if (Kk_042EB2(m, r) < 0) return -1;   /* 0x042CEC jsr $42eb2(pc) */
    push_word(m, r, 0x0001u);                                           /* 0x042CF0 move.w #$1,-(a7) */
    push_long(m, r, 0x00042CF8u); r->pc = 0x00000A86u; return 0;        /* 0x042CF4 jsr $a86.w */
L_042CF8:
    r->a[7] += 2u;                                                      /* 0x042CF8 addq.l #2,a7 */
    goto L_042CEC;                                                      /* 0x042CFA bra $42cec */
L_042CFC:
    wr8(m, rd32(m, r->a[6] - 0x1Cu), 0x10u);                            /* 0x042CFC move.b #$10,([$ffe4,a6],$0) */
    push_long(m, r, 0x00042D08u); r->pc = 0x00000CFEu; return 0;        /* 0x042D04 jsr $cfe.w */
L_042D08:
    wr8(m, rd32(m, r->a[6] - 0x1Cu), 0x70u);                            /* 0x042D08 move.b #$70,([$ffe4,a6],$0) */
    push_long(m, r, 0x00042D14u); if (Kk_042E4C(m, r) < 0) return -1;   /* 0x042D10 jsr $42e4c(pc) */
    push_word(m, r, 0x0001u);                                           /* 0x042D14 move.w #$1,-(a7) */
    push_long(m, r, 0x00042D1Cu); r->pc = 0x00000A86u; return 0;        /* 0x042D18 jsr $a86.w */
L_042D1C:
    r->a[7] += 2u;                                                      /* 0x042D1C addq.l #2,a7 */
    wr8(m, r->a[6] - 0x14u, (uint8_t)(rd8(m, r->a[6] - 0x14u) & ~0x02u)); /* 0x042D1E bclr #1,-$14(a6) */
    push_long(m, r, 0x00042D28u); if (Kk_042F0A(m, r) < 0) return -1;   /* 0x042D24 jsr $42f0a(pc) */
    if (rd8(m, r->a[5] + 0x4560u) != 0u) goto L_042CDC;                 /* 0x042D28 tst.b $4560(a5); 0x042D2C bne $42cdc */
    wr32(m, r->a[6] - 0x10u, 0u);                                       /* 0x042D2E clr.l -$10(a6) */
    r->d[7] = 0u;                                                       /* 0x042D32 moveq #$0,d7 */
L_042D34:
    push_long(m, r, 0x00042D38u); if (Kk_042EB2(m, r) < 0) return -1;   /* 0x042D34 jsr $42eb2(pc) */
    r->d[6] = rd32(m, r->a[6] - 0x8u);                                  /* 0x042D38 move.l -$8(a6),d6 */
    if (r->d[6] >= 0x00F00000u) goto L_042D60;                          /* 0x042D3C cmpi.l #$f00000,d6; 0x042D42 bcc $42d60 */
    r->d[7] = r->d[7] + 0x00004000u;                                    /* 0x042D44 addi.l #$4000,d7 */
    r->d[6] = r->d[6] + r->d[7];                                        /* 0x042D4A add.l d7,d6 */
    wr32(m, r->a[6] - 0x8u, r->d[6]);                                   /* 0x042D4C move.l d6,-$8(a6) */
    if (r->d[6] < 0x00F00000u) goto L_042D60;                           /* 0x042D50 cmpi.l #$f00000,d6; 0x042D56 bcs $42d60 */
    wr32(m, r->a[6] - 0x8u, 0x00F00000u);                               /* 0x042D58 move.l #$f00000,-$8(a6) */
L_042D60:
    r->d[6] = (r->d[6] >> 16) | (r->d[6] << 16);                        /* 0x042D60 swap d6 */
    if (rd16(m, r->a[6] - 0x20u) != 0u) goto L_042D94;                  /* 0x042D62 tst.w -$20(a6); 0x042D66 bne $42d94 */
    r->d[2] = 1u;                                                       /* 0x042D68 moveq #$1,d2 */
    r->d[2] = (r->d[2] >> 16) | (r->d[2] << 16);                        /* 0x042D6A swap d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)r->d[6]);                     /* 0x042D6C move.w d6,d2 */
    r->d[0] = set_word(r->d[0], 0x00A0u);                               /* 0x042D6E move.w #$a0,d0 */
    r->d[1] = set_word(r->d[1], 0x0070u);                               /* 0x042D72 move.w #$70,d1 */
    push_long(m, r, 0x00042D7Cu); if (Kk_029E20(m, r) < 0) return -1;   /* 0x042D76 jsr $29e20.l */
    wr32(m, r->a[5] - 0x7ED4u, r->d[0]);                                /* 0x042D7C move.l d0,-$7ed4(a5) */
    r->d[1] = r->d[1] + 0x00010000u;                                    /* 0x042D80 addi.l #$10000,d1 */
    wr32(m, r->a[5] - 0x7EDCu, r->d[1]);                                /* 0x042D86 move.l d1,-$7edc(a5) */
    wr8(m, r->a[5] + 0x40CAu, (uint8_t)r->d[2]);                        /* 0x042D8A move.b d2,$40ca(a5) */
    wr8(m, r->a[5] + 0x40CFu, (uint8_t)r->d[3]);                        /* 0x042D8E move.b d3,$40cf(a5) */
    goto L_042DBE;                                                      /* 0x042D92 bra $42dbe */
L_042D94:
    r->d[2] = 3u;                                                       /* 0x042D94 moveq #$3,d2 */
    r->d[2] = (r->d[2] >> 16) | (r->d[2] << 16);                        /* 0x042D96 swap d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)r->d[6]);                     /* 0x042D98 move.w d6,d2 */
    r->d[0] = set_word(r->d[0], 0x00A0u);                               /* 0x042D9A move.w #$a0,d0 */
    r->d[1] = set_word(r->d[1], 0x0070u);                               /* 0x042D9E move.w #$70,d1 */
    push_long(m, r, 0x00042DA8u); if (Kk_029E20(m, r) < 0) return -1;   /* 0x042DA2 jsr $29e20.l */
    wr32(m, r->a[5] - 0x7EB4u, r->d[0]);                                /* 0x042DA8 move.l d0,-$7eb4(a5) */
    r->d[1] = r->d[1] + 0x00010000u;                                    /* 0x042DAC addi.l #$10000,d1 */
    wr32(m, r->a[5] - 0x7EBCu, r->d[1]);                                /* 0x042DB2 move.l d1,-$7ebc(a5) */
    wr8(m, r->a[5] + 0x40CEu, (uint8_t)r->d[2]);                        /* 0x042DB6 move.b d2,$40ce(a5) */
    wr8(m, r->a[5] + 0x40CBu, (uint8_t)r->d[3]);                        /* 0x042DBA move.b d3,$40cb(a5) */
L_042DBE:
    push_word(m, r, 0x0001u);                                           /* 0x042DBE move.w #$1,-(a7) */
    push_long(m, r, 0x00042DC6u); r->pc = 0x00000A86u; return 0;        /* 0x042DC2 jsr $a86.w */
L_042DC6:
    r->a[7] += 2u;                                                      /* 0x042DC6 addq.l #2,a7 */
    if (rd8(m, r->a[5] + 0x4560u) != 0u) goto L_042CEC;                 /* 0x042DC8 tst.b $4560(a5); 0x042DCC bne $42cec */
    goto L_042D34;                                                      /* 0x042DD0 bra $42d34 */
}
