/* ROM 0x0101EE: fighter throw/hold animation loop; updates held opponent offset via 0x0075F8, spawns effects via 0x000CC4 and SFX via 0x007C16, handles exit state at 0x01031E, and yields inside 0x0066DE at 0x000A86.
 * ROM 0x010200: Ghidra's separate entry for the displacement word of cmpi.b #$1,$6(a4) at 0x0101FC (mid-instruction, covered by this translation). */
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

/* 0x007C68: add D0.w to the opponent's damage counter at A3+0xEA */
static int add_damage(const f3mem_t *m, f3regs_t *r)
{
    uint32_t addr = r->a[3] + 0xEAu;

    wr16(m, addr, (uint16_t)(rd16(m, addr) + (uint16_t)r->d[0]));      /* 0x007C68 add.w d0, $ea(a3) */
    r->a[7] += 4u;                                                     /* 0x007C6C rts */
    return 0;
}

/* 0x000C34: replace a task: remove those with the ID at 4(SP), then start it again (falls into 0x000C3E) */
static int restart_task(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, rd16(m, r->a[7] + 4u));                            /* 0x000C34 move.w $4(a7), -(a7) */
    push_long(m, r, 0x000C3Cu);                                        /* 0x000C38 jsr $b56(pc) */
    if (Kk_000B56(m, r) < 0) return -1;
    r->a[7] += 2u;                                                     /* 0x000C3C addq.l #$2, a7 */
    return Kk_000C3E(m, r);
}

/* 0x04D7D6: spark effect of kind D0 at x = D1: sound 0x1ED (0x096D0A plays it only when 0x1398 or
 * 0x3156 of A5 allow it), then falls into 0x04D7E2 */
static int spark(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, 0x01EDu);                                          /* 0x04D7D6 move.w #$1ed, -(a7) */
    push_long(m, r, 0x04D7E0u);                                        /* 0x04D7DA jsr $96d0a.l */
    if ((rd8(m, r->a[5] + 0x1398u) & 0x80u) != 0u || (rd8(m, r->a[5] + 0x3156u) & 0x40u) != 0u) {
        if (Kk_096D1A(m, r) < 0) return -1;
    } else {
        r->a[7] += 4u;                                                 /* 0x096D18 rts (not run in this copy, not counted here: validated in another file) */
    }
    r->a[7] += 2u;                                                     /* 0x04D7E0 addq.l #$2, a7 */
    return Kk_04D7E2(m, r);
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

int Kk_0101EE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x010262u: goto L_010262;
    case 0x010388u: goto L_010388;
    case 0x0103C0u: goto L_0103C0;
    default: goto L_0101EE;
    }
L_00EE56:
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x58u));                  /* 0x00EE56 move.w $58(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[0])); /* 0x00EE5A add.w d0, d0 */
    r->d[0] = set_word(r->d[0], rd16(m, 0x00EE64u + (uint32_t)(int32_t)(int16_t)r->d[0])); /* 0x00EE5C move.w $ee64(pc, d0.w), d0 */
    r->pc = 0x00EE64u + (uint32_t)(int32_t)(int16_t)r->d[0];           /* 0x00EE60 jmp $ee64(pc, d0.w) */
    return 0;
L_0101EE:
    if (rd16(m, a2 + 0x5Eu) != 0u) goto L_01031E;                      /* 0x0101EE..0x0101F2 tst.w $5e(a2) ; bne.w $1031e */
    if ((uint16_t)r->d[7] != 0u) goto L_01029A;                        /* 0x0101F6..0x0101F8 tst.w d7 ; bne.w $1029a */
    if (rd8(m, r->a[4] + 0x06u) != 0x01u) goto L_010262;               /* 0x0101FC..0x010202 cmpi.b #$1, $6(a4) ; bne.b $10262 */
    r->a[0] = r->a[4];                                                 /* 0x010204 movea.l a4, a0 */
    push_long(m, r, r->a[1]);                                          /* 0x010206 movem.l a1, -(a7) */
    r->a[1] = rd32(m, a2 + 0x6Cu);                                     /* 0x01020A movea.l $6c(a2), a1 */
    push_long(m, r, 0x010214u);                                        /* 0x01020E jsr $3cf3e.l */
    if (Kk_03CF3E(m, r) < 0) return -1;
    a2 = r->a[2]; /* the callee leaves A2 = +0x6C of the victim (normally this fighter) */
    r->a[1] = rd32(m, r->a[7]);                                        /* 0x010214 movem.l (a7)+, a1 */
    r->a[7] += 4u;
    r->d[0] = set_word(r->d[0], 0x0028u);                              /* 0x010218 move.w #$28, d0 */
    push_long(m, r, 0x010220u);                                        /* 0x01021C jsr $7c68.w */
    if (add_damage(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], 0x003Cu);                              /* 0x010220 move.w #$3c, d0 */
    push_long(m, r, 0x010228u);                                        /* 0x010224 jsr $7c6e.w */
    if (Kk_007C6E(m, r) < 0) return -1;
    push_long(m, r, r->a[3]);                                          /* 0x010228 move.l a3, -(a7) */
    push_word(m, r, rd16(m, r->a[3] + 0x14u));                         /* 0x01022A move.w $14(a3), -(a7) */
    push_long(m, r, 0x010232u);                                        /* 0x01022E jsr $c34.w */
    if (restart_task(m, r) < 0) return -1;
    r->a[7] += 0x6u;                                                   /* 0x010232 addq.l #$6, a7 */
    wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x20u));                          /* 0x010234 move.w $20(a2), $1e(a2) */
    r->d[7] = 0xFFFFFFFFu;                                             /* 0x01023A moveq #$ff, d7 */
    wr8(m, r->a[5] + 0x3C25u, 0xFFu);                                  /* 0x01023C st.b $3c25(a5) */
    r->d[0] = 0x0u;                                                    /* 0x010240 moveq #$0, d0 */
    r->d[1] = set_word(r->d[1], 0x0010u);                              /* 0x010242 move.w #$10, d1 */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) == 0u) goto L_010250;             /* 0x010246..0x01024C btst.b #$0, $c(a2) ; beq.b $10250 */
    r->d[1] = set_word(r->d[1], (uint16_t)(0u - (uint16_t)r->d[1]));   /* 0x01024E neg.w d1 */
L_010250:
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + rd16(m, a2 + 0x04u))); /* 0x010250 add.w $4(a2), d1 */
    push_long(m, r, r->a[1]);                                          /* 0x010254 movem.l a1, -(a7) */
    push_long(m, r, 0x01025Eu);                                        /* 0x010258 jsr $4d7d6.l */
    if (spark(m, r) < 0) return -1;
    r->a[1] = rd32(m, r->a[7]);                                        /* 0x01025E movem.l (a7)+, a1 */
    r->a[7] += 4u;
L_010262:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4]));                     /* 0x010262 move.w $0(a4), d0 */
    if ((uint16_t)r->d[0] != rd16(m, a2 + 0x62u)) goto L_010270;       /* 0x010266..0x01026A cmp.w $62(a2), d0 ; bne.b $10270 */
    r->a[1] += 0x0Cu;                                                  /* 0x01026C lea.l $c(a1), a1 */
L_010270:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[1] + 0x04u));             /* 0x010270 move.w $4(a1), d0 */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) != 0u) goto L_01027E;             /* 0x010274..0x01027A btst.b #$0, $c(a2) ; bne.b $1027e */
    r->d[0] = set_word(r->d[0], (uint16_t)(0u - (uint16_t)r->d[0]));   /* 0x01027C neg.w d0 */
L_01027E:
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + rd16(m, a2 + 0x04u))); /* 0x01027E add.w $4(a2), d0 */
    wr16(m, r->a[3] + 0x04u, (uint16_t)r->d[0]);                       /* 0x010282 move.w d0, $4(a3) */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x08u));                  /* 0x010286 move.w $8(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + rd16(m, r->a[1] + 0x06u))); /* 0x01028A add.w $6(a1), d0 */
    wr16(m, r->a[3] + 0x08u, (uint16_t)r->d[0]);                       /* 0x01028E move.w d0, $8(a3) */
    r->a[0] = rd32(m, a2 + 0xAAu);                                     /* 0x010292 movea.l $aa(a2), a0 */
    push_long(m, r, 0x01029Au);                                        /* 0x010296 jsr $75f8.w */
    if (Kk_0075F8(m, r) < 0) return -1;
L_01029A:
    if (rd16(m, a2 + 0x62u) != 0x0011u) goto L_0102B4;                 /* 0x01029A..0x0102A0 cmpi.w #$11, $62(a2) ; bne.b $102b4 */
    if (play_sound(m, r, 0x80u, 0x0102B0u) < 0) return -1;             /* 0x0102A2..0x0102B0 jsr $7c16.l, sound 0x80 */
L_0102B4:
    if ((uint16_t)r->d[6] != 0u) goto L_0102D0;                        /* 0x0102B4..0x0102B6 tst.w d6 ; bne.b $102d0 */
    if (rd8(m, r->a[4] + 0x06u) != 0x03u) goto L_0102FE;               /* 0x0102B8..0x0102BE cmpi.b #$3, $6(a4) ; bne.b $102fe */
    push_long(m, r, a2);                                               /* 0x0102C0 move.l a2, -(a7) */
    push_word(m, r, 0x005Cu);                                          /* 0x0102C2 move.w #$5c, -(a7) */
    push_long(m, r, 0x0102CAu);                                        /* 0x0102C6 jsr $cc4.w */
    if (Kk_000CC4(m, r) < 0) return -1;
    r->a[7] += 0x6u;                                                   /* 0x0102CA addq.l #$6, a7 */
    r->d[6] = 0xFFFFFFFFu;                                             /* 0x0102CC..0x0102CE moveq #$ff, d6 ; bra.b $102fe */
    goto L_0102FE;
L_0102D0:
    if ((uint8_t)r->d[6] == 0xFEu) goto L_0102FE;                      /* 0x0102D0..0x0102D4 cmpi.b #$fe, d6 ; beq.b $102fe */
    if (rd8(m, r->a[4] + 0x06u) != 0x02u) goto L_0102FE;               /* 0x0102D6..0x0102DC cmpi.b #$2, $6(a4) ; bne.b $102fe */
    push_long(m, r, a2);                                               /* 0x0102DE move.l a2, -(a7) */
    push_word(m, r, 0x005Bu);                                          /* 0x0102E0 move.w #$5b, -(a7) */
    push_long(m, r, 0x0102E8u);                                        /* 0x0102E4 jsr $cc4.w */
    if (Kk_000CC4(m, r) < 0) return -1;
    r->a[7] += 0x6u;                                                   /* 0x0102E8 addq.l #$6, a7 */
    r->d[6] = 0xFFFFFFFEu;                                             /* 0x0102EA moveq #$fe, d6 */
    if (play_sound(m, r, 0x84u, 0x0102FAu) < 0) return -1;             /* 0x0102EC..0x0102FA jsr $7c16.l, sound 0x84 */
L_0102FE:
    push_long(m, r, r->a[3]);                                          /* 0x0102FE movem.l d6/a1/a3, -(a7) */
    push_long(m, r, r->a[1]);
    push_long(m, r, r->d[6]);
    push_long(m, r, 0x010306u);                                        /* 0x010302 jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
    return tail(m, r, Kk_010306, 0x010306u);
L_01031E:
    wr16(m, a2 + 0x5Au, 0x005Cu);                                      /* 0x01031E move.w #$5c, $5a(a2) */
    push_long(m, r, 0x010328u);                                        /* 0x010324 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) & 0xFEu));         /* 0x010328 bclr.b #$0, $3(a2) */
    wr16(m, a2 + 0x08u, 0x005Cu);                                      /* 0x01032E move.w #$5c, $8(a2) */
    wr32(m, a2 + 0x34u, 0x10000u);                                     /* 0x010334 move.l #$10000, $34(a2) */
    wr32(m, a2 + 0x3Cu, 0x20000u);                                     /* 0x01033C move.l #$20000, $3c(a2) */
    wr32(m, a2 + 0x40u, 0xFFFFC000u);                                  /* 0x010344 move.l #$ffffc000, $40(a2) */
    wr16(m, a2 + 0x5Eu, 0u);                                           /* 0x01034C clr.w $5e(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x010350 clr.w $62(a2) */
    r->d[7] = 0x0u;                                                    /* 0x010354 moveq #$0, d7 */
    r->a[0] = rd32(m, a2 + 0xAAu);                                     /* 0x010356 movea.l $aa(a2), a0 */
    wr16(m, r->a[0], 0u);                                              /* 0x01035A clr.w (a0) */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) != 0u) goto L_010368;             /* 0x01035C..0x010362 btst.b #$0, $c(a2) ; bne.b $10368 */
    wr32(m, a2 + 0x34u, 0u - rd32(m, a2 + 0x34u));                     /* 0x010364 neg.l $34(a2) */
L_010368:
    if ((uint16_t)r->d[7] != 0u) goto L_01037E;                        /* 0x010368..0x01036A tst.w d7 ; bne.b $1037e */
    if (rd32(m, a2 + 0x08u) != 0u) goto L_010384;                      /* 0x01036C..0x010370 tst.l $8(a2) ; bne.b $10384 */
    wr32(m, a2 + 0x3Cu, 0x30000u);                                     /* 0x010372 move.l #$30000, $3c(a2) */
    r->d[7] = 0xFFFFFFFFu;                                             /* 0x01037A..0x01037C moveq #$ff, d7 ; bra.b $10384 */
    goto L_010384;
L_01037E:
    if (rd32(m, a2 + 0x08u) == 0u) goto L_01038A;                      /* 0x01037E..0x010382 tst.l $8(a2) ; beq.b $1038a */
L_010384:
    push_long(m, r, 0x010388u);                                        /* 0x010384 jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_010388:
    goto L_010368;                                                     /* 0x010388 bra.b $10368 */
L_01038A:
    wr16(m, a2 + 0x5Au, 0x005Du);                                      /* 0x01038A move.w #$5d, $5a(a2) */
    push_long(m, r, 0x010394u);                                        /* 0x010390 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    if (play_sound(m, r, 0x80u, 0x0103A2u) < 0) return -1;             /* 0x010394..0x0103A2 jsr $7c16.l, sound 0x80 */
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x0103A6 clr.l $34(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x0103AA clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x0103AE clr.l $40(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x0103B2 clr.w $62(a2) */
L_0103B6:
    if (rd16(m, a2 + 0x5Eu) != 0u) goto L_0103C2;                      /* 0x0103B6..0x0103BA tst.w $5e(a2) ; bne.b $103c2 */
    push_long(m, r, 0x0103C0u);                                        /* 0x0103BC jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_0103C0:
    goto L_0103B6;                                                     /* 0x0103C0 bra.b $103b6 */
L_0103C2:
    wr16(m, a2 + 0x5Eu, 0u);                                           /* 0x0103C2..0x0103C6 clr.w $5e(a2) ; bra.w $ee56 */
    goto L_00EE56;
}
