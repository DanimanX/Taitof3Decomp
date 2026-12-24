/* ROM 0x063B8A: ending cutscene task: sets up the two-sprite scene (slots 0 and 1), animates it while text pages 0x29 and 0x2A
 * scroll, and ends the cutscene (task type 0x2B). */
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

/* move.l #entry,-(a7) ; move.w #type,-(a7) ; jsr $c56.w ; addq.l #6,a7: start a task */
static int spawn(const f3mem_t *m, f3regs_t *r, uint32_t entry, uint16_t type, uint32_t ret)
{
    push_long(m, r, entry);
    push_word(m, r, type);
    if (call(m, r, ret, Kk_000C56) < 0) return -1;
    r->a[7] += 6u;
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
    r->a[0] = r->a[0] + 0x0200u;                                    /* 0x0481D0 lea.l $200(a0), a0 (not run in this copy, not counted here: validated in another file) */
    if (dbra(&r->d[4])) goto L_0481A6;                              /* 0x0481D4 dbra d4, $481a6 (not run in this copy, not counted here: validated in another file) */
    pop_long(m, r, &r->d[2]);                                       /* 0x0481D8 movem.l (a7)+, d2-d4 (not run in this copy, not counted here: validated in another file) */
    pop_long(m, r, &r->d[3]);
    pop_long(m, r, &r->d[4]);
    r->a[7] += 4u; return 0;                                        /* 0x0481DC rts (not run in this copy, not counted here: validated in another file) */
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

int Kk_063B8A(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x063E5Cu: goto L_063E5C;
    case 0x063CA0u: goto L_063CA0;
    case 0x063C0Eu: goto L_063C0E;
    case 0x063EDEu: goto L_063EDE;
    case 0x063E6Au: goto L_063E6A;
    case 0x063DD0u: goto L_063DD0;
    case 0x063D98u: goto L_063D98;
    case 0x063CBCu: goto L_063CBC;
    case 0x063C42u: goto L_063C42;
    case 0x063B8Au: goto L_063B8A;
    case 0x063BF6u: goto L_063BF6;
    case 0x063C36u: goto L_063C36;
    case 0x063C62u: goto L_063C62;
    case 0x063C88u: goto L_063C88;
    case 0x063CB0u: goto L_063CB0;
    case 0x063CDCu: goto L_063CDC;
    case 0x063D10u: goto L_063D10;
    case 0x063D22u: goto L_063D22;
    case 0x063DA0u: goto L_063DA0;
    case 0x063DC4u: goto L_063DC4;
    case 0x063DFAu: goto L_063DFA;
    case 0x063E26u: goto L_063E26;
    case 0x063E44u: goto L_063E44;
    case 0x063EBEu: goto L_063EBE;
    case 0x063ED2u: goto L_063ED2;
    case 0x063EEAu: goto L_063EEA;
    case 0x063F0Au: goto L_063F0A;
    default: return -1;
    }

L_063B8A:
    r->d[0] = set_word(r->d[0], 0x1245u);                           /* 0x063B8A move.w #$1245, d0 */
    if (call(m, r, 0x00063B94u, sKk_048196) < 0) return -1;         /* 0x063B8E jsr $48196.l */
    r->d[0] = set_word(r->d[0], 0x0003u);                           /* 0x063B94 move.w #$3, d0 */
    if (call(m, r, 0x00063B9Eu, Kk_05FD28) < 0) return -1;          /* 0x063B98 jsr $5fd28.l */
    r->d[0] = set_word(r->d[0], 0x30E0u);                           /* 0x063B9E move.w #$30e0, d0 */
    if (call(m, r, 0x00063BA8u, Kk_04817C) < 0) return -1;          /* 0x063BA2 jsr $4817c.l */
    r->a[0] = 0x000653C0u;                                          /* 0x063BA8 lea.l $653c0.l, a0 */
    r->d[0] = set_word(r->d[0], 0x0000u);                           /* 0x063BAE move.w #$0, d0 */
    if (call(m, r, 0x00063BB8u, Kk_065640) < 0) return -1;          /* 0x063BB2 jsr $65640.l */
    r->d[0] = set_word(r->d[0], 0x0002u);                           /* 0x063BB8 move.w #$2, d0 */
    if (call(m, r, 0x00063BC2u, Kk_065640) < 0) return -1;          /* 0x063BBC jsr $65640.l */
    r->d[0] = 0x8000004Eu;                                          /* 0x063BC2 move.l #$8000004e, d0 */
    r->d[4] = 0x00000000u;                                          /* 0x063BC8 moveq #$0, d4 */
    r->d[1] = set_byte(r->d[1], 0xFFu);                             /* 0x063BCA move.b #$ff, d1 */
    if (call(m, r, 0x00063BD4u, Kk_05FB48) < 0) return -1;          /* 0x063BCE jsr $5fb48.l */
    r->d[0] = 0x8001004Fu;                                          /* 0x063BD4 move.l #$8001004f, d0 */
    r->d[4] = 0x00000001u;                                          /* 0x063BDA moveq #$1, d4 */
    r->d[1] = set_byte(r->d[1], 0xFFu);                             /* 0x063BDC move.b #$ff, d1 */
    if (call(m, r, 0x00063BE6u, Kk_05FB48) < 0) return -1;          /* 0x063BE0 jsr $5fb48.l */
L_063BE6:
    if (call(m, r, 0x00063BEAu, Kk_063F4A) < 0) return -1;          /* 0x063BE6 jsr $63f4a(pc) */
    if (call(m, r, 0x00063BEEu, Kk_063F5E) < 0) return -1;          /* 0x063BEA jsr $63f5e(pc) */
    return yield(m, r, 0x0001u, 0x00063BF6u);                       /* 0x063BEE..0x063BF2 move.w #$1, -(a7) ; jsr $a86.w */
L_063BF6:
    r->a[7] += 2u;                                                  /* 0x063BF6 addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x67C2u) & 0x40u) != 0u) goto L_063BE6;        /* 0x063BF8..0x063BFE btst.b #$6, $67c2(a5) ; bne.b $63be6 */
    r->d[0] = set_word(r->d[0], 0xFF29u);                           /* 0x063C00 move.w #$ff29, d0 */
    r->d[1] = set_word(r->d[1], 0x0003u);                           /* 0x063C04 move.w #$3, d1 */
    if (call(m, r, 0x00063C0Eu, Kk_05C6D8) < 0) return -1;          /* 0x063C08 jsr $5c6d8.l */
    if (r->pc == 0x00000A86u) return 0;                             /* start call (D0.w < 0): it never waits, only step calls can */
L_063C0E:
    r->d[0] = 0x80008009u;                                          /* 0x063C0E move.l #$80008009, d0 */
    if (call(m, r, 0x00063C1Au, Kk_05DBD6) < 0) return -1;          /* 0x063C14 jsr $5dbd6.l */
L_063C1A:
    if (call(m, r, 0x00063C1Eu, Kk_063F4A) < 0) return -1;          /* 0x063C1A jsr $63f4a(pc) */
    if (call(m, r, 0x00063C22u, Kk_063F5E) < 0) return -1;          /* 0x063C1E jsr $63f5e(pc) */
    r->d[0] = 0x00008009u;                                          /* 0x063C22 move.l #$8009, d0 */
    if (call(m, r, 0x00063C2Eu, Kk_05DBD6) < 0) return -1;          /* 0x063C28 jsr $5dbd6.l */
    return yield(m, r, 0x0001u, 0x00063C36u);                       /* 0x063C2E..0x063C32 move.w #$1, -(a7) ; jsr $a86.w */
L_063C36:
    r->a[7] += 2u;                                                  /* 0x063C36 addq.l #$2, a7 */
    r->d[0] = set_word(r->d[0], 0x0029u);                           /* 0x063C38 move.w #$29, d0 */
    r->pc = 0x05C6D8u;
    if (call(m, r, 0x00063C42u, Kk_05C6D8) < 0) return -1;          /* 0x063C3C jsr $5c6d8.l */
    if (r->pc == 0x00000A86u) return 0;                              /* yielded inside the callee: the task goes on at 0x063C42 */
L_063C42:
    if ((int16_t)(uint16_t)r->d[0] >= 0) goto L_063C1A;             /* 0x063C42..0x063C44 tst.w d0 ; bpl.b $63c1a */
    r->d[0] = set_word(r->d[0], 0x0040u);                           /* 0x063C46 move.w #$40, d0 */
L_063C4A:
    push_long(m, r, r->d[0]);                                       /* 0x063C4A movem.l d0, -(a7) */
    if (call(m, r, 0x00063C52u, Kk_063F4A) < 0) return -1;          /* 0x063C4E jsr $63f4a(pc) */
    if (call(m, r, 0x00063C56u, Kk_063F5E) < 0) return -1;          /* 0x063C52 jsr $63f5e(pc) */
    pop_long(m, r, &r->d[0]);                                       /* 0x063C56 movem.l (a7)+, d0 */
    return yield(m, r, 0x0001u, 0x00063C62u);                       /* 0x063C5A..0x063C5E move.w #$1, -(a7) ; jsr $a86.w */
L_063C62:
    r->a[7] += 2u;                                                  /* 0x063C62 addq.l #$2, a7 */
    if (dbra(&r->d[0])) goto L_063C4A;                              /* 0x063C64 dbra d0, $63c4a */
    if (spawn(m, r, 0x00064104u, 0x002Bu, 0x00063C76u) < 0) return -1; /* 0x063C68..0x063C76 move.l #$64104, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
L_063C78:
    if (call(m, r, 0x00063C7Cu, Kk_063F4A) < 0) return -1;          /* 0x063C78 jsr $63f4a(pc) */
    if (call(m, r, 0x00063C80u, Kk_063F5E) < 0) return -1;          /* 0x063C7C jsr $63f5e(pc) */
    return yield(m, r, 0x0001u, 0x00063C88u);                       /* 0x063C80..0x063C84 move.w #$1, -(a7) ; jsr $a86.w */
L_063C88:
    r->a[7] += 2u;                                                  /* 0x063C88 addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x67C2u) & 0x20u) != 0u) goto L_063C78;        /* 0x063C8A..0x063C90 btst.b #$5, $67c2(a5) ; bne.b $63c78 */
    r->d[0] = set_word(r->d[0], 0xFF2Au);                           /* 0x063C92 move.w #$ff2a, d0 */
    r->d[1] = set_word(r->d[1], 0x0003u);                           /* 0x063C96 move.w #$3, d1 */
    if (call(m, r, 0x00063CA0u, Kk_05C6D8) < 0) return -1;          /* 0x063C9A jsr $5c6d8.l */
    if (r->pc == 0x00000A86u) return 0;                             /* start call (D0.w < 0): it never waits, only step calls can */
L_063CA0:
    if (call(m, r, 0x00063CA4u, Kk_063F4A) < 0) return -1;          /* 0x063CA0 jsr $63f4a(pc) */
    if (call(m, r, 0x00063CA8u, Kk_063F72) < 0) return -1;          /* 0x063CA4 jsr $63f72(pc) */
    return yield(m, r, 0x0001u, 0x00063CB0u);                       /* 0x063CA8..0x063CAC move.w #$1, -(a7) ; jsr $a86.w */
L_063CB0:
    r->a[7] += 2u;                                                  /* 0x063CB0 addq.l #$2, a7 */
    r->d[0] = set_word(r->d[0], 0x002Au);                           /* 0x063CB2 move.w #$2a, d0 */
    r->pc = 0x05C6D8u;
    if (call(m, r, 0x00063CBCu, Kk_05C6D8) < 0) return -1;          /* 0x063CB6 jsr $5c6d8.l */
    if (r->pc == 0x00000A86u) return 0;                              /* yielded inside the callee: the task goes on at 0x063CBC */
L_063CBC:
    if ((uint8_t)r->d[0] != 0xF0u) goto L_063CA0;                   /* 0x063CBC..0x063CC0 cmpi.b #$f0, d0 ; bne.w $63ca0 */
    r->d[0] = set_word(r->d[0], 0x0030u);                           /* 0x063CC4 move.w #$30, d0 */
L_063CC8:
    push_long(m, r, r->d[0]);                                       /* 0x063CC8 movem.l d0, -(a7) */
    if (call(m, r, 0x00063CD0u, Kk_063F4A) < 0) return -1;          /* 0x063CCC jsr $63f4a(pc) */
    if (call(m, r, 0x00063CD4u, Kk_063F72) < 0) return -1;          /* 0x063CD0 jsr $63f72(pc) */
    return yield(m, r, 0x0001u, 0x00063CDCu);                       /* 0x063CD4..0x063CD8 move.w #$1, -(a7) ; jsr $a86.w */
L_063CDC:
    r->a[7] += 2u;                                                  /* 0x063CDC addq.l #$2, a7 */
    r->d[0] = set_word(r->d[0], 0x0000u);                           /* 0x063CDE move.w #$0, d0 */
    if (call(m, r, 0x00063CE8u, Kk_05C496) < 0) return -1;          /* 0x063CE2 jsr $5c496.l */
    pop_long(m, r, &r->d[0]);                                       /* 0x063CE8 movem.l (a7)+, d0 */
    if (dbra(&r->d[0])) goto L_063CC8;                              /* 0x063CEC dbra d0, $63cc8 */
    if (spawn(m, r, 0x00064074u, 0x002Bu, 0x00063CFEu) < 0) return -1; /* 0x063CF0..0x063CFE move.l #$64074, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
L_063D00:
    if (call(m, r, 0x00063D04u, Kk_063F4A) < 0) return -1;          /* 0x063D00 jsr $63f4a(pc) */
    if (call(m, r, 0x00063D08u, Kk_063F72) < 0) return -1;          /* 0x063D04 jsr $63f72(pc) */
    return yield(m, r, 0x0001u, 0x00063D10u);                       /* 0x063D08..0x063D0C move.w #$1, -(a7) ; jsr $a86.w */
L_063D10:
    r->a[7] += 2u;                                                  /* 0x063D10 addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x67C2u) & 0x20u) != 0u) goto L_063D00;        /* 0x063D12..0x063D18 btst.b #$5, $67c2(a5) ; bne.b $63d00 */
    push_word(m, r, 0x002Bu);                                       /* 0x063D1A move.w #$2b, -(a7) */
    push_long(m, r, 0x00063D22u);                                   /* 0x063D1E jsr $b56.w: segment end, goes on at 0x063D22 */
    r->pc = 0x00000B56u;
    return 0;
L_063D22:
    r->a[7] += 2u;                                                  /* 0x063D22 addq.l #$2, a7 */
    r->a[0] = 0x000653C0u;                                          /* 0x063D24 lea.l $653c0.l, a0 */
    r->d[0] = set_word(r->d[0], 0x8001u);                           /* 0x063D2A move.w #$8001, d0 */
    if (call(m, r, 0x00063D34u, Kk_065640) < 0) return -1;          /* 0x063D2E jsr $65640.l */
    r->d[0] = set_word(r->d[0], 0x8005u);                           /* 0x063D34 move.w #$8005, d0 */
    if (call(m, r, 0x00063D3Eu, Kk_065640) < 0) return -1;          /* 0x063D38 jsr $65640.l */
    r->d[0] = set_word(r->d[0], 0x8006u);                           /* 0x063D3E move.w #$8006, d0 */
    if (call(m, r, 0x00063D48u, Kk_065640) < 0) return -1;          /* 0x063D42 jsr $65640.l */
    r->d[0] = 0x80000050u;                                          /* 0x063D48 move.l #$80000050, d0 */
    r->d[4] = 0x00000000u;                                          /* 0x063D4E moveq #$0, d4 */
    r->d[1] = set_byte(r->d[1], 0x00u);                             /* 0x063D50 move.b #$0, d1 */
    if (call(m, r, 0x00063D5Au, Kk_05FB48) < 0) return -1;          /* 0x063D54 jsr $5fb48.l */
    r->d[0] = 0x80010056u;                                          /* 0x063D5A move.l #$80010056, d0 */
    r->d[4] = 0x00000004u;                                          /* 0x063D60 moveq #$4, d4 */
    r->d[1] = set_byte(r->d[1], 0xFFu);                             /* 0x063D62 move.b #$ff, d1 */
    if (call(m, r, 0x00063D6Cu, Kk_05FB48) < 0) return -1;          /* 0x063D66 jsr $5fb48.l */
    if (spawn(m, r, 0x00064050u, 0x002Bu, 0x00063D7Au) < 0) return -1; /* 0x063D6C..0x063D7A move.l #$64050, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
L_063D7C:
    r->d[0] = 0x80000050u;                                          /* 0x063D7C move.l #$80000050, d0 */
    r->d[4] = 0x00000001u;                                          /* 0x063D82 moveq #$1, d4 */
    r->d[1] = set_byte(r->d[1], 0x00u);                             /* 0x063D84 move.b #$0, d1 */
    if (call(m, r, 0x00063D8Eu, Kk_05FB8A) < 0) return -1;          /* 0x063D88 jsr $5fb8a.l */
    r->d[0] = set_word(r->d[0], 0x0000u);                           /* 0x063D8E move.w #$0, d0 */
    r->pc = 0x05C6D8u;
    if (call(m, r, 0x00063D98u, Kk_05C6D8) < 0) return -1;          /* 0x063D92 jsr $5c6d8.l */
    if (r->pc == 0x00000A86u) return 0;                              /* yielded inside the callee: the task goes on at 0x063D98 */
L_063D98:
    return yield(m, r, 0x0001u, 0x00063DA0u);                       /* 0x063D98..0x063D9C move.w #$1, -(a7) ; jsr $a86.w */
L_063DA0:
    r->a[7] += 2u;                                                  /* 0x063DA0 addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x67C2u) & 0x20u) != 0u) goto L_063D7C;        /* 0x063DA2..0x063DA8 btst.b #$5, $67c2(a5) ; bne.b $63d7c */
L_063DAA:
    r->d[0] = 0x80000050u;                                          /* 0x063DAA move.l #$80000050, d0 */
    r->d[4] = 0x00000001u;                                          /* 0x063DB0 moveq #$1, d4 */
    r->d[1] = set_byte(r->d[1], 0x00u);                             /* 0x063DB2 move.b #$0, d1 */
    if (call(m, r, 0x00063DBCu, Kk_05FB8A) < 0) return -1;          /* 0x063DB6 jsr $5fb8a.l */
    return yield(m, r, 0x0001u, 0x00063DC4u);                       /* 0x063DBC..0x063DC0 move.w #$1, -(a7) ; jsr $a86.w */
L_063DC4:
    r->a[7] += 2u;                                                  /* 0x063DC4 addq.l #$2, a7 */
    r->d[0] = set_word(r->d[0], 0x002Au);                           /* 0x063DC6 move.w #$2a, d0 */
    r->pc = 0x05C6D8u;
    if (call(m, r, 0x00063DD0u, Kk_05C6D8) < 0) return -1;          /* 0x063DCA jsr $5c6d8.l */
    if (r->pc == 0x00000A86u) return 0;                              /* yielded inside the callee: the task goes on at 0x063DD0 */
L_063DD0:
    if ((int16_t)(uint16_t)r->d[0] >= 0) goto L_063DAA;             /* 0x063DD0..0x063DD2 tst.w d0 ; bpl.b $63daa */
    r->d[0] = set_word(r->d[0], 0x0018u);                           /* 0x063DD4 move.w #$18, d0 */
L_063DD8:
    push_long(m, r, r->d[0]);                                       /* 0x063DD8 movem.l d0, -(a7) */
    r->d[0] = 0x80000050u;                                          /* 0x063DDC move.l #$80000050, d0 */
    r->d[4] = 0x00000000u;                                          /* 0x063DE2 moveq #$0, d4 */
    r->d[1] = set_byte(r->d[1], 0x02u);                             /* 0x063DE4 move.b #$2, d1 */
    if (call(m, r, 0x00063DEEu, Kk_05FB8A) < 0) return -1;          /* 0x063DE8 jsr $5fb8a.l */
    pop_long(m, r, &r->d[0]);                                       /* 0x063DEE movem.l (a7)+, d0 */
    return yield(m, r, 0x0001u, 0x00063DFAu);                       /* 0x063DF2..0x063DF6 move.w #$1, -(a7) ; jsr $a86.w */
L_063DFA:
    r->a[7] += 2u;                                                  /* 0x063DFA addq.l #$2, a7 */
    if (dbra(&r->d[0])) goto L_063DD8;                              /* 0x063DFC dbra d0, $63dd8 */
    r->d[0] = set_word(r->d[0], 0x0038u);                           /* 0x063E00 move.w #$38, d0 */
L_063E04:
    push_long(m, r, r->d[0]);                                       /* 0x063E04 movem.l d0, -(a7) */
    r->d[0] = 0x80010056u;                                          /* 0x063E08 move.l #$80010056, d0 */
    r->d[4] = 0x00000004u;                                          /* 0x063E0E moveq #$4, d4 */
    r->d[1] = set_byte(r->d[1], 0x08u);                             /* 0x063E10 move.b #$8, d1 */
    if (call(m, r, 0x00063E1Au, Kk_05FB8A) < 0) return -1;          /* 0x063E14 jsr $5fb8a.l */
    pop_long(m, r, &r->d[0]);                                       /* 0x063E1A movem.l (a7)+, d0 */
    return yield(m, r, 0x0001u, 0x00063E26u);                       /* 0x063E1E..0x063E22 move.w #$1, -(a7) ; jsr $a86.w */
L_063E26:
    r->a[7] += 2u;                                                  /* 0x063E26 addq.l #$2, a7 */
    if (dbra(&r->d[0])) goto L_063E04;                              /* 0x063E28 dbra d0, $63e04 */
    if (spawn(m, r, 0x00064104u, 0x002Bu, 0x00063E3Au) < 0) return -1; /* 0x063E2C..0x063E3A move.l #$64104, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
L_063E3C:
    return yield(m, r, 0x0001u, 0x00063E44u);                       /* 0x063E3C..0x063E40 move.w #$1, -(a7) ; jsr $a86.w */
L_063E44:
    r->a[7] += 2u;                                                  /* 0x063E44 addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x67C2u) & 0x20u) != 0u) goto L_063E3C;        /* 0x063E46..0x063E4C btst.b #$5, $67c2(a5) ; bne.b $63e3c */
    r->d[0] = set_word(r->d[0], 0xFF2Bu);                           /* 0x063E4E move.w #$ff2b, d0 */
    r->d[1] = set_word(r->d[1], 0x0003u);                           /* 0x063E52 move.w #$3, d1 */
    if (call(m, r, 0x00063E5Cu, Kk_05C6D8) < 0) return -1;          /* 0x063E56 jsr $5c6d8.l */
L_063E5C:
    r->d[5] = set_word(r->d[5], 0x0080u);                           /* 0x063E5C move.w #$80, d5 */
L_063E60:
    r->d[0] = set_word(r->d[0], 0x002Bu);                           /* 0x063E60 move.w #$2b, d0 */
    r->pc = 0x05C6D8u;
    if (call(m, r, 0x00063E6Au, Kk_05C6D8) < 0) return -1;          /* 0x063E64 jsr $5c6d8.l */
    if (r->pc == 0x00000A86u) return 0;                              /* yielded inside the callee: the task goes on at 0x063E6A */
L_063E6A:
    r->d[5] = set_byte(r->d[5], (uint8_t)((uint8_t)r->d[5] + 0xFEu)); /* 0x063E6A addi.b #$fe, d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[5] + 0x0400u)); /* 0x063E6E addi.w #$400, d5 */
    r->d[4] = 0x00000000u;                                          /* 0x063E72 moveq #$0, d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)((uint16_t)r->d[4] + (uint16_t)r->d[5])); /* 0x063E74 add.w d5, d4 */
    r->d[2] = set_word(r->d[2], 0x0110u);                           /* 0x063E76 move.w #$110, d2 */
    r->d[3] = set_word(r->d[3], 0x0090u);                           /* 0x063E7A move.w #$90, d3 */
    if (call(m, r, 0x00063E84u, sKk_0481EE) < 0) return -1;         /* 0x063E7E jsr $481ee.l */
    if (call(m, r, 0x00063E8Au, Kk_048246) < 0) return -1;          /* 0x063E84 jsr $48246.l */
    wr32(m, a5 - 0x7EE4u, r->d[2]);                                 /* 0x063E8A move.l d2, -$7ee4(a5) */
    wr32(m, a5 - 0x7EECu, r->d[3]);                                 /* 0x063E8E move.l d3, -$7eec(a5) */
    r->d[4] = 0x00010000u;                                          /* 0x063E92 move.l #$10000, d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)((uint16_t)r->d[4] + (uint16_t)r->d[5])); /* 0x063E98 add.w d5, d4 */
    r->d[2] = set_word(r->d[2], 0x0110u);                           /* 0x063E9A move.w #$110, d2 */
    r->d[3] = set_word(r->d[3], 0x0090u);                           /* 0x063E9E move.w #$90, d3 */
    if (call(m, r, 0x00063EA8u, sKk_0481EE) < 0) return -1;         /* 0x063EA2 jsr $481ee.l */
    if (call(m, r, 0x00063EAEu, Kk_048246) < 0) return -1;          /* 0x063EA8 jsr $48246.l */
    wr32(m, a5 - 0x7ED4u, r->d[2]);                                 /* 0x063EAE move.l d2, -$7ed4(a5) */
    wr32(m, a5 - 0x7EDCu, r->d[3]);                                 /* 0x063EB2 move.l d3, -$7edc(a5) */
    return yield(m, r, 0x0001u, 0x00063EBEu);                       /* 0x063EB6..0x063EBA move.w #$1, -(a7) ; jsr $a86.w */
L_063EBE:
    r->a[7] += 2u;                                                  /* 0x063EBE addq.l #$2, a7 */
    if ((uint8_t)r->d[5] != 0x40u) goto L_063E60;                   /* 0x063EC0..0x063EC8 cmpi.b #$40, d5 ; beq.w $63eca ; bra.b $63e60 */
L_063ECA:
    return yield(m, r, 0x0001u, 0x00063ED2u);                       /* 0x063ECA..0x063ECE move.w #$1, -(a7) ; jsr $a86.w */
L_063ED2:
    r->a[7] += 2u;                                                  /* 0x063ED2 addq.l #$2, a7 */
    r->d[0] = set_word(r->d[0], 0x002Du);                           /* 0x063ED4 move.w #$2d, d0 */
    r->pc = 0x05C6D8u;
    if (call(m, r, 0x00063EDEu, Kk_05C6D8) < 0) return -1;          /* 0x063ED8 jsr $5c6d8.l */
    if (r->pc == 0x00000A86u) return 0;                              /* yielded inside the callee: the task goes on at 0x063EDE */
L_063EDE:
    if ((int16_t)(uint16_t)r->d[0] >= 0) goto L_063ECA;             /* 0x063EDE..0x063EE0 tst.w d0 ; bpl.b $63eca */
    return yield(m, r, 0x0020u, 0x00063EEAu);                       /* 0x063EE2..0x063EE6 move.w #$20, -(a7) ; jsr $a86.w */
L_063EEA:
    r->a[7] += 2u;                                                  /* 0x063EEA addq.l #$2, a7 */
    if (spawn(m, r, 0x00064104u, 0x002Bu, 0x00063EFAu) < 0) return -1; /* 0x063EEC..0x063EFA move.l #$64104, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
    wr8(m, a5 + 0x67C2u, (uint8_t)(rd8(m, a5 + 0x67C2u) | 0x04u));  /* 0x063EFC bset.b #$2, $67c2(a5) */
L_063F02:
    return yield(m, r, 0x0001u, 0x00063F0Au);                       /* 0x063F02..0x063F06 move.w #$1, -(a7) ; jsr $a86.w */
L_063F0A:
    r->a[7] += 2u; goto L_063F02;                                   /* 0x063F0A addq.l #$2, a7 ; 0x063F0C bra.w $63f02 */
}
