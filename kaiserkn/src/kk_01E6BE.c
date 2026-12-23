/* ROM 0x01E6BE: fighter code, one entry per move (A2+0x58 = move number, reached with jmp through a word table); table
 * 0x01E0A2: 0x01E6BE (move 25), 0x01E6D6 (move 26), 0x01E6EA (move 27), 0x01E6FE (move 28), 0x01E712 (move 2D), 0x01E7E0 (move
 * 35). */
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

/* 0x096D0A: sound with the number at 4(SP); 0x096D1A does the work */
static int sound_arg(const f3mem_t *m, f3regs_t *r)
{
    if ((rd8(m, r->a[5] + 0x1398u) & 0x80u) == 0u && (rd8(m, r->a[5] + 0x3156u) & 0x40u) == 0u) {
        r->a[7] += 4u;                                                 /* 0x096D18 rts (not run in this copy, not counted here: validated in another file) */
        return 0;
    }
    return Kk_096D1A(m, r);
}

int Kk_01E6BE(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x01E6D6u: goto L_01E6D6;
    case 0x01E6EAu: goto L_01E6EA;
    case 0x01E6FEu: goto L_01E6FE;
    case 0x01E712u: goto L_01E712;
    case 0x01E7E0u: goto L_01E7E0;
    case 0x01E78Cu: goto L_01E78C;
    case 0x01E7C2u: goto L_01E7C2;
    case 0x01E81Cu: goto L_01E81C;
    case 0x01E844u: goto L_01E844;
    case 0x01E852u: goto L_01E852;
    case 0x01E85Cu: goto L_01E85C;
    default: goto L_01E6BE;
    }
L_01E6BE:
    wr32(m, a2 + 0xB8u, 0x1E6B8u);                                     /* 0x01E6BE move.l #$1e6b8, $b8(a2) */
    wr16(m, a2 + 0x10u, 0x000Cu);                                      /* 0x01E6C6 move.w #$c, $10(a2) */
    wr16(m, a2 + 0x5Au, 0x0010u);                                      /* 0x01E6CC..0x01E6D2 move.w #$10, $5a(a2) ; jmp $605a.w */
    r->pc = 0x00605Au; return 0;
L_01E6D6:
    wr32(m, a2 + 0xB8u, 0u);                                           /* 0x01E6D6 clr.l $b8(a2) */
    wr16(m, a2 + 0x10u, 0x000Cu);                                      /* 0x01E6DA move.w #$c, $10(a2) */
    wr16(m, a2 + 0x5Au, 0x0011u);                                      /* 0x01E6E0..0x01E6E6 move.w #$11, $5a(a2) ; jmp $605a.w */
    r->pc = 0x00605Au; return 0;
L_01E6EA:
    wr32(m, a2 + 0xB8u, 0u);                                           /* 0x01E6EA clr.l $b8(a2) */
    wr16(m, a2 + 0x10u, 0x000Au);                                      /* 0x01E6EE move.w #$a, $10(a2) */
    wr16(m, a2 + 0x5Au, 0x0012u);                                      /* 0x01E6F4..0x01E6FA move.w #$12, $5a(a2) ; jmp $605a.w */
    r->pc = 0x00605Au; return 0;
L_01E6FE:
    wr32(m, a2 + 0xB8u, 0u);                                           /* 0x01E6FE clr.l $b8(a2) */
    wr16(m, a2 + 0x10u, 0x000Au);                                      /* 0x01E702 move.w #$a, $10(a2) */
    wr16(m, a2 + 0x5Au, 0x0013u);                                      /* 0x01E708..0x01E70E move.w #$13, $5a(a2) ; jmp $605a.w */
    r->pc = 0x00605Au; return 0;
L_01E712:
    push_long(m, r, a2);                                               /* 0x01E712 move.l a2, -(a7) */
    push_word(m, r, 0x0061u);                                          /* 0x01E714 move.w #$61, -(a7) */
    push_long(m, r, 0x01E71Cu);                                        /* 0x01E718 jsr $cd2.w */
    if (Kk_000CD2(m, r) < 0) return -1;
    r->a[7] += 0x6u;                                                   /* 0x01E71C addq.l #$6, a7 */
    push_long(m, r, a2);                                               /* 0x01E71E move.l a2, -(a7) */
    push_word(m, r, 0x0017u);                                          /* 0x01E720 move.w #$17, -(a7) */
    push_long(m, r, 0x01E728u);                                        /* 0x01E724 jsr $cd2.w */
    if (Kk_000CD2(m, r) < 0) return -1;
    r->a[7] += 0x6u;                                                   /* 0x01E728 addq.l #$6, a7 */
    wr16(m, a2 + 0x5Au, 0x0014u);                                      /* 0x01E72A move.w #$14, $5a(a2) */
    push_long(m, r, 0x01E734u);                                        /* 0x01E730 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x01E734 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x01E738 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x01E73C clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x01E740 clr.l $40(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x01E744 clr.w $62(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                      /* 0x01E748 move.w #$b, $10(a2) */
    wr32(m, a2 + 0xB8u, 0u);                                           /* 0x01E74E clr.l $b8(a2) */
    push_word(m, r, rd16(m, a2 + 0x12u));                              /* 0x01E752 move.w $12(a2), -(a7) */
    wr16(m, a2 + 0x12u, 0x006Au);                                      /* 0x01E756 move.w #$6a, $12(a2) */
    push_word(m, r, rd16(m, a2 + 0x04u));                              /* 0x01E75C move.w $4(a2), -(a7) */
    wr32(m, a2 + 0x08u, (uint32_t)(rd32(m, a2 + 0x08u) - 0x180000u));  /* 0x01E760 subi.l #$180000, $8(a2) */
    r->d[7] = 0x45u;                                                   /* 0x01E768..0x01E76A moveq #$45, d7 ; bra.b $1e77c */
    goto L_01E77C;
L_01E76C:
    push_long(m, r, 0x01E770u);                                        /* 0x01E76C jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x003Fu)); /* 0x01E770 andi.w #$3f, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0008u)); /* 0x01E774 addq.w #$8, d0 */
    r->d[7] = set_word(r->d[7], (uint16_t)r->d[0]);                    /* 0x01E776 move.w d0, d7 */
    wr16(m, a2 + 0x04u, rd16(m, r->a[7]));                             /* 0x01E778 move.w (a7), $4(a2) */
L_01E77C:
    if (rd16(m, a2 + 0x58u) == 0x0035u) goto L_01E7C8;                 /* 0x01E77C..0x01E782 cmpi.w #$35, $58(a2) ; beq.b $1e7c8 */
    push_long(m, r, 0x01E788u);                                        /* 0x01E784 jsr $7b8a.w */
    if (Kk_007B8A(m, r) < 0) return -1;
    push_long(m, r, 0x01E78Cu);                                        /* 0x01E788 jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_01E78C:
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));             /* 0x01E78C dbra d7, $1e77c */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_01E77C;
    push_long(m, r, 0x01E794u);                                        /* 0x01E790 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x001Fu)); /* 0x01E794 andi.w #$1f, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0010u)); /* 0x01E798 addi.w #$10, d0 */
    r->d[7] = set_word(r->d[7], (uint16_t)r->d[0]);                    /* 0x01E79C move.w d0, d7 */
    wr16(m, a2 + 0x04u, rd16(m, r->a[7]));                             /* 0x01E79E move.w (a7), $4(a2) */
L_01E7A2:
    if (rd16(m, a2 + 0x58u) == 0x0035u) goto L_01E7C8;                 /* 0x01E7A2..0x01E7A8 cmpi.w #$35, $58(a2) ; beq.b $1e7c8 */
    push_long(m, r, 0x01E7AEu);                                        /* 0x01E7AA jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x0003u)); /* 0x01E7AE andi.w #$3, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 0x0001u)); /* 0x01E7B2 subq.w #$1, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + rd16(m, r->a[7]))); /* 0x01E7B4 add.w (a7), d0 */
    wr16(m, a2 + 0x04u, (uint16_t)r->d[0]);                            /* 0x01E7B6 move.w d0, $4(a2) */
    push_long(m, r, 0x01E7BEu);                                        /* 0x01E7BA jsr $7b8a.w */
    if (Kk_007B8A(m, r) < 0) return -1;
    push_long(m, r, 0x01E7C2u);                                        /* 0x01E7BE jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_01E7C2:
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));             /* 0x01E7C2 dbra d7, $1e7a2 */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_01E7A2;
    goto L_01E76C;                                                     /* 0x01E7C6 bra.b $1e76c */
L_01E7C8:
    wr32(m, a2 + 0x08u, (uint32_t)(rd32(m, a2 + 0x08u) + 0x180000u));  /* 0x01E7C8 addi.l #$180000, $8(a2) */
    wr16(m, a2 + 0x04u, rd16(m, r->a[7])); r->a[7] += 2u;              /* 0x01E7D0 move.w (a7)+, $4(a2) */
    wr16(m, a2 + 0x12u, rd16(m, r->a[7])); r->a[7] += 2u;              /* 0x01E7D4 move.w (a7)+, $12(a2) */
    wr16(m, a2 + 0x5Eu, 0u);                                           /* 0x01E7D8..0x01E7DC clr.w $5e(a2) ; bra.w $1e094 */
    r->pc = 0x01E094u; return 0;
L_01E7E0:
    wr16(m, a2 + 0x5Au, 0x0052u);                                      /* 0x01E7E0 move.w #$52, $5a(a2) */
    push_long(m, r, 0x01E7ECu);                                        /* 0x01E7E6 jsr $66d0.l */
    if (Kk_0066D0(m, r) < 0) return -1;
    r->d[0] = 0x5000u;                                                 /* 0x01E7EC move.l #$5000, d0 */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) == 0u) goto L_01E7FC;             /* 0x01E7F2..0x01E7F8 btst.b #$0, $c(a2) ; beq.b $1e7fc */
    r->d[0] = 0u - r->d[0];                                            /* 0x01E7FA neg.l d0 */
L_01E7FC:
    wr32(m, a2 + 0x34u, r->d[0]);                                      /* 0x01E7FC move.l d0, $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x01E800 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0x70000u);                                     /* 0x01E804 move.l #$70000, $3c(a2) */
    wr32(m, a2 + 0x40u, 0xFFFFB000u);                                  /* 0x01E80C move.l #$ffffb000, $40(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x01E814 clr.w $62(a2) */
    push_long(m, r, 0x01E81Cu);                                        /* 0x01E818 jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_01E81C:
    push_word(m, r, 0x01EBu);                                          /* 0x01E81C move.w #$1eb, -(a7) */
    push_long(m, r, 0x01E826u);                                        /* 0x01E820 jsr $96d0a.l */
    if (sound_arg(m, r) < 0) return -1;
    r->a[7] += 0x2u;                                                   /* 0x01E826 addq.l #$2, a7 */
    if (play_sound(m, r, 0x68u, 0x01E836u) < 0) return -1;             /* 0x01E828..0x01E836 jsr $7c16.l, sound 0x68 */
L_01E83A:
    if ((int32_t)rd32(m, a2 + 0x3Cu) < 0) goto L_01E846;               /* 0x01E83A..0x01E83E tst.l $3c(a2) ; bmi.b $1e846 */
    push_long(m, r, 0x01E844u);                                        /* 0x01E840 jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_01E844:
    goto L_01E83A;                                                     /* 0x01E844 bra.b $1e83a */
L_01E846:
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x01E846 clr.w $62(a2) */
    r->a[4] += 0x10u;                                                  /* 0x01E84A lea.l $10(a4), a4 */
    push_long(m, r, 0x01E852u);                                        /* 0x01E84E jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_01E852:
    if (rd32(m, a2 + 0x08u) == 0u) goto L_01E85E;                      /* 0x01E852..0x01E856 tst.l $8(a2) ; beq.b $1e85e */
    push_long(m, r, 0x01E85Cu);                                        /* 0x01E858 jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_01E85C:
    goto L_01E852;                                                     /* 0x01E85C bra.b $1e852 */
L_01E85E:
    wr16(m, a2 + 0x5Cu, 0u);                                           /* 0x01E85E..0x01E862 clr.w $5c(a2) ; jmp $5a74.w */
    r->pc = 0x005A74u; return 0;
}
