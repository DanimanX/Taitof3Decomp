/* ROM 0x00E330, 0x00E3D2, 0x00E44C, 0x00E48A: reaction to a hit (A2+0x58 of the table at 0x00CD98), numbers 0x2E, 0x2F and two more: jump back up on the feet,
 * wait on the spot until the script ends with task 0x26 every 8 frames, start of a high fall (0x00D124), pull to the X of the opponent. */
#include "kk_auto.h"

/* 0x096D0A: sound with the number at 4(SP); 0x096D1A does the work */
static int sound_arg(const f3mem_t *m, f3regs_t *r)
{
    if ((rd8(m, r->a[5] + 0x1398u) & 0x80u) == 0u && (rd8(m, r->a[5] + 0x3156u) & 0x40u) == 0u) {
        r->a[7] += 4u;                                                 /* 0x096D18 rts (not run in this copy, not counted here: validated in another file) */
        return 0;
    }
    return Kk_096D1A(m, r);
}

/* jump into another routine, whose rts goes back to our caller (older C does not set r->pc there) */
static int tail(const f3mem_t *m, f3regs_t *r, int (*fn)(const f3mem_t *, f3regs_t *), uint32_t target)
{
    uint32_t sp = r->a[7], ret = rd32(m, sp);

    r->pc = target;
    if (fn(m, r) < 0) return -1;
    if (r->pc != 0x000A86u && r->a[7] == sp + 4u) r->pc = ret;
    return 0;
}

/* ROM 0x00E672 */
static int sKk_00E672(const f3mem_t *m, f3regs_t *r)
{
    (void)m;

    r->a[0] = 0x00E6DCu;                                               /* 0x00E672..0x00E676 lea.l $e6dc(pc), a0 ; bra.b $e6a0 */
    return tail(m, r, Kk_00E6A0, 0x00E6A0u);
}

/* ROM 0x005B2A */
static int sKk_005B2A(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    r->a[0] = 0x005B52u;                                               /* 0x005B2A lea.l $5b52(pc), a0 */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x56u));                  /* 0x005B2E move.w $56(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[0])); /* 0x005B32 add.w d0, d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0] + (uint32_t)((int32_t)(int16_t)r->d[0]))); /* 0x005B34 move.w (a0, d0.w), d0 */
    if ((int16_t)(uint16_t)r->d[0] < 0) goto L_005B50;                 /* 0x005B38 bmi.b $5b50 */
    r->d[1] = set_word(r->d[1], rd16(m, a2 + 0x14u));                  /* 0x005B3A move.w $14(a2), d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - 0x0006u)); /* 0x005B3E subq.w #$6, d1 */
    if ((uint16_t)r->d[1] == 0u) goto L_005B46;                        /* 0x005B40 beq.b $5b46 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x00F0u)); /* 0x005B42 addi.w #$f0, d0 */
L_005B46:
    push_word(m, r, (uint16_t)r->d[0]);                                /* 0x005B46 move.w d0, -(a7) */
    push_long(m, r, 0x005B4Eu);                                        /* 0x005B48 jsr $96d0a.l */
    if (sound_arg(m, r) < 0) return -1;
    r->a[7] += 0x2u;                                                   /* 0x005B4E addq.l #$2, a7 */
L_005B50:
    r->pc = rd32(m, r->a[7]);                                          /* 0x005B50 rts */
    r->a[7] += 4u;
    return 0;
}

int Kk_00E330(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x00E3D2u: goto L_00E3D2;
    case 0x00E44Cu: goto L_00E44C;
    case 0x00E48Au: goto L_00E48A;
    case 0x00E38Au: goto L_00E38A;
    case 0x00E41Cu: goto L_00E41C;
    case 0x00E508u: goto L_00E508;
    default: goto L_00E330;
    }
L_00E330:
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x00E330 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0x60000u);                                     /* 0x00E334 move.l #$60000, $3c(a2) */
    wr32(m, a2 + 0x40u, 0xFFFFC000u);                                  /* 0x00E33C move.l #$ffffc000, $40(a2) */
    wr32(m, a2 + 0x7Cu, 0u);                                           /* 0x00E344 clr.l $7c(a2) */
    wr32(m, a2 + 0x80u, 0u);                                           /* 0x00E348 clr.l $80(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x00E34C clr.w $62(a2) */
    wr16(m, a2 + 0x1Eu, 0u);                                           /* 0x00E350 clr.w $1e(a2) */
    if ((int32_t)rd32(m, a2 + 0x08u) >= 0x10000) goto L_00E366;        /* 0x00E354..0x00E35C cmpi.l #$10000, $8(a2) ; bge.b $e366 */
    wr32(m, a2 + 0x08u, 0x10000u);                                     /* 0x00E35E move.l #$10000, $8(a2) */
L_00E366:
    if ((rd8(m, a2 + 0x84u) & 0x01u) == 0u) goto L_00E378;             /* 0x00E366..0x00E36C btst.b #$0, $84(a2) ; beq.b $e378 */
    wr32(m, a2 + 0x34u, 0x28000u);                                     /* 0x00E36E..0x00E376 move.l #$28000, $34(a2) ; bra.b $e380 */
    goto L_00E380;
L_00E378:
    wr32(m, a2 + 0x34u, 0xFFFD8000u);                                  /* 0x00E378 move.l #$fffd8000, $34(a2) */
L_00E380:
    if ((int32_t)rd32(m, a2 + 0x08u) <= 0) goto L_00E38C;              /* 0x00E380..0x00E384 tst.l $8(a2) ; ble.b $e38c */
    push_long(m, r, 0x00E38Au);                                        /* 0x00E386 jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_00E38A:
    goto L_00E380;                                                     /* 0x00E38A bra.b $e380 */
L_00E38C:
    push_long(m, r, 0x00E390u);                                        /* 0x00E38C jsr $5b2a.w */
    if (sKk_005B2A(m, r) < 0) return -1;
    wr8(m, a2, (uint8_t)(rd8(m, a2) & 0x7Fu));                         /* 0x00E390 bclr.b #$7, $0(a2) */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x00E396 bclr.b #$5, $1(a2) */
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) & 0x7Fu));         /* 0x00E39C bclr.b #$7, $3(a2) */
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) & 0xDFu));         /* 0x00E3A2 bclr.b #$5, $3(a2) */
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) & 0xFBu));         /* 0x00E3A8 bclr.b #$2, $3(a2) */
    wr32(m, a2 + 0x08u, 0u);                                           /* 0x00E3AE clr.l $8(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x00E3B2 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x00E3B6 clr.l $40(a2) */
    wr16(m, a2 + 0x1Cu, rd16(m, a2 + 0xBCu));                          /* 0x00E3BA move.w $bc(a2), $1c(a2) */
    wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x20u));                          /* 0x00E3C0 move.w $20(a2), $1e(a2) */
    wr16(m, a2 + 0xA6u, 0x0014u);                                      /* 0x00E3C6 move.w #$14, $a6(a2) */
    r->a[0] = rd32(m, a2 + 0x78u);                                     /* 0x00E3CC movea.l $78(a2), a0 */
    r->pc = r->a[0];                                                   /* 0x00E3D0 jmp (a0) */
    return 0;
L_00E3D2:
    push_long(m, r, 0x00E3D6u);                                        /* 0x00E3D2 jsr $e672(pc) */
    if (sKk_00E672(m, r) < 0) return -1;
    if (rd16(m, a2 + 0x1Au) != 0x0004u) goto L_00E3F4;                 /* 0x00E3D6..0x00E3DC cmpi.w #$4, $1a(a2) ; bne.b $e3f4 */
    push_long(m, r, 0x00E3E2u);                                        /* 0x00E3DE jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x0001u)); /* 0x00E3E2 andi.w #$1, d0 */
    if ((uint16_t)r->d[0] == 0u) goto L_00E3F4;                        /* 0x00E3E6 beq.b $e3f4 */
    push_long(m, r, a2);                                               /* 0x00E3E8 move.l a2, -(a7) */
    push_word(m, r, 0x003Fu);                                          /* 0x00E3EA move.w #$3f, -(a7) */
    push_long(m, r, 0x00E3F2u);                                        /* 0x00E3EE jsr $cc4.w */
    if (Kk_000CC4(m, r) < 0) return -1;
    r->a[7] += 0x6u;                                                   /* 0x00E3F2 addq.l #$6, a7 */
L_00E3F4:
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) & 0x7Fu));         /* 0x00E3F4 bclr.b #$7, $3(a2) */
    wr32(m, a2 + 0x08u, 0u);                                           /* 0x00E3FA clr.l $8(a2) */
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x00E3FE clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x00E402 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x00E406 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x00E40A clr.l $40(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x00E40E clr.w $62(a2) */
L_00E412:
    if (rd16(m, a2 + 0x5Eu) != 0u) goto L_00E438;                      /* 0x00E412..0x00E416 tst.w $5e(a2) ; bne.b $e438 */
    push_long(m, r, 0x00E41Cu);                                        /* 0x00E418 jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_00E41C:
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x62u));                  /* 0x00E41C move.w $62(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x0007u)); /* 0x00E420 andi.w #$7, d0 */
    if ((uint16_t)r->d[0] != 0u) goto L_00E412;                        /* 0x00E424 bne.b $e412 */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x04u));                  /* 0x00E426 move.w $4(a2), d0 */
    push_long(m, r, r->d[0]);                                          /* 0x00E42A move.l d0, -(a7) */
    push_word(m, r, 0x0026u);                                          /* 0x00E42C move.w #$26, -(a7) */
    push_long(m, r, 0x00E434u);                                        /* 0x00E430 jsr $cc4.w */
    if (Kk_000CC4(m, r) < 0) return -1;
    r->a[7] += 0x6u;                                                   /* 0x00E434..0x00E436 addq.l #$6, a7 ; bra.b $e412 */
    goto L_00E412;
L_00E438:
    wr16(m, a2 + 0x5Eu, 0u);                                           /* 0x00E438 clr.w $5e(a2) */
    wr16(m, a2 + 0xA6u, 0x0014u);                                      /* 0x00E43C move.w #$14, $a6(a2) */
    push_long(m, r, 0x00E446u);                                        /* 0x00E442 jsr $7c74.w */
    if (Kk_007C74(m, r) < 0) return -1;
    r->a[0] = rd32(m, a2 + 0x78u);                                     /* 0x00E446 movea.l $78(a2), a0 */
    r->pc = r->a[0];                                                   /* 0x00E44A jmp (a0) */
    return 0;
L_00E44C:
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) & 0x7Fu));         /* 0x00E44C bclr.b #$7, $3(a2) */
    r->d[0] = 0x20000u;                                                /* 0x00E452 move.l #$20000, d0 */
    r->d[1] = 0x90000u;                                                /* 0x00E458 move.l #$90000, d1 */
    r->d[2] = 0xFFFFC000u;                                             /* 0x00E45E move.l #$ffffc000, d2 */
    if ((int16_t)rd16(m, a2 + 0x60u) >= 0) { r->pc = 0x00D124u; return 0; } /* 0x00E464..0x00E468 tst.w $60(a2) ; bpl.w $d124 */
    wr16(m, r->a[5] + 0x13A8u, 0x0200u);                               /* 0x00E46C move.w #$200, $13a8(a5) */
    wr8(m, r->a[5] + 0x139Au, 0xFFu);                                  /* 0x00E472 st.b $139a(a5) */
    wr16(m, a2 + 0x64u, 0x001Eu);                                      /* 0x00E476 move.w #$1e, $64(a2) */
    wr16(m, rd32(m, a2 + 0x6Cu) + 0x64u, 0x001Eu);                     /* 0x00E47C..0x00E486 move.w #$1e, ([$6c, a2], $64) ; bra.w $d124 */
    r->pc = 0x00D124u; return 0;
L_00E48A:
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) & 0x7Fu));         /* 0x00E48A bclr.b #$7, $3(a2) */
    if ((int16_t)rd16(m, a2 + 0x60u) >= 0) goto L_00E4AA;              /* 0x00E490..0x00E494 tst.w $60(a2) ; bpl.b $e4aa */
    wr8(m, r->a[5] + 0x139Au, 0xFFu);                                  /* 0x00E496 st.b $139a(a5) */
    wr16(m, a2 + 0x64u, 0x001Eu);                                      /* 0x00E49A move.w #$1e, $64(a2) */
    wr16(m, rd32(m, a2 + 0x6Cu) + 0x64u, 0x001Eu);                     /* 0x00E4A0 move.w #$1e, ([$6c, a2], $64) */
L_00E4AA:
    push_long(m, r, 0x00E4AEu);                                        /* 0x00E4AA jsr $7c74.w */
    if (Kk_007C74(m, r) < 0) return -1;
    wr16(m, a2 + 0x1Eu, 0u);                                           /* 0x00E4AE clr.w $1e(a2) */
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x00E4B2 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x00E4B6 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x00E4BA clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x00E4BE clr.l $40(a2) */
    r->a[3] = r->a[4];                                                 /* 0x00E4C2 movea.l a4, a3 */
    r->d[7] = rd32(m, rd32(m, a2 + 0x6Cu) + 0x04u);                    /* 0x00E4C4 move.l ([$6c, a2], $4), d7 */
    r->d[0] = r->d[7];                                                 /* 0x00E4CC move.l d7, d0 */
    r->d[0] -= rd32(m, a2 + 0x04u);                                    /* 0x00E4CE sub.l $4(a2), d0 */
    if (r->d[0] == 0u) goto L_00E4E8;                                  /* 0x00E4D2 beq.b $e4e8 */
    if ((int32_t)r->d[0] < 0) goto L_00E4E0;                           /* 0x00E4D4 bmi.b $e4e0 */
    wr32(m, a2 + 0x34u, 0x50000u);                                     /* 0x00E4D6..0x00E4DE move.l #$50000, $34(a2) ; bra.b $e4e8 */
    goto L_00E4E8;
L_00E4E0:
    wr32(m, a2 + 0x34u, 0xFFFB0000u);                                  /* 0x00E4E0 move.l #$fffb0000, $34(a2) */
L_00E4E8:
    if ((int32_t)rd32(m, a2 + 0x34u) < 0) goto L_00E4F8;               /* 0x00E4E8..0x00E4EC tst.l $34(a2) ; bmi.b $e4f8 */
    r->d[0] = r->d[7];                                                 /* 0x00E4EE move.l d7, d0 */
    r->d[0] -= rd32(m, a2 + 0x04u);                                    /* 0x00E4F0 sub.l $4(a2), d0 */
    if ((int32_t)r->d[0] <= 0) goto L_00E50E;                          /* 0x00E4F4 ble.b $e50e */
    goto L_00E500;                                                     /* 0x00E4F6 bra.b $e500 */
L_00E4F8:
    r->d[0] = r->d[7];                                                 /* 0x00E4F8 move.l d7, d0 */
    r->d[0] -= rd32(m, a2 + 0x04u);                                    /* 0x00E4FA sub.l $4(a2), d0 */
    if ((int32_t)r->d[0] >= 0) goto L_00E50E;                          /* 0x00E4FE bpl.b $e50e */
L_00E500:
    push_long(m, r, r->a[3]);                                          /* 0x00E500 movem.l a3, -(a7) */
    push_long(m, r, 0x00E508u);                                        /* 0x00E504 jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_00E508:
    r->a[3] = rd32(m, r->a[7]);                                        /* 0x00E508 movem.l (a7)+, a3 */
    r->a[7] += 4u;
    goto L_00E4E8;                                                     /* 0x00E50C bra.b $e4e8 */
L_00E50E:
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x00E50E clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x00E512 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0x30000u);                                     /* 0x00E516 move.l #$30000, $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x00E51E clr.l $40(a2) */
    r->d[6] = set_word(r->d[6], rd16(m, a2 + 0x04u));                  /* 0x00E522 move.w $4(a2), d6 */
    r->d[7] = set_word(r->d[7], 0x001Eu);                              /* 0x00E526 move.w #$1e, d7 */
    wr16(m, a2 + 0xC4u, 0x0040u);                                      /* 0x00E52A move.w #$40, $c4(a2) */
    wr32(m, r->a[5] + 0x615Au, 0x10u);                                 /* 0x00E530 move.l #$10, $615a(a5) */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) == 0u) { r->pc = 0x00E546u; return 0; } /* 0x00E538..0x00E53E btst.b #$0, $c(a2) ; beq.b $e546 */
    r->pc = 0x00E540u; return 0;
}
