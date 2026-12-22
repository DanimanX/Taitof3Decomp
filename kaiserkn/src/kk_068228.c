/* ROM 0x068228: scroll the second layer in, then keep moving sprite script 3/0x6C. ROM 0x068256: zoom the first layer.
 * ROM 0x0685DA, 0x06863E, 0x0686A6, 0x0686CC, 0x06873C: sprite tasks of the letter scene (0x06804A). */
#include "kk_auto.h"

static uint32_t set_byte(uint32_t reg, uint8_t byte)
{
    return (reg & 0xFFFFFF00u) | byte;
}

/* dbra: decrement the low word, true while the loop goes on */
static int dbra(uint32_t *reg)
{
    *reg = set_word(*reg, (uint16_t)(*reg - 1u));
    return (uint16_t)*reg != 0xFFFFu;
}

static void pop_long(const f3mem_t *m, f3regs_t *r, uint32_t *reg)
{
    *reg = rd32(m, r->a[7]);
    r->a[7] += 4u;
}

/* jsr: push the return address, run the callee */
static int call(const f3mem_t *m, f3regs_t *r, uint32_t ret, int (*fn)(const f3mem_t *, f3regs_t *))
{
    push_long(m, r, ret);
    return fn(m, r);
}

/* move.w #frames,-(a7) ; jsr $a86.w: end of the segment, the task goes on at resume */
static int yield(const f3mem_t *m, f3regs_t *r, uint16_t frames, uint32_t resume)
{
    push_word(m, r, frames);
    push_long(m, r, resume);
    r->pc = 0x00000A86u;
    return 0;
}

/* jsr to a routine that can yield inside: r->pc is 0xA86 afterwards when it did */
static int enter(const f3mem_t *m, f3regs_t *r, uint32_t ret, uint32_t entry, int (*fn)(const f3mem_t *, f3regs_t *))
{
    push_long(m, r, ret);
    r->pc = entry;
    return fn(m, r);
}

/* ROM 0x000CFE: free the current task slot and leave to the scheduler. */
static int sKk_000CFE(const f3mem_t *m, f3regs_t *r)
{
    r->a[6] = rd32(m, 0x0040E162u);                                 /* 0x000CFE movea.l $40e162.l, a6 */
    wr16(m, r->a[6] - 2u, 0u);                                      /* 0x000D04 clr.w -$2(a6) */
    r->pc = 0x00000A92u;                                            /* 0x000D08 bra.w $a92 */
    return 0;
}

/* ROM 0x048196: write the four nibbles of D0.w into the low nibble of four 0xE0-word line attribute blocks at 0x62B000 + A5-0x7EF8. */
static int sKk_048196(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    push_long(m, r, r->d[4]);                                       /* 0x048196 movem.l d2-d4, -(a7) */
    push_long(m, r, r->d[3]);
    push_long(m, r, r->d[2]);
    r->d[4] = 0x00000003u;                                          /* 0x04819A moveq #$3, d4 */
    r->a[0] = 0x0062B000u;                                          /* 0x04819C lea.l $62b000.l, a0 */
    r->a[0] += (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x7EF8u);   /* 0x0481A2 adda.w -$7ef8(a5), a0 */
L_0481A6:
    r->d[0] = set_word(r->d[0], (uint16_t)(((uint16_t)r->d[0] << 4) | ((uint16_t)r->d[0] >> 12))); /* 0x0481A6 rol.w #$4, d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[0]);                 /* 0x0481A8 move.w d0, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] & 0x000Fu)); /* 0x0481AA andi.w #$f, d1 */
    if ((uint16_t)r->d[1] == 0u) goto L_0481D0;                     /* 0x0481AE beq.b $481d0 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[0]));                  /* 0x0481B0 move.w (a0), d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] & 0xFFF0u)); /* 0x0481B2 andi.w #$fff0, d2 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] | (uint16_t)r->d[2])); /* 0x0481B6 or.w d2, d1 */
    r->d[3] = set_word(r->d[3], 0x00DFu);                           /* 0x0481B8 move.w #$df, d3 */
L_0481BC:
    wr16(m, r->a[0], (uint16_t)r->d[1]);                            /* 0x0481BC move.w d1, (a0)+ */
    r->a[0] += 2u;
    if (dbra(&r->d[3])) goto L_0481BC;                              /* 0x0481BE dbra d3, $481bc */
    r->a[0] = r->a[0] + 0x0040u;                                    /* 0x0481C2 lea.l $40(a0), a0 */
    if (dbra(&r->d[4])) goto L_0481A6;                              /* 0x0481C6 dbra d4, $481a6 */
    pop_long(m, r, &r->d[2]);                                       /* 0x0481CA movem.l (a7)+, d2-d4 */
    pop_long(m, r, &r->d[3]);
    pop_long(m, r, &r->d[4]);
    r->a[7] += 4u; return 0;                                        /* 0x0481CE rts */
L_0481D0:
    r->a[0] = r->a[0] + 0x0200u;                                    /* 0x0481D0 lea.l $200(a0), a0 */
    if (dbra(&r->d[4])) goto L_0481A6;                              /* 0x0481D4 dbra d4, $481a6 */
    pop_long(m, r, &r->d[2]);                                       /* 0x0481D8 movem.l (a7)+, d2-d4 */
    pop_long(m, r, &r->d[3]);
    pop_long(m, r, &r->d[4]);
    r->a[7] += 4u; return 0;                                        /* 0x0481DC rts */
}

/* ROM 0x0481EE: scroll D2 = zoomed X and D3 = zoomed Y of layer D4>>16 for zoom word D4.w (X high byte, Y low byte), mirrored when A5-0x7EFA is set. */
static int sKk_0481EE(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    r->d[0] = r->d[4];                                              /* 0x0481EE move.l d4, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                    /* 0x0481F0 swap d0 */
    if (rd16(m, a5 - 0x7EFAu) == 0u) goto L_04821A;                 /* 0x0481F2..0x0481F6 tst.w -$7efa(a5) ; beq.b $4821a */
    r->d[3] = set_word(r->d[3], (uint16_t)(0u - (uint16_t)r->d[3])); /* 0x0481F8 neg.w d3 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + 0x00E0u)); /* 0x0481FA addi.w #$e0, d3 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + (uint16_t)r->d[3])); /* 0x0481FE add.w d3, d3 */
    r->d[1] = set_byte(r->d[1], (uint8_t)r->d[4]);                  /* 0x048200 move.b d4, d1 */
    r->d[1] = set_byte(r->d[1], (uint8_t)((uint8_t)r->d[1] - 0x80u)); /* 0x048202 subi.b #$80, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] << 8)); /* 0x048206 asl.w #$8, d1 */
    r->d[3] = (uint32_t)((int32_t)(int16_t)r->d[3] * (int32_t)(int16_t)(uint16_t)r->d[1]); /* 0x048208 muls.w d1, d3 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] - rd16(m, 0x000481DEu + (uint32_t)(int32_t)(int16_t)r->d[0] * 2u))); /* 0x04820A sub.w $481de(pc, d0.w), d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)(0u - (uint16_t)r->d[2])); /* 0x04820E neg.w d2 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[4]);                 /* 0x048210 move.w d4, d0 */
    r->d[0] = set_byte(r->d[0], 0u);                                /* 0x048212 clr.b d0 */
    r->d[2] = (uint32_t)(uint16_t)r->d[2] * (uint16_t)r->d[0];      /* 0x048214 mulu.w d0, d2 */
    r->d[2] = (uint32_t)(0u - r->d[2]);                             /* 0x048216 neg.l d2 */
    r->a[7] += 4u; return 0;                                        /* 0x048218 rts */
L_04821A:
    r->d[3] = set_word(r->d[3], (uint16_t)(0u - (uint16_t)r->d[3])); /* 0x04821A neg.w d3 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] - 0x0001u)); /* 0x04821C subq.w #$1, d3 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + (uint16_t)r->d[3])); /* 0x04821E add.w d3, d3 */
    r->d[1] = set_byte(r->d[1], (uint8_t)r->d[4]);                  /* 0x048220 move.b d4, d1 */
    r->d[1] = set_byte(r->d[1], (uint8_t)((uint8_t)r->d[1] - 0x80u)); /* 0x048222 subi.b #$80, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] << 8)); /* 0x048226 asl.w #$8, d1 */
    r->d[3] = (uint32_t)((int32_t)(int16_t)r->d[3] * (int32_t)(int16_t)(uint16_t)r->d[1]); /* 0x048228 muls.w d1, d3 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + rd16(m, 0x000481E6u + (uint32_t)(int32_t)(int16_t)r->d[0] * 2u))); /* 0x04822A add.w $481e6(pc, d0.w), d2 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[4]);                 /* 0x04822E move.w d4, d0 */
    r->d[0] = set_byte(r->d[0], 0u);                                /* 0x048230 clr.b d0 */
    r->d[2] = (uint32_t)(uint16_t)r->d[2] * (uint16_t)r->d[0];      /* 0x048232 mulu.w d0, d2 */
    r->a[7] += 4u; return 0;                                        /* 0x048234 rts */
}

int Kk_068228(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x068228u: goto L_068228;
    case 0x068238u: goto L_068238;
    case 0x068248u: goto L_068248;
    case 0x068250u: goto L_068250;
    case 0x068256u: goto L_068256;
    case 0x068280u: goto L_068280;
    case 0x068290u: goto L_068290;
    case 0x0685DAu: goto L_0685DA;
    case 0x0685F0u: goto L_0685F0;
    case 0x068638u: goto L_068638;
    case 0x06863Eu: goto L_06863E;
    case 0x068660u: goto L_068660;
    case 0x0686A0u: goto L_0686A0;
    case 0x0686A6u: goto L_0686A6;
    case 0x0686C2u: goto L_0686C2;
    case 0x0686C8u: goto L_0686C8;
    case 0x0686CCu: goto L_0686CC;
    case 0x06871Cu: goto L_06871C;
    case 0x068738u: goto L_068738;
    case 0x06873Cu: goto L_06873C;
    case 0x06875Cu: goto L_06875C;
    case 0x06877Eu: goto L_06877E;
    default: return -1;
    }

L_068228:
    wr32(m, a5 - 0x7ED4u, rd32(m, a5 - 0x7ED4u) + 0x00030000u);     /* 0x068228 addi.l #$30000, -$7ed4(a5) */
    return yield(m, r, 0x0001u, 0x00068238u);                       /* 0x068230..0x068234 move.w #$1, -(a7) ; jsr $a86.w */
L_068238:
    r->a[7] += 2u;                                                  /* 0x068238 addq.l #$2, a7 */
    if ((int16_t)rd16(m, a5 - 0x7ED4u) < (int16_t)0x0088u) goto L_068228; /* 0x06823A..0x068240 cmpi.w #$88, -$7ed4(a5) ; blt.w $68228 */
L_068244:
    if (enter(m, r, 0x00068248u, 0x00068898u, Kk_068898) < 0) return -1; /* 0x068244 jsr $68898(pc) */
    if (r->pc == 0x00000A86u) return 0;
L_068248:
    return yield(m, r, 0x0001u, 0x00068250u);                       /* 0x068248..0x06824C move.w #$1, -(a7) ; jsr $a86.w */
L_068250:
    r->a[7] += 2u; goto L_068244;                                   /* 0x068250 addq.l #$2, a7 ; 0x068252 bra.w $68244 */
L_068256:
    r->d[4] = 0x00008040u;                                          /* 0x068256 move.l #$8040, d4 */
    r->d[2] = set_word(r->d[2], 0x0078u);                           /* 0x06825C move.w #$78, d2 */
    r->d[3] = set_word(r->d[3], 0x0058u);                           /* 0x068260 move.w #$58, d3 */
    if (call(m, r, 0x0006826Au, sKk_0481EE) < 0) return -1;         /* 0x068264 jsr $481ee.l */
    if (call(m, r, 0x00068270u, Kk_048246) < 0) return -1;          /* 0x06826A jsr $48246.l */
    wr32(m, a5 - 0x7EE4u, r->d[2]);                                 /* 0x068270 move.l d2, -$7ee4(a5) */
    wr32(m, a5 - 0x7EECu, r->d[3]);                                 /* 0x068274 move.l d3, -$7eec(a5) */
    return yield(m, r, 0x0008u, 0x00068280u);                       /* 0x068278..0x06827C move.w #$8, -(a7) ; jsr $a86.w */
L_068280:
    r->a[7] += 2u;                                                  /* 0x068280 addq.l #$2, a7 */
    r->d[5] = 0x00008040u;                                          /* 0x068282 move.l #$8040, d5 */
L_068288:
    return yield(m, r, 0x0001u, 0x00068290u);                       /* 0x068288..0x06828C move.w #$1, -(a7) ; jsr $a86.w */
L_068290:
    r->a[7] += 2u;                                                  /* 0x068290 addq.l #$2, a7 */
    r->d[5] = set_byte(r->d[5], (uint8_t)((uint8_t)r->d[5] + 0x02u)); /* 0x068292 addq.b #$2, d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[5] + 0xFC00u)); /* 0x068294 addi.w #$fc00, d5 */
    r->d[4] = 0x00000000u;                                          /* 0x068298 moveq #$0, d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)((uint16_t)r->d[4] + (uint16_t)r->d[5])); /* 0x06829A add.w d5, d4 */
    r->d[2] = set_word(r->d[2], 0x0078u);                           /* 0x06829C move.w #$78, d2 */
    r->d[3] = set_word(r->d[3], 0x0058u);                           /* 0x0682A0 move.w #$58, d3 */
    if (call(m, r, 0x000682AAu, sKk_0481EE) < 0) return -1;         /* 0x0682A4 jsr $481ee.l */
    if (call(m, r, 0x000682B0u, Kk_048246) < 0) return -1;          /* 0x0682AA jsr $48246.l */
    wr32(m, a5 - 0x7EE4u, r->d[2]);                                 /* 0x0682B0 move.l d2, -$7ee4(a5) */
    wr32(m, a5 - 0x7EECu, r->d[3]);                                 /* 0x0682B4 move.l d3, -$7eec(a5) */
    if ((uint8_t)r->d[5] < 0x80u) goto L_068288;                    /* 0x0682B8..0x0682BC cmpi.b #$80, d5 ; bcs.b $68288 */
    return call(m, r, 0x000682C2u, sKk_000CFE);                     /* 0x0682BE jsr $cfe.w */
L_0685DA:
    r->d[0] = 0x0000000Cu;                                          /* 0x0685DA moveq #$c, d0 */
    r->d[4] = 0x00000000u;                                          /* 0x0685DC moveq #$0, d4 */
    r->d[1] = set_byte(r->d[1], 0xFFu);                             /* 0x0685DE move.b #$ff, d1 */
    if (call(m, r, 0x000685E8u, Kk_05FB8A) < 0) return -1;          /* 0x0685E2 jsr $5fb8a.l */
    return yield(m, r, 0x0001u, 0x000685F0u);                       /* 0x0685E8..0x0685EC move.w #$1, -(a7) ; jsr $a86.w */
L_0685F0:
    r->a[7] += 2u;                                                  /* 0x0685F0 addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x6A62u) & 0x01u) == 0u) goto L_0685DA;        /* 0x0685F2..0x0685F8 btst.b #$0, $6a62(a5) ; beq.b $685da */
L_0685FA:
    r->d[0] = 0x0003000Cu;                                          /* 0x0685FA move.l #$3000c, d0 */
    r->d[4] = 0x00000000u;                                          /* 0x068600 moveq #$0, d4 */
    r->d[1] = set_byte(r->d[1], 0xFFu);                             /* 0x068602 move.b #$ff, d1 */
    if (call(m, r, 0x0006860Cu, Kk_05FB8A) < 0) return -1;          /* 0x068606 jsr $5fb8a.l */
    r->d[0] = 0x80010008u;                                          /* 0x06860C move.l #$80010008, d0 */
    r->d[4] = 0x00000001u;                                          /* 0x068612 moveq #$1, d4 */
    r->d[1] = set_byte(r->d[1], 0xFFu);                             /* 0x068614 move.b #$ff, d1 */
    if (call(m, r, 0x0006861Eu, Kk_05FB8A) < 0) return -1;          /* 0x068618 jsr $5fb8a.l */
    r->d[0] = 0x80020009u;                                          /* 0x06861E move.l #$80020009, d0 */
    r->d[4] = 0x00000001u;                                          /* 0x068624 moveq #$1, d4 */
    r->d[1] = set_byte(r->d[1], 0x02u);                             /* 0x068626 move.b #$2, d1 */
    if (call(m, r, 0x00068630u, Kk_05FB8A) < 0) return -1;          /* 0x06862A jsr $5fb8a.l */
    return yield(m, r, 0x0001u, 0x00068638u);                       /* 0x068630..0x068634 move.w #$1, -(a7) ; jsr $a86.w */
L_068638:
    r->a[7] += 2u; goto L_0685FA;                                   /* 0x068638 addq.l #$2, a7 ; 0x06863A bra.w $685fa */
L_06863E:
    r->d[0] = set_word(r->d[0], 0x00DFu);                           /* 0x06863E move.w #$df, d0 */
L_068642:
    push_long(m, r, r->d[0]);                                       /* 0x068642 movem.l d0, -(a7) */
    r->d[0] = 0x0000000Cu;                                          /* 0x068646 moveq #$c, d0 */
    r->d[4] = 0x00000000u;                                          /* 0x068648 moveq #$0, d4 */
    r->d[1] = set_byte(r->d[1], 0xFFu);                             /* 0x06864A move.b #$ff, d1 */
    if (call(m, r, 0x00068654u, Kk_05FB8A) < 0) return -1;          /* 0x06864E jsr $5fb8a.l */
    pop_long(m, r, &r->d[0]);                                       /* 0x068654 movem.l (a7)+, d0 */
    return yield(m, r, 0x0001u, 0x00068660u);                       /* 0x068658..0x06865C move.w #$1, -(a7) ; jsr $a86.w */
L_068660:
    r->a[7] += 2u;                                                  /* 0x068660 addq.l #$2, a7 */
    if (dbra(&r->d[0])) goto L_068642;                              /* 0x068662 dbra d0, $68642 */
L_068666:
    r->d[0] = 0x0000000Cu;                                          /* 0x068666 moveq #$c, d0 */
    r->d[4] = 0x00000000u;                                          /* 0x068668 moveq #$0, d4 */
    r->d[1] = set_byte(r->d[1], 0xFFu);                             /* 0x06866A move.b #$ff, d1 */
    if (call(m, r, 0x00068674u, Kk_05FB8A) < 0) return -1;          /* 0x06866E jsr $5fb8a.l */
    r->d[0] = 0x80010008u;                                          /* 0x068674 move.l #$80010008, d0 */
    r->d[4] = 0x00000001u;                                          /* 0x06867A moveq #$1, d4 */
    r->d[1] = set_byte(r->d[1], 0xFFu);                             /* 0x06867C move.b #$ff, d1 */
    if (call(m, r, 0x00068686u, Kk_05FB8A) < 0) return -1;          /* 0x068680 jsr $5fb8a.l */
    r->d[0] = 0x80020009u;                                          /* 0x068686 move.l #$80020009, d0 */
    r->d[4] = 0x00000001u;                                          /* 0x06868C moveq #$1, d4 */
    r->d[1] = set_byte(r->d[1], 0xFFu);                             /* 0x06868E move.b #$ff, d1 */
    if (call(m, r, 0x00068698u, Kk_05FB8A) < 0) return -1;          /* 0x068692 jsr $5fb8a.l */
    return yield(m, r, 0x0001u, 0x000686A0u);                       /* 0x068698..0x06869C move.w #$1, -(a7) ; jsr $a86.w */
L_0686A0:
    r->a[7] += 2u; goto L_068666;                                   /* 0x0686A0 addq.l #$2, a7 ; 0x0686A2 bra.w $68666 */
L_0686A6:
    push_long(m, r, r->d[0]);                                       /* 0x0686A6 movem.l d0, -(a7) */
    r->d[0] = 0x00008000u;                                          /* 0x0686AA move.l #$8000, d0 */
    if (call(m, r, 0x000686B6u, Kk_05DBD6) < 0) return -1;          /* 0x0686B0 jsr $5dbd6.l */
    pop_long(m, r, &r->d[0]);                                       /* 0x0686B6 movem.l (a7)+, d0 */
    return yield(m, r, 0x0001u, 0x000686C2u);                       /* 0x0686BA..0x0686BE move.w #$1, -(a7) ; jsr $a86.w */
L_0686C2:
    r->a[7] += 2u; goto L_0686A6;                                   /* 0x0686C2 addq.l #$2, a7 ; 0x0686C4 bra.w $686a6 */
L_0686C8:
    return call(m, r, 0x000686CCu, sKk_000CFE);                     /* 0x0686C8 jsr $cfe.w */
L_0686CC:
    wr32(m, a5 + 0x6A4Cu, 0x00C08000u);                             /* 0x0686CC move.l #$c08000, $6a4c(a5) */
    wr16(m, a5 + 0x677Eu, rd16(m, a5 + 0x6A4Cu));                   /* 0x0686D4 move.w $6a4c(a5), $677e(a5) */
    r->d[0] = 0x00010005u;                                          /* 0x0686DA move.l #$10005, d0 */
    if (call(m, r, 0x000686E6u, Kk_05FB48) < 0) return -1;          /* 0x0686E0 jsr $5fb48.l */
    wr16(m, a5 + 0x677Eu, 0x0000u);                                 /* 0x0686E6 move.w #$0, $677e(a5) */
L_0686EC:
    wr32(m, a5 + 0x6A4Cu, rd32(m, a5 + 0x6A4Cu) - 0x00018000u);     /* 0x0686EC subi.l #$18000, $6a4c(a5) */
    wr32(m, a5 - 0x7ED4u, rd32(m, a5 - 0x7ED4u) + 0x00018000u);     /* 0x0686F4 addi.l #$18000, -$7ed4(a5) */
    if ((int16_t)rd16(m, a5 - 0x7ED4u) >= (int16_t)0x00B0u) goto L_068720; /* 0x0686FC..0x068702 cmpi.w #$b0, -$7ed4(a5) ; bge.b $68720 */
    wr16(m, a5 + 0x677Eu, rd16(m, a5 + 0x6A4Cu));                   /* 0x068704 move.w $6a4c(a5), $677e(a5) */
    if (enter(m, r, 0x0006870Eu, 0x000687D2u, Kk_068788) < 0) return -1; /* 0x06870A jsr $687d2(pc) */
    wr16(m, a5 + 0x677Eu, 0x0000u);                                 /* 0x06870E move.w #$0, $677e(a5) */
    return yield(m, r, 0x0001u, 0x0006871Cu);                       /* 0x068714..0x068718 move.w #$1, -(a7) ; jsr $a86.w */
L_06871C:
    r->a[7] += 2u; goto L_0686EC;                                   /* 0x06871C addq.l #$2, a7 ; 0x06871E bra.b $686ec */
L_068720:
    wr16(m, a5 + 0x677Eu, 0x000Fu);                                 /* 0x068720 move.w #$f, $677e(a5) */
    if (enter(m, r, 0x0006872Au, 0x000687D2u, Kk_068788) < 0) return -1; /* 0x068726 jsr $687d2(pc) */
    wr16(m, a5 + 0x677Eu, 0x0000u);                                 /* 0x06872A move.w #$0, $677e(a5) */
    return yield(m, r, 0x0001u, 0x00068738u);                       /* 0x068730..0x068734 move.w #$1, -(a7) ; jsr $a86.w */
L_068738:
    r->a[7] += 2u; goto L_068720;                                   /* 0x068738 addq.l #$2, a7 ; 0x06873A bra.b $68720 */
L_06873C:
    wr32(m, a5 + 0x6A48u, rd32(m, a5 + 0x6A48u) + 0x0001C000u);     /* 0x06873C addi.l #$1c000, $6a48(a5) */
    wr16(m, a5 + 0x677Eu, rd16(m, a5 + 0x6A48u));                   /* 0x068744 move.w $6a48(a5), $677e(a5) */
    if (enter(m, r, 0x0006874Eu, 0x00068788u, Kk_068788) < 0) return -1; /* 0x06874A jsr $68788(pc) */
    wr16(m, a5 + 0x677Eu, 0x0000u);                                 /* 0x06874E move.w #$0, $677e(a5) */
    return yield(m, r, 0x0001u, 0x0006875Cu);                       /* 0x068754..0x068758 move.w #$1, -(a7) ; jsr $a86.w */
L_06875C:
    r->a[7] += 2u;                                                  /* 0x06875C addq.l #$2, a7 */
    if (rd16(m, a5 + 0x6A48u) != 0x00D0u) goto L_06873C;            /* 0x06875E..0x068764 cmpi.w #$d0, $6a48(a5) ; bne.b $6873c */
L_068766:
    wr16(m, a5 + 0x677Eu, rd16(m, a5 + 0x6A48u));                   /* 0x068766 move.w $6a48(a5), $677e(a5) */
    if (enter(m, r, 0x00068770u, 0x00068788u, Kk_068788) < 0) return -1; /* 0x06876C jsr $68788(pc) */
    wr16(m, a5 + 0x677Eu, 0x0000u);                                 /* 0x068770 move.w #$0, $677e(a5) */
    return yield(m, r, 0x0001u, 0x0006877Eu);                       /* 0x068776..0x06877A move.w #$1, -(a7) ; jsr $a86.w */
L_06877E:
    r->a[7] += 2u; goto L_068766;                                   /* 0x06877E addq.l #$2, a7 ; 0x068780 bra.w $68766 */
}
