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
    r->a[0] = r->a[0] + 0x0200u;                                    /* 0x0481D0 lea.l $200(a0), a0 (no capture reaches it yet, not counted) */
    if (dbra(&r->d[4])) goto L_0481A6;                              /* 0x0481D4 dbra d4, $481a6 (no capture reaches it yet, not counted) */
    pop_long(m, r, &r->d[2]);                                       /* 0x0481D8 movem.l (a7)+, d2-d4 (no capture reaches it yet, not counted) */
    pop_long(m, r, &r->d[3]);
    pop_long(m, r, &r->d[4]);
    r->a[7] += 4u; return 0;                                        /* 0x0481DC rts (no capture reaches it yet, not counted) */
}

int Kk_063B8A(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x063B8Au: goto L_063B8A;
    case 0x063BF6u: goto L_063BF6;
    case 0x063C36u: goto L_063C36;
    case 0x063C62u: goto L_063C62;
    case 0x063C88u: goto L_063C88;
    case 0x063CB0u: goto L_063CB0;
    case 0x063CDCu: goto L_063CDC;
    case 0x063D10u: goto L_063D10;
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
    if (call(m, r, 0x00063C42u, Kk_05C6D8) < 0) return -1;          /* 0x063C3C jsr $5c6d8.l */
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
L_063CA0:
    if (call(m, r, 0x00063CA4u, Kk_063F4A) < 0) return -1;          /* 0x063CA0 jsr $63f4a(pc) */
    if (call(m, r, 0x00063CA8u, Kk_063F72) < 0) return -1;          /* 0x063CA4 jsr $63f72(pc) */
    return yield(m, r, 0x0001u, 0x00063CB0u);                       /* 0x063CA8..0x063CAC move.w #$1, -(a7) ; jsr $a86.w */
L_063CB0:
    r->a[7] += 2u;                                                  /* 0x063CB0 addq.l #$2, a7 */
    r->d[0] = set_word(r->d[0], 0x002Au);                           /* 0x063CB2 move.w #$2a, d0 */
    if (call(m, r, 0x00063CBCu, Kk_05C6D8) < 0) return -1;          /* 0x063CB6 jsr $5c6d8.l */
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
    push_long(m, r, 0x00063D22u);                                   /* 0x063D1E jsr $b56.w (never returns) */
    r->pc = 0x00000B56u;
    return 0;
}
