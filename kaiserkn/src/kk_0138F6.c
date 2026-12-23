/* ROM 0x0138F6: fighter move code reached through the jump table at 0x012392: 0x0138F6 (animation 0x69, sound
 * 0x07/0x08/0x8D). */
#include "kk_auto.h"

/* movem.l d0,-(a7) ; move.w #sound,d0 ; jsr $7c16.l ; movem.l (a7)+,d0 */
static int play_sound(const f3mem_t *m, f3regs_t *r, uint16_t sound, uint32_t ret)
{
    push_long(m, r, r->d[0]);
    r->d[0] = set_word(r->d[0], sound);
    push_long(m, r, ret);
    if (Kk_007C16(m, r) < 0) return -1;
    r->d[0] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    return 0;
}

/* 0x096C5C: copy length-prefixed sound command packet at A5+0x76A2 into ring buffer at A1. */
static void sKk_096C5C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[5] + 0x76A2u;                               /* 0x096C5C lea.l $76a2(a5),a2 */
    uint16_t d0w = rd8(m, a2++);                                   /* 0x096C60..0x096C62 moveq #0,d0 ; move.b (a2)+,d0 */
    uint16_t d1w = (uint16_t)r->d[1];

    wr8(m, r->a[1] + (uint32_t)(int32_t)(int16_t)d1w, (uint8_t)d0w); /* 0x096C64 move.b d0,(a1,d1.w) */
    d0w = (uint16_t)(d0w - 1u);                                    /* 0x096C68 subq.w #$1,d0 */
    for (;;) {                                                     /* 0x096C6A bra.b $96c70 */
        d1w = (uint16_t)((d1w + 1u) & 0x03FFu);                    /* 0x096C70..0x096C72 addq.w #$1,d1 ; andi.w #$3ff,d1 */
        if (d0w-- == 0u) {                                         /* 0x096C76 dbra d0,$96c6c */
            break;
        }
        wr8(m, r->a[1] + (uint32_t)(int32_t)(int16_t)d1w, rd8(m, a2++)); /* 0x096C6C move.b (a2)+,(a1,d1.w) */
    }
    r->d[0] = (uint32_t)d0w;                                       /* d0 high word was 0, low ends at 0xFFFF */
    r->d[1] = set_word(r->d[1], d1w);
    r->a[2] = a2;
}

/* 0x096ED4: dispatch a sound stop/cleanup command for table entry arg0. */
static int sKk_096ED4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t save_sp = r->a[7];
    uint32_t d0_s = r->d[0], d1_s = r->d[1], d2_s = r->d[2];
    uint32_t a0_s = r->a[0], a1_s = r->a[1], a2_s = r->a[2], a3_s = r->a[3];
    uint16_t d0w, d1w;
    uint32_t a0, a1;
    int16_t disp;

    /* 0x096ED4 movem.l d0-d2/a0-a3,-(a7) */
    push_long(m, r, a3_s);
    push_long(m, r, a2_s);
    push_long(m, r, a1_s);
    push_long(m, r, a0_s);
    push_long(m, r, d2_s);
    push_long(m, r, d1_s);
    push_long(m, r, d0_s);

    d0w = rd16(m, r->a[7] + 0x20u);                                /* 0x096ED8 move.w $20(a7),d0 */
    a1 = 0x00C00000u;                                              /* 0x096EDC lea.l $c00000.l,a1 */
    d1w = rd16(m, a1 + 0x480u) >> 1;                               /* 0x096EE2..0x096EE6 move.w $480(a1),d1 ; lsr.w #$1,d1 */
    a0 = rd32(m, a5 + 0x761Cu);                                    /* 0x096EE8 movea.l $761c(a5),a0 */
    a0 = rd32(m, a0 + (uint32_t)(int32_t)(int16_t)d0w * 4u);       /* 0x096EEC movea.l (a0,d0.w*4),a0 */
    d0w = rd8(m, a0++);                                            /* 0x096EF0..0x096EF2 moveq #0,d0 ; move.b (a0)+,d0 */
    disp = (int16_t)rd16(m, 0x00096F0Cu + (uint32_t)(int32_t)(int16_t)d0w * 2u); /* 0x096EF4 move.w $96f0c(pc,d0.w*2),d0 */
    r->d[0] = (uint32_t)(uint16_t)disp;
    r->d[1] = set_word(r->d[1], d1w);
    r->a[0] = a0;
    r->a[1] = a1;

    push_long(m, r, 0x00096F00u);                                  /* 0x096EFC jsr $96f0c(pc,d0.w) */
    {
        uint32_t tgt = (uint32_t)(0x00096F0C + disp);
        if (tgt == 0x00096F16u) {
            uint8_t idx = (uint8_t)(rd8(m, r->a[0]) & 0x7Fu);      /* 0x096F16..0x096F1A */
            uint32_t tbl = a5 + 0x7622u;                           /* 0x096F1E lea.l $7622(a5),a2 */
            uint8_t d2b = rd8(m, tbl + idx);                       /* 0x096F22 move.b (a2,d0.w),d2 */
            if (d2b != 0u) {                                       /* 0x096F26 beq.b $96f4c */
                wr8(m, tbl + idx, 0u);                             /* 0x096F28 clr.b (a2,d0.w) */
                wr16(m, a5 + 0x76A2u, 0x0486u);                    /* 0x096F2C..0x096F30 */
                wr8(m, a5 + 0x76A4u, d2b);                         /* 0x096F34 */
                wr8(m, a5 + 0x76A5u, 0u);                          /* 0x096F36 */
                push_long(m, r, 0x00096F3Eu);                      /* 0x096F3A bsr.w $96c5c */
                sKk_096C5C(m, r);
                r->a[7] += 4u;                                     /* rts of 096C5C */
                wr16(m, a5 + 0x76A2u, 0x0382u);                    /* 0x096F3E..0x096F42 */
                wr8(m, a5 + 0x76A4u, d2b);                         /* 0x096F46 */
                push_long(m, r, 0x00096F4Cu);                      /* 0x096F48 bsr.w $96c5c */
                sKk_096C5C(m, r);
                r->a[7] += 4u;                                     /* rts of 096C5C */
            }
            r->a[7] += 4u;                                         /* 0x096F4C rts */
        } else if (tgt == 0x00096F4Eu) {
            /* 0x096F4E (no capture reaches it yet, not counted) */
            uint16_t idx = (uint16_t)((((int16_t)rd8(m, r->a[0]) - 1) << 3));
            idx = (uint16_t)((idx & 0xFF00u) | (uint8_t)((uint8_t)idx + rd8(m, r->a[0] + 2u)));
            uint32_t p3 = a5 + 0x7C0Eu + (uint32_t)(int32_t)(int16_t)idx * 2u;
            if (rd16(m, p3) != 0u) {
                uint32_t p2 = a5 + 0x7BFFu + (uint32_t)(int32_t)(int16_t)idx;
                uint8_t b = rd8(m, p2);
                if (b != 0u) {
                    wr16(m, p3, 0u);
                    wr8(m, p2, 0u);
                    wr16(m, a5 + 0x76A2u, 0x058Fu);
                    wr8(m, a5 + 0x76A4u, rd8(m, r->a[0]));
                    wr8(m, a5 + 0x76A5u, rd8(m, r->a[0] + 2u));
                    wr8(m, a5 + 0x76A6u, b);
                    push_long(m, r, 0x00096F88u);
                    sKk_096C5C(m, r);
                    r->a[7] += 4u;
                }
            }
            r->a[7] += 4u;                                         /* 0x096F88 rts */
        } else if (tgt == 0x00096F8Au) {
            /* 0x096F8A (no capture reaches it yet, not counted) */
            r->a[7] += 4u;                                         /* 0x096F8A rts */
        } else {
            return -1;
        }
    }

    d1w = (uint16_t)(r->d[1] << 1);                                /* 0x096F00 add.w d1,d1 */
    wr16(m, a1 + 0x480u, d1w);                                     /* 0x096F02 move.w d1,$480(a1) */

    /* 0x096F06 movem.l (a7)+,d0-d2/a0-a3 */
    r->d[0] = d0_s;
    r->d[1] = d1_s;
    r->d[2] = d2_s;
    r->a[0] = a0_s;
    r->a[1] = a1_s;
    r->a[2] = a2_s;
    r->a[3] = a3_s;
    r->a[7] = save_sp + 4u;                                        /* 0x096F0A rts */
    return 0;
}
int Kk_0138F6(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x013A56u: goto L_013A56;
    default: goto L_0138F6;
    }
L_0138F6:
    wr16(m, a2 + 0x5Au, 0x0069u);                                      /* 0x0138F6 move.w #$69, $5a(a2) */
    push_long(m, r, 0x013900u);                                        /* 0x0138FC jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    if (play_sound(m, r, 0x07u, 0x01390Eu) < 0) return -1;             /* 0x013900..0x01390E jsr $7c16.l, sound 0x07 */
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x013912 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x013916 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x01391A clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x01391E clr.l $40(a2) */
    wr16(m, a2 + 0x5Cu, 0x0005u);                                      /* 0x013922 move.w #$5, $5c(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x013928 clr.w $62(a2) */
    wr16(m, a2 + 0x9Au, 0u);                                           /* 0x01392C clr.w $9a(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                      /* 0x013930 move.w #$b, $10(a2) */
    wr16(m, a2 + 0x54u, 0u);                                           /* 0x013936 clr.w $54(a2) */
    push_long(m, r, 0x01393Eu);                                        /* 0x01393A jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
    r->d[7] = 0x0u;                                                    /* 0x01393E moveq #$0, d7 */
    r->a[0] = 0x013864u;                                               /* 0x013940 lea.l $13864(pc), a0 */
    if (rd16(m, a2 + 0xF0u) == 0u) goto L_01394E;                      /* 0x013944..0x013948 tst.w $f0(a2) ; beq.b $1394e */
    r->a[0] = 0x0138A4u;                                               /* 0x01394A lea.l $138a4(pc), a0 */
L_01394E:
    if (rd16(m, a2 + 0x14u) != 0x0006u) goto L_013962;                 /* 0x01394E..0x013954 cmpi.w #$6, $14(a2) ; bne.b $13962 */
    r->d[0] = 0x1180001Fu;                                             /* 0x013956 move.l #$1180001f, d0 */
    push_long(m, r, 0x013960u);                                        /* 0x01395C jsr $27fa.w */
    if (Kk_0027FA(m, r) < 0) return -1;
    goto L_01396C;                                                     /* 0x013960 bra.b $1396c */
L_013962:
    r->d[0] = 0x11A0001Fu;                                             /* 0x013962 move.l #$11a0001f, d0 */
    push_long(m, r, 0x01396Cu);                                        /* 0x013968 jsr $27fa.w */
    if (Kk_0027FA(m, r) < 0) return -1;
L_01396C:
    if (rd16(m, a2 + 0x5Eu) != 0u) goto L_013A5A;                      /* 0x01396C..0x013970 tst.w $5e(a2) ; bne.w $13a5a */
    if (rd16(m, a2 + 0x34u) != 0u) goto L_0139CE;                      /* 0x013974..0x013978 tst.w $34(a2) ; bne.b $139ce */
    if (rd8(m, r->a[4] + 0x06u) != 0x04u) goto L_013A10;               /* 0x01397A..0x013980 cmpi.b #$4, $6(a4) ; bne.w $13a10 */
    wr32(m, a2 + 0x34u, 0x18000u);                                     /* 0x013984 move.l #$18000, $34(a2) */
    if (play_sound(m, r, 0x08u, 0x01399Au) < 0) return -1;             /* 0x01398C..0x01399A jsr $7c16.l, sound 0x08 */
    if (play_sound(m, r, 0x8Du, 0x0139ACu) < 0) return -1;             /* 0x01399E..0x0139AC jsr $7c16.l, sound 0x8D */
    wr16(m, a2 + 0x12u, 0x0018u);                                      /* 0x0139B0 move.w #$18, $12(a2) */
    if (rd16(m, a2 + 0x14u) == 0x0006u) goto L_0139C2;                 /* 0x0139B6..0x0139BC cmpi.w #$6, $14(a2) ; beq.b $139c2 */
    wr16(m, a2 + 0x12u, (uint16_t)(rd16(m, a2 + 0x12u) + 0x0002u));    /* 0x0139BE addq.w #$2, $12(a2) */
L_0139C2:
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) == 0u) goto L_0139CE;             /* 0x0139C2..0x0139C8 btst.b #$0, $c(a2) ; beq.b $139ce */
    wr32(m, a2 + 0x34u, 0u - rd32(m, a2 + 0x34u));                     /* 0x0139CA neg.l $34(a2) */
L_0139CE:
    if ((uint16_t)r->d[7] != 0u) goto L_0139E6;                        /* 0x0139CE..0x0139D0 tst.w d7 ; bne.b $139e6 */
    r->d[0] = set_word(r->d[0], 0x0067u);                              /* 0x0139D2 move.w #$67, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + rd16(m, a2 + 0x14u))); /* 0x0139D6 add.w $14(a2), d0 */
    push_long(m, r, a2);                                               /* 0x0139DA move.l a2, -(a7) */
    push_word(m, r, (uint16_t)r->d[0]);                                /* 0x0139DC move.w d0, -(a7) */
    push_long(m, r, 0x0139E2u);                                        /* 0x0139DE jsr $cc4.w */
    if (Kk_000CC4(m, r) < 0) return -1;
    r->a[7] += 0x6u;                                                   /* 0x0139E2 addq.l #$6, a7 */
    r->d[7] = 0xFFFFFFFFu;                                             /* 0x0139E4 moveq #$ff, d7 */
L_0139E6:
    if (rd16(m, a2 + 0x34u) == 0u) goto L_013A10;                      /* 0x0139E6..0x0139EA tst.w $34(a2) ; beq.b $13a10 */
    if (rd8(m, r->a[4] + 0x06u) != 0x05u) goto L_013A10;               /* 0x0139EC..0x0139F2 cmpi.b #$5, $6(a4) ; bne.b $13a10 */
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x0139F4 clr.l $34(a2) */
    wr16(m, a2 + 0x12u, 0x0010u);                                      /* 0x0139F8 move.w #$10, $12(a2) */
    if (rd16(m, a2 + 0x14u) == 0x0006u) goto L_013A52;                 /* 0x0139FE..0x013A04 cmpi.w #$6, $14(a2) ; beq.w $13a52 */
    wr16(m, a2 + 0x12u, (uint16_t)(rd16(m, a2 + 0x12u) + 0x0002u));    /* 0x013A08..0x013A0C addq.w #$2, $12(a2) ; bra.w $13a52 */
    goto L_013A52;
L_013A10:
    if (rd8(m, r->a[4] + 0x06u) == 0u) goto L_013A52;                  /* 0x013A10..0x013A14 tst.b $6(a4) ; beq.b $13a52 */
    if ((int8_t)rd8(m, r->a[4] + 0x06u) > 0x3) goto L_013A52;          /* 0x013A16..0x013A1C cmpi.b #$3, $6(a4) ; bgt.b $13a52 */
    r->a[0] = rd32(m, a2 + 0xAAu);                                     /* 0x013A1E movea.l $aa(a2), a0 */
    r->a[0] += (uint32_t)(int32_t)(int16_t)0x000Au;                    /* 0x013A22 adda.w #$a, a0 */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x16u));                  /* 0x013A26 move.w $16(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0151u)); /* 0x013A2A addi.w #$151, d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] + rd8(m, r->a[4] + 0x06u)); /* 0x013A2E add.b $6(a4), d0 */
    wr16(m, r->a[0], (uint16_t)r->d[0]); r->a[0] += 2u;                /* 0x013A32 move.w d0, (a0)+ */
    wr16(m, r->a[0], 0x0000u); r->a[0] += 2u;                          /* 0x013A34 move.w #$0, (a0)+ */
    wr16(m, r->a[0], 0x0000u); r->a[0] += 2u;                          /* 0x013A38 move.w #$0, (a0)+ */
    wr16(m, r->a[0], rd16(m, a2 + 0x10u)); r->a[0] += 2u;              /* 0x013A3C move.w $10(a2), (a0)+ */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x12u));                  /* 0x013A40 move.w $12(a2), d0 */
    if ((int16_t)(uint16_t)r->d[0] >= 0x18) goto L_013A4C;             /* 0x013A44..0x013A48 cmpi.w #$18, d0 ; bge.b $13a4c */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0008u)); /* 0x013A4A addq.w #$8, d0 */
L_013A4C:
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] | rd16(m, a2 + 0x0Cu))); /* 0x013A4C or.w $c(a2), d0 */
    wr16(m, r->a[0], (uint16_t)r->d[0]); r->a[0] += 2u;                /* 0x013A50 move.w d0, (a0)+ */
L_013A52:
    push_long(m, r, 0x013A56u);                                        /* 0x013A52 jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_013A56:
    goto L_01396C;                                                     /* 0x013A56 bra.w $1396c */
L_013A5A:
    push_word(m, r, 0x008Du);                                          /* 0x013A5A move.w #$8d, -(a7) */
    push_long(m, r, 0x013A64u);                                        /* 0x013A5E jsr $96ed4.l */
    if (sKk_096ED4(m, r) < 0) return -1;
    r->a[7] += 0x2u;                                                   /* 0x013A64 addq.l #$2, a7 */
    push_word(m, r, 0x017Du);                                          /* 0x013A66 move.w #$17d, -(a7) */
    push_long(m, r, 0x013A70u);                                        /* 0x013A6A jsr $96ed4.l */
    if (sKk_096ED4(m, r) < 0) return -1;
    r->a[7] += 0x2u;                                                   /* 0x013A70 addq.l #$2, a7 */
    r->d[0] = set_word(r->d[0], 0x0067u);                              /* 0x013A72 move.w #$67, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + rd16(m, a2 + 0x14u))); /* 0x013A76 add.w $14(a2), d0 */
    push_word(m, r, (uint16_t)r->d[0]);                                /* 0x013A7A move.w d0, -(a7) */
    push_long(m, r, 0x013A80u);                                        /* 0x013A7C jsr $b56.w */
    r->pc = 0x000B56u;
    if (Kk_000B56(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;                          /* this task stopped its own group */
    r->a[7] += 0x2u;                                                   /* 0x013A80 addq.l #$2, a7 */
    wr16(m, a2 + 0x5Cu, 0u);                                           /* 0x013A82 clr.w $5c(a2) */
    wr16(m, a2 + 0x5Eu, 0u);                                           /* 0x013A86..0x013A8A clr.w $5e(a2) ; bra.w $12384 */
    r->pc = 0x012384u; return 0;
}
