/* ROM 0x063014: ending cutscene task: draws the scene each frame while text pages 0x21..0x24 scroll, zooms the picture out and in,
 * fades three sprite groups in with timers 0..2 (0x05E67C), then waits for the last page and starts the closing effect.
 * ROM 0x06302A: Ghidra's separate entry for the absolute-long operand of the `jsr $5fb8a.l` at 0x063028 (mid-instruction, from a
 * false pointer match at 0x002A08); its span is the body of this task. */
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

/* ROM 0x0024D6: clear the tile page at 0x610000 and its line table at 0x62A000. */
static int sKk_0024D6(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00610000u;                                          /* 0x0024D6 lea.l $610000.l, a0 */
    r->d[1] = 0x00001000u;                                          /* 0x0024DC move.l #$1000, d1 */
    push_long(m, r, 0x000024E8u);                                   /* 0x0024E2 jsr $1fc4.l */
    if (Kk_001FC4(m, r) < 0) return -1;
    r->a[0] = 0x0062A000u;                                          /* 0x0024E8 lea.l $62a000.l, a0 */
    r->d[1] = 0x00000200u;                                          /* 0x0024EE move.l #$200, d1 */
    r->d[0] = set_word(r->d[0], 0x003Fu);                           /* 0x0024F4 move.w #$3f, d0 */
    return Kk_001FC6(m, r);                                         /* 0x0024F8 jmp $1fc6.l */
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

/* The per-frame block repeated before most yields: no scroll offset, step sprite 0x1D of slot 0, then the scene (0x063838).
 * move.w #0,$677e(a5) ; move.w #0,$6782(a5) ; moveq #$1d,d0 ; moveq #0,d4 ; move.b #$ff,d1 ; jsr $5fb8a.l ; jsr $63838.l */
static int draw_scene(const f3mem_t *m, f3regs_t *r, uint32_t ret)
{
    wr16(m, r->a[5] + 0x677Eu, 0x0000u);
    wr16(m, r->a[5] + 0x6782u, 0x0000u);
    r->d[0] = 0x0000001Du;
    r->d[4] = 0x00000000u;
    r->d[1] = set_byte(r->d[1], 0xFFu);
    if (call(m, r, ret, Kk_05FB8A) < 0) return -1;
    return call(m, r, ret + 6u, Kk_063838);
}

int Kk_063014(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x063544u: goto L_063544;
    case 0x0632CCu: goto L_0632CC;
    case 0x06315Au: goto L_06315A;
    case 0x063054u: goto L_063054;
    case 0x063738u: goto L_063738;
    case 0x0636BCu: goto L_0636BC;
    case 0x063582u: goto L_063582;
    case 0x06354Eu: goto L_06354E;
    case 0x0632D6u: goto L_0632D6;
    case 0x063164u: goto L_063164;
    case 0x06305Eu: goto L_06305E;
    case 0x063014u: goto L_063014;
    case 0x06303Cu: goto L_06303C;
    case 0x063098u: goto L_063098;
    case 0x0630D2u: goto L_0630D2;
    case 0x063110u: goto L_063110;
    case 0x063146u: goto L_063146;
    case 0x06319Eu: goto L_06319E;
    case 0x0631D8u: goto L_0631D8;
    case 0x063216u: goto L_063216;
    case 0x0632B4u: goto L_0632B4;
    case 0x0632F0u: goto L_0632F0;
    case 0x0632FEu: goto L_0632FE;
    case 0x063318u: goto L_063318;
    case 0x06333Au: goto L_06333A;
    case 0x0634D0u: goto L_0634D0;
    case 0x06350Eu: goto L_06350E;
    case 0x06351Eu: goto L_06351E;
    case 0x063572u: goto L_063572;
    case 0x063598u: goto L_063598;
    case 0x0636B0u: goto L_0636B0;
    case 0x06372Cu: goto L_06372C;
    case 0x063772u: goto L_063772;
    case 0x0637B0u: goto L_0637B0;
    default: return -1;
    }

L_063014:
    if (draw_scene(m, r, 0x0006302Eu) < 0) return -1;               /* 0x063014..0x06302E sprite 0x1D and scene */
    return yield(m, r, 0x0001u, 0x0006303Cu);                       /* 0x063034..0x063038 move.w #$1, -(a7) ; jsr $a86.w */
L_06303C:
    r->a[7] += 2u;                                                  /* 0x06303C addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x67C2u) & 0x20u) != 0u) goto L_063014;        /* 0x06303E..0x063044 btst.b #$5, $67c2(a5) ; bne.b $63014 */
    r->d[0] = set_word(r->d[0], 0xFF21u);                           /* 0x063046 move.w #$ff21, d0 */
    r->d[1] = set_word(r->d[1], 0x0003u);                           /* 0x06304A move.w #$3, d1 */
    if (call(m, r, 0x00063054u, Kk_05C6D8) < 0) return -1;          /* 0x06304E jsr $5c6d8.l */
    if (r->pc == 0x00000A86u) return 0;                             /* start call (D0.w < 0): it never waits, only step calls can */
L_063054:
    r->d[0] = set_word(r->d[0], 0x0021u);                           /* 0x063054 move.w #$21, d0 */
    r->pc = 0x05C6D8u;
    if (call(m, r, 0x0006305Eu, Kk_05C6D8) < 0) return -1;          /* 0x063058 jsr $5c6d8.l */
    if (r->pc == 0x00000A86u) return 0;                              /* yielded inside the callee: the task goes on at 0x06305E */
L_06305E:
    if ((int16_t)(uint16_t)r->d[0] < 0) goto L_06309E;              /* 0x06305E..0x063060 tst.w d0 ; bmi.w $6309e */
    r->d[0] = 0x00008006u;                                          /* 0x063064 move.l #$8006, d0 */
    if (call(m, r, 0x00063070u, Kk_05DBD6) < 0) return -1;          /* 0x06306A jsr $5dbd6.l */
    if (draw_scene(m, r, 0x0006308Au) < 0) return -1;               /* 0x063070..0x06308A sprite 0x1D and scene */
    return yield(m, r, 0x0001u, 0x00063098u);                       /* 0x063090..0x063094 move.w #$1, -(a7) ; jsr $a86.w */
L_063098:
    r->a[7] += 2u; goto L_063054;                                   /* 0x063098 addq.l #$2, a7 ; 0x06309A bra.w $63054 */
L_06309E:
    r->d[0] = set_word(r->d[0], 0x0048u);                           /* 0x06309E move.w #$48, d0 */
L_0630A2:
    push_long(m, r, r->d[0]);                                       /* 0x0630A2 movem.l d0, -(a7) */
    if (draw_scene(m, r, 0x000630C0u) < 0) return -1;               /* 0x0630A6..0x0630C0 sprite 0x1D and scene */
    pop_long(m, r, &r->d[0]);                                       /* 0x0630C6 movem.l (a7)+, d0 */
    return yield(m, r, 0x0001u, 0x000630D2u);                       /* 0x0630CA..0x0630CE move.w #$1, -(a7) ; jsr $a86.w */
L_0630D2:
    r->a[7] += 2u;                                                  /* 0x0630D2 addq.l #$2, a7 */
    if (dbra(&r->d[0])) goto L_0630A2;                              /* 0x0630D4 dbra d0, $630a2 */
    if (spawn(m, r, 0x00064104u, 0x002Bu, 0x000630E6u) < 0) return -1; /* 0x0630D8..0x0630E6 move.l #$64104, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
L_0630E8:
    if (draw_scene(m, r, 0x00063102u) < 0) return -1;               /* 0x0630E8..0x063102 sprite 0x1D and scene */
    return yield(m, r, 0x0001u, 0x00063110u);                       /* 0x063108..0x06310C move.w #$1, -(a7) ; jsr $a86.w */
L_063110:
    r->a[7] += 2u;                                                  /* 0x063110 addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x67C2u) & 0x20u) != 0u) goto L_0630E8;        /* 0x063112..0x063118 btst.b #$5, $67c2(a5) ; bne.b $630e8 */
    r->d[2] = set_word(r->d[2], 0x000Au);                           /* 0x06311A move.w #$a, d2 */
L_06311E:
    if (draw_scene(m, r, 0x00063138u) < 0) return -1;               /* 0x06311E..0x063138 sprite 0x1D and scene */
    return yield(m, r, 0x0001u, 0x00063146u);                       /* 0x06313E..0x063142 move.w #$1, -(a7) ; jsr $a86.w */
L_063146:
    r->a[7] += 2u;                                                  /* 0x063146 addq.l #$2, a7 */
    if (dbra(&r->d[2])) goto L_06311E;                              /* 0x063148 dbra d2, $6311e */
    r->d[0] = set_word(r->d[0], 0xFF22u);                           /* 0x06314C move.w #$ff22, d0 */
    r->d[1] = set_word(r->d[1], 0x0003u);                           /* 0x063150 move.w #$3, d1 */
    if (call(m, r, 0x0006315Au, Kk_05C6D8) < 0) return -1;          /* 0x063154 jsr $5c6d8.l */
    if (r->pc == 0x00000A86u) return 0;                             /* start call (D0.w < 0): it never waits, only step calls can */
L_06315A:
    r->d[0] = set_word(r->d[0], 0x0022u);                           /* 0x06315A move.w #$22, d0 */
    r->pc = 0x05C6D8u;
    if (call(m, r, 0x00063164u, Kk_05C6D8) < 0) return -1;          /* 0x06315E jsr $5c6d8.l */
    if (r->pc == 0x00000A86u) return 0;                              /* yielded inside the callee: the task goes on at 0x063164 */
L_063164:
    if ((int16_t)(uint16_t)r->d[0] < 0) goto L_0631A4;              /* 0x063164..0x063166 tst.w d0 ; bmi.w $631a4 */
    r->d[0] = 0x00018007u;                                          /* 0x06316A move.l #$18007, d0 */
    if (call(m, r, 0x00063176u, Kk_05DBD6) < 0) return -1;          /* 0x063170 jsr $5dbd6.l */
    if (draw_scene(m, r, 0x00063190u) < 0) return -1;               /* 0x063176..0x063190 sprite 0x1D and scene */
    return yield(m, r, 0x0001u, 0x0006319Eu);                       /* 0x063196..0x06319A move.w #$1, -(a7) ; jsr $a86.w */
L_06319E:
    r->a[7] += 2u; goto L_06315A;                                   /* 0x06319E addq.l #$2, a7 ; 0x0631A0 bra.w $6315a */
L_0631A4:
    r->d[0] = set_word(r->d[0], 0x0040u);                           /* 0x0631A4 move.w #$40, d0 */
L_0631A8:
    push_long(m, r, r->d[0]);                                       /* 0x0631A8 movem.l d0, -(a7) */
    if (draw_scene(m, r, 0x000631C6u) < 0) return -1;               /* 0x0631AC..0x0631C6 sprite 0x1D and scene */
    pop_long(m, r, &r->d[0]);                                       /* 0x0631CC movem.l (a7)+, d0 */
    return yield(m, r, 0x0001u, 0x000631D8u);                       /* 0x0631D0..0x0631D4 move.w #$1, -(a7) ; jsr $a86.w */
L_0631D8:
    r->a[7] += 2u;                                                  /* 0x0631D8 addq.l #$2, a7 */
    if (dbra(&r->d[0])) goto L_0631A8;                              /* 0x0631DA dbra d0, $631a8 */
    if (spawn(m, r, 0x00064104u, 0x002Bu, 0x000631ECu) < 0) return -1; /* 0x0631DE..0x0631EC move.l #$64104, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
L_0631EE:
    if (draw_scene(m, r, 0x00063208u) < 0) return -1;               /* 0x0631EE..0x063208 sprite 0x1D and scene */
    return yield(m, r, 0x0001u, 0x00063216u);                       /* 0x06320E..0x063212 move.w #$1, -(a7) ; jsr $a86.w */
L_063216:
    r->a[7] += 2u;                                                  /* 0x063216 addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x67C2u) & 0x20u) != 0u) goto L_0631EE;        /* 0x063218..0x06321E btst.b #$5, $67c2(a5) ; bne.b $631ee */
    r->d[6] = set_word(r->d[6], 0xFFFFu);                           /* 0x063220 move.w #$ffff, d6 */
    wr16(m, a5 + 0x677Eu, 0x0000u);                                 /* 0x063224 move.w #$0, $677e(a5) */
    wr16(m, a5 + 0x6782u, 0x0000u);                                 /* 0x06322A move.w #$0, $6782(a5) */
    wr32(m, a5 + 0x67BEu, 0x00000000u);                             /* 0x063230 move.l #$0, $67be(a5) */
    if (spawn(m, r, 0x000641F0u, 0x002Bu, 0x00063246u) < 0) return -1; /* 0x063238..0x063246 move.l #$641f0, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
    if (spawn(m, r, 0x0006421Cu, 0x002Bu, 0x00063256u) < 0) return -1; /* 0x063248..0x063256 move.l #$6421c, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
    r->d[5] = set_word(r->d[5], 0x0080u);                           /* 0x063258 move.w #$80, d5 */
L_06325C:
    r->d[4] = 0x00010000u;                                          /* 0x06325C move.l #$10000, d4 */
    r->d[5] = set_byte(r->d[5], (uint8_t)((uint8_t)r->d[5] + 0xFFu)); /* 0x063262 addi.b #$ff, d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[5] + 0x0200u)); /* 0x063266 addi.w #$200, d5 */
    r->d[4] = set_word(r->d[4], (uint16_t)r->d[5]);                 /* 0x06326A move.w d5, d4 */
    r->d[2] = set_word(r->d[2], 0x0040u);                           /* 0x06326C move.w #$40, d2 */
    r->d[3] = set_word(r->d[3], 0x0090u);                           /* 0x063270 move.w #$90, d3 */
    if (call(m, r, 0x0006327Au, sKk_0481EE) < 0) return -1;         /* 0x063274 jsr $481ee.l */
    if (call(m, r, 0x00063280u, Kk_048246) < 0) return -1;          /* 0x06327A jsr $48246.l */
    wr32(m, a5 - 0x7ED4u, r->d[2]);                                 /* 0x063280 move.l d2, -$7ed4(a5) */
    wr32(m, a5 - 0x7EDCu, r->d[3]);                                 /* 0x063284 move.l d3, -$7edc(a5) */
    wr32(m, a5 + 0x67BAu, r->d[5]);                                 /* 0x063288 move.l d5, $67ba(a5) */
    if (draw_scene(m, r, 0x000632A6u) < 0) return -1;               /* 0x06328C..0x0632A6 sprite 0x1D and scene */
    return yield(m, r, 0x0001u, 0x000632B4u);                       /* 0x0632AC..0x0632B0 move.w #$1, -(a7) ; jsr $a86.w */
L_0632B4:
    r->a[7] += 2u;                                                  /* 0x0632B4 addq.l #$2, a7 */
    if ((uint8_t)r->d[5] != 0x40u) goto L_06325C;                   /* 0x0632B6..0x0632BA cmpi.b #$40, d5 ; bne.w $6325c */
    r->d[0] = set_word(r->d[0], 0xFF23u);                           /* 0x0632BE move.w #$ff23, d0 */
    r->d[1] = set_word(r->d[1], 0x0003u);                           /* 0x0632C2 move.w #$3, d1 */
    if (call(m, r, 0x000632CCu, Kk_05C6D8) < 0) return -1;          /* 0x0632C6 jsr $5c6d8.l */
    if (r->pc == 0x00000A86u) return 0;
L_0632CC:
    r->d[0] = set_word(r->d[0], 0x0023u);                           /* 0x0632CC move.w #$23, d0 */
    r->pc = 0x05C6D8u;
    if (call(m, r, 0x000632D6u, Kk_05C6D8) < 0) return -1;          /* 0x0632D0 jsr $5c6d8.l */
    if (r->pc == 0x00000A86u) return 0;                              /* yielded inside the callee: the task goes on at 0x0632D6 */
L_0632D6:
    if ((int16_t)(uint16_t)r->d[0] < 0) goto L_0632F6;              /* 0x0632D6..0x0632D8 tst.w d0 ; bmi.w $632f6 */
    r->d[0] = 0x00008006u;                                          /* 0x0632DC move.l #$8006, d0 */
    if (call(m, r, 0x000632E8u, Kk_05DBD6) < 0) return -1;          /* 0x0632E2 jsr $5dbd6.l */
    return yield(m, r, 0x0001u, 0x000632F0u);                       /* 0x0632E8..0x0632EC move.w #$1, -(a7) ; jsr $a86.w */
L_0632F0:
    r->a[7] += 2u; goto L_0632CC;                                   /* 0x0632F0 addq.l #$2, a7 ; 0x0632F2 bra.w $632cc */
L_0632F6:
    return yield(m, r, 0x0040u, 0x000632FEu);                       /* 0x0632F6..0x0632FA move.w #$40, -(a7) ; jsr $a86.w */
L_0632FE:
    r->a[7] += 2u;                                                  /* 0x0632FE addq.l #$2, a7 */
    if (spawn(m, r, 0x00064104u, 0x002Bu, 0x0006330Eu) < 0) return -1; /* 0x063300..0x06330E move.l #$64104, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
L_063310:
    return yield(m, r, 0x0001u, 0x00063318u);                       /* 0x063310..0x063314 move.w #$1, -(a7) ; jsr $a86.w */
L_063318:
    r->a[7] += 2u;                                                  /* 0x063318 addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x67C2u) & 0x20u) != 0u) goto L_063310;        /* 0x06331A..0x063320 btst.b #$5, $67c2(a5) ; bne.b $63310 */
    if (spawn(m, r, 0x00064074u, 0x002Bu, 0x00063330u) < 0) return -1; /* 0x063322..0x063330 move.l #$64074, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
L_063332:
    return yield(m, r, 0x0001u, 0x0006333Au);                       /* 0x063332..0x063336 move.w #$1, -(a7) ; jsr $a86.w */
L_06333A:
    r->a[7] += 2u;                                                  /* 0x06333A addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x67C2u) & 0x20u) != 0u) goto L_063332;        /* 0x06333C..0x063342 btst.b #$5, $67c2(a5) ; bne.b $63332 */
    r->a[0] = 0x0006072Au;                                          /* 0x063344 lea.l $6072a(pc), a0 */
    r->d[0] = 0x1C20001Fu;                                          /* 0x063348 move.l #$1c20001f, d0 */
    if (call(m, r, 0x00063354u, Kk_0027FA) < 0) return -1;          /* 0x06334E jsr $27fa.l */
    r->a[0] = 0x00065406u;                                          /* 0x063354 lea.l $65406.l, a0 */
    r->d[0] = set_word(r->d[0], 0x0001u);                           /* 0x06335A move.w #$1, d0 */
    if (call(m, r, 0x00063364u, Kk_065640) < 0) return -1;          /* 0x06335E jsr $65640.l */
    if (call(m, r, 0x0006336Au, sKk_0024D6) < 0) return -1;         /* 0x063364 jsr $24d6.l */
    r->d[4] = 0xFFFF0000u;                                          /* 0x06336A move.l #$ffff0000, d4 */
    r->d[0] = 0x80030037u;                                          /* 0x063370 move.l #$80030037, d0 */
    r->d[1] = set_byte(r->d[1], 0xFFu);                             /* 0x063376 move.b #$ff, d1 */
    if (call(m, r, 0x00063380u, Kk_05FB48) < 0) return -1;          /* 0x06337A jsr $5fb48.l */
    r->d[0] = 0x80040038u;                                          /* 0x063380 move.l #$80040038, d0 */
    if (call(m, r, 0x0006338Cu, Kk_05FB48) < 0) return -1;          /* 0x063386 jsr $5fb48.l */
    r->d[0] = 0x80050039u;                                          /* 0x06338C move.l #$80050039, d0 */
    if (call(m, r, 0x00063398u, Kk_05FB48) < 0) return -1;          /* 0x063392 jsr $5fb48.l */
    r->d[0] = 0x8006003Au;                                          /* 0x063398 move.l #$8006003a, d0 */
    if (call(m, r, 0x000633A4u, Kk_05FB48) < 0) return -1;          /* 0x06339E jsr $5fb48.l */
    r->d[0] = 0x8007003Bu;                                          /* 0x0633A4 move.l #$8007003b, d0 */
    if (call(m, r, 0x000633B0u, Kk_05FB48) < 0) return -1;          /* 0x0633AA jsr $5fb48.l */
    r->d[0] = 0x80080044u;                                          /* 0x0633B0 move.l #$80080044, d0 */
    if (call(m, r, 0x000633BCu, Kk_05FB48) < 0) return -1;          /* 0x0633B6 jsr $5fb48.l */
    r->d[4] = 0xFFFF0000u;                                          /* 0x0633BC move.l #$ffff0000, d4 */
    r->d[0] = 0x80090036u;                                          /* 0x0633C2 move.l #$80090036, d0 */
    if (call(m, r, 0x000633CEu, Kk_05FB48) < 0) return -1;          /* 0x0633C8 jsr $5fb48.l */
    r->d[0] = 0x800A0045u;                                          /* 0x0633CE move.l #$800a0045, d0 */
    if (call(m, r, 0x000633DAu, Kk_05FB48) < 0) return -1;          /* 0x0633D4 jsr $5fb48.l */
    r->d[0] = 0x800B0046u;                                          /* 0x0633DA move.l #$800b0046, d0 */
    if (call(m, r, 0x000633E6u, Kk_05FB48) < 0) return -1;          /* 0x0633E0 jsr $5fb48.l */
    r->d[0] = 0x800C0047u;                                          /* 0x0633E6 move.l #$800c0047, d0 */
    if (call(m, r, 0x000633F2u, Kk_05FB48) < 0) return -1;          /* 0x0633EC jsr $5fb48.l */
    r->d[0] = 0x800D0048u;                                          /* 0x0633F2 move.l #$800d0048, d0 */
    if (call(m, r, 0x000633FEu, Kk_05FB48) < 0) return -1;          /* 0x0633F8 jsr $5fb48.l */
    r->d[0] = 0x800E0049u;                                          /* 0x0633FE move.l #$800e0049, d0 */
    if (call(m, r, 0x0006340Au, Kk_05FB48) < 0) return -1;          /* 0x063404 jsr $5fb48.l */
    r->d[0] = 0x800F004Au;                                          /* 0x06340A move.l #$800f004a, d0 */
    if (call(m, r, 0x00063416u, Kk_05FB48) < 0) return -1;          /* 0x063410 jsr $5fb48.l */
    r->d[0] = 0x8000004Bu;                                          /* 0x063416 move.l #$8000004b, d0 */
    if (call(m, r, 0x00063422u, Kk_05FB48) < 0) return -1;          /* 0x06341C jsr $5fb48.l */
    r->d[0] = 0x8001004Cu;                                          /* 0x063422 move.l #$8001004c, d0 */
    if (call(m, r, 0x0006342Eu, Kk_05FB48) < 0) return -1;          /* 0x063428 jsr $5fb48.l */
    r->d[0] = 0x8002004Du;                                          /* 0x06342E move.l #$8002004d, d0 */
    if (call(m, r, 0x0006343Au, Kk_05FB48) < 0) return -1;          /* 0x063434 jsr $5fb48.l */
    r->d[0] = 0x80020000u;                                          /* 0x06343A move.l #$80020000, d0 */
    if (call(m, r, 0x00063446u, Kk_05DE70) < 0) return -1;          /* 0x063440 jsr $5de70.l */
    r->d[0] = 0x80030001u;                                          /* 0x063446 move.l #$80030001, d0 */
    if (call(m, r, 0x00063452u, Kk_05DE70) < 0) return -1;          /* 0x06344C jsr $5de70.l */
    r->d[0] = 0x80050002u;                                          /* 0x063452 move.l #$80050002, d0 */
    if (call(m, r, 0x0006345Eu, Kk_05DE70) < 0) return -1;          /* 0x063458 jsr $5de70.l */
    r->d[0] = 0x80060003u;                                          /* 0x06345E move.l #$80060003, d0 */
    if (call(m, r, 0x0006346Au, Kk_05DE70) < 0) return -1;          /* 0x063464 jsr $5de70.l */
    r->d[0] = 0x800A0004u;                                          /* 0x06346A move.l #$800a0004, d0 */
    if (call(m, r, 0x00063476u, Kk_05DE70) < 0) return -1;          /* 0x063470 jsr $5de70.l */
    r->d[0] = 0x00010404u;                                          /* 0x063476 move.l #$10404, d0 */
    r->d[1] = 0x0000FFFFu;                                          /* 0x06347C move.l #$ffff, d1 */
    if (call(m, r, 0x00063488u, Kk_05E63E) < 0) return -1;          /* 0x063482 jsr $5e63e.l */
    if (spawn(m, r, 0x00064050u, 0x002Bu, 0x00063496u) < 0) return -1; /* 0x063488..0x063496 move.l #$64050, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
    r->d[5] = rd32(m, a5 + 0x67BAu);                                /* 0x063498 move.l $67ba(a5), d5 */
L_06349C:
    r->d[4] = 0x00010000u;                                          /* 0x06349C move.l #$10000, d4 */
    r->d[5] = set_byte(r->d[5], (uint8_t)((uint8_t)r->d[5] - 0xFEu)); /* 0x0634A2 subi.b #$fe, d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[5] - 0x0400u)); /* 0x0634A6 subi.w #$400, d5 */
    r->d[4] = set_word(r->d[4], (uint16_t)r->d[5]);                 /* 0x0634AA move.w d5, d4 */
    r->d[2] = set_word(r->d[2], 0x0040u);                           /* 0x0634AC move.w #$40, d2 */
    r->d[3] = set_word(r->d[3], 0x0090u);                           /* 0x0634B0 move.w #$90, d3 */
    if (call(m, r, 0x000634BAu, sKk_0481EE) < 0) return -1;         /* 0x0634B4 jsr $481ee.l */
    if (call(m, r, 0x000634C0u, Kk_048246) < 0) return -1;          /* 0x0634BA jsr $48246.l */
    wr32(m, a5 - 0x7ED4u, r->d[2]);                                 /* 0x0634C0 move.l d2, -$7ed4(a5) */
    wr32(m, a5 - 0x7EDCu, r->d[3]);                                 /* 0x0634C4 move.l d3, -$7edc(a5) */
    return yield(m, r, 0x0001u, 0x000634D0u);                       /* 0x0634C8..0x0634CC move.w #$1, -(a7) ; jsr $a86.w */
L_0634D0:
    r->a[7] += 2u;                                                  /* 0x0634D0 addq.l #$2, a7 */
    if ((uint8_t)r->d[5] == 0x80u) goto L_063516;                   /* 0x0634D2..0x0634D6 cmpi.b #$80, d5 ; beq.w $63516 */
    r->d[4] = 0x00010000u;                                          /* 0x0634DA move.l #$10000, d4 */
    r->d[5] = set_byte(r->d[5], (uint8_t)((uint8_t)r->d[5] - 0xFEu)); /* 0x0634E0 subi.b #$fe, d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[5] - 0x0400u)); /* 0x0634E4 subi.w #$400, d5 */
    r->d[4] = set_word(r->d[4], (uint16_t)r->d[5]);                 /* 0x0634E8 move.w d5, d4 */
    r->d[2] = set_word(r->d[2], 0x0040u);                           /* 0x0634EA move.w #$40, d2 */
    r->d[3] = set_word(r->d[3], 0x0090u);                           /* 0x0634EE move.w #$90, d3 */
    if (call(m, r, 0x000634F8u, sKk_0481EE) < 0) return -1;         /* 0x0634F2 jsr $481ee.l */
    if (call(m, r, 0x000634FEu, Kk_048246) < 0) return -1;          /* 0x0634F8 jsr $48246.l */
    wr32(m, a5 - 0x7ED4u, r->d[2]);                                 /* 0x0634FE move.l d2, -$7ed4(a5) */
    wr32(m, a5 - 0x7EDCu, r->d[3]);                                 /* 0x063502 move.l d3, -$7edc(a5) */
    return yield(m, r, 0x0001u, 0x0006350Eu);                       /* 0x063506..0x06350A move.w #$1, -(a7) ; jsr $a86.w */
L_06350E:
    r->a[7] += 2u;                                                  /* 0x06350E addq.l #$2, a7 */
    if ((uint8_t)r->d[5] != 0x80u) goto L_06349C;                   /* 0x063510..0x063514 cmpi.b #$80, d5 ; bne.b $6349c */
L_063516:
    return yield(m, r, 0x0001u, 0x0006351Eu);                       /* 0x063516..0x06351A move.w #$1, -(a7) ; jsr $a86.w */
L_06351E:
    r->a[7] += 2u;                                                  /* 0x06351E addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x67C2u) & 0x20u) != 0u) goto L_063516;        /* 0x063520..0x063526 btst.b #$5, $67c2(a5) ; bne.b $63516 */
    wr16(m, a5 + 0x677Eu, 0x0000u);                                 /* 0x063528 move.w #$0, $677e(a5) */
    wr16(m, a5 + 0x6782u, 0x0000u);                                 /* 0x06352E move.w #$0, $6782(a5) */
    r->d[5] = 0x00000000u;                                          /* 0x063534 moveq #$0, d5 */
    r->d[0] = set_word(r->d[0], 0xFF24u);                           /* 0x063536 move.w #$ff24, d0 */
    r->d[1] = set_word(r->d[1], 0x0003u);                           /* 0x06353A move.w #$3, d1 */
    if (call(m, r, 0x00063544u, Kk_05C6D8) < 0) return -1;          /* 0x06353E jsr $5c6d8.l */
    if (r->pc == 0x00000A86u) return 0;                             /* start call (D0.w < 0): it never waits, only step calls can */
L_063544:
    r->d[0] = set_word(r->d[0], 0x0024u);                           /* 0x063544 move.w #$24, d0 */
    r->pc = 0x05C6D8u;
    if (call(m, r, 0x0006354Eu, Kk_05C6D8) < 0) return -1;          /* 0x063548 jsr $5c6d8.l */
    if (r->pc == 0x00000A86u) return 0;                              /* yielded inside the callee: the task goes on at 0x06354E */
L_06354E:
    r->d[0] = 0x00000000u;                                          /* 0x06354E moveq #$0, d0 */
    if (call(m, r, 0x00063556u, Kk_05E67C) < 0) return -1;          /* 0x063550 jsr $5e6fa.l */
    if ((uint8_t)r->d[0] <= 0x03u) goto L_063578;                   /* 0x063556..0x06355A cmpi.b #$3, d0 ; bls.w $63578 */
    r->d[4] = set_word(r->d[4], (uint16_t)r->d[0]);                 /* 0x06355E move.w d0, d4 */
    r->d[4] = (r->d[4] << 16) | (r->d[4] >> 16);                    /* 0x063560 swap d4 */
    r->d[4] = set_word(r->d[4], 0x0000u);                           /* 0x063562 move.w #$0, d4 */
    if (call(m, r, 0x0006356Au, Kk_063AB4) < 0) return -1;          /* 0x063566 jsr $63ab4(pc) */
    return yield(m, r, 0x0001u, 0x00063572u);                       /* 0x06356A..0x06356E move.w #$1, -(a7) ; jsr $a86.w */
L_063572:
    r->a[7] += 2u; goto L_063544;                                   /* 0x063572 addq.l #$2, a7 ; 0x063574 bra.w $63544 */
L_063578:
    r->d[0] = set_word(r->d[0], 0x0024u);                           /* 0x063578 move.w #$24, d0 */
    r->pc = 0x05C6D8u;
    if (call(m, r, 0x00063582u, Kk_05C6D8) < 0) return -1;          /* 0x06357C jsr $5c6d8.l */
    if (r->pc == 0x00000A86u) return 0;                              /* yielded inside the callee: the task goes on at 0x063582 */
L_063582:
    if ((uint8_t)r->d[0] == 0xF0u) goto L_06359E;                   /* 0x063582..0x063586 cmpi.b #$f0, d0 ; beq.w $6359e */
    r->d[4] = 0x00000000u;                                          /* 0x06358A moveq #$0, d4 */
    if (call(m, r, 0x00063590u, Kk_063AB4) < 0) return -1;          /* 0x06358C jsr $63ab4(pc) */
    return yield(m, r, 0x0001u, 0x00063598u);                       /* 0x063590..0x063594 move.w #$1, -(a7) ; jsr $a86.w */
L_063598:
    r->a[7] += 2u; goto L_063578;                                   /* 0x063598 addq.l #$2, a7 ; 0x06359A bra.w $63578 */
L_06359E:
    r->d[0] = 0x00010202u;                                          /* 0x06359E move.l #$10202, d0 */
    r->d[1] = 0x8080FFFFu;                                          /* 0x0635A4 move.l #$8080ffff, d1 */
    if (call(m, r, 0x000635B0u, Kk_05E63E) < 0) return -1;          /* 0x0635AA jsr $5e63e.l */
    r->d[0] = 0x01010202u;                                          /* 0x0635B0 move.l #$1010202, d0 */
    r->d[1] = 0x6868FFFFu;                                          /* 0x0635B6 move.l #$6868ffff, d1 */
    if (call(m, r, 0x000635C2u, Kk_05E63E) < 0) return -1;          /* 0x0635BC jsr $5e63e.l */
    r->d[0] = 0x02010202u;                                          /* 0x0635C2 move.l #$2010202, d0 */
    r->d[1] = 0x5050FFFFu;                                          /* 0x0635C8 move.l #$5050ffff, d1 */
    if (call(m, r, 0x000635D4u, Kk_05E63E) < 0) return -1;          /* 0x0635CE jsr $5e63e.l */
    wr32(m, a5 + 0x67BAu, 0x00000000u);                             /* 0x0635D4 move.l #$0, $67ba(a5) */
    wr32(m, a5 + 0x67BEu, 0x00000000u);                             /* 0x0635DC move.l #$0, $67be(a5) */
L_0635E4:
    r->a[0] = a5 + 0x67BAu;                                         /* 0x0635E4 lea.l $67ba(a5), a0 */
    if (rd8(m, r->a[0]) == 0u) goto L_0635F8;                       /* 0x0635E8..0x0635EA tst.b (a0) ; beq.w $635f8 */
L_0635EE:
    r->d[4] = 0x80800000u; goto L_06360E;                           /* 0x0635EE move.l #$80800000, d4 ; 0x0635F4 bra.w $6360e */
L_0635F8:
    r->d[0] = 0x00000000u;                                          /* 0x0635F8 moveq #$0, d0 */
    if (call(m, r, 0x00063600u, Kk_05E67C) < 0) return -1;          /* 0x0635FA jsr $5e6fa.l */
    if ((uint8_t)r->d[0] <= 0x83u) goto L_0636CC;                   /* 0x063600..0x063604 cmpi.b #$83, d0 ; bls.w $636cc */
    r->d[4] = 0x00000000u;                                          /* 0x063608 moveq #$0, d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)r->d[0]);                 /* 0x06360A move.w d0, d4 */
    r->d[4] = (r->d[4] << 16) | (r->d[4] >> 16);                    /* 0x06360C swap d4 */
L_06360E:
    if (call(m, r, 0x00063612u, Kk_063B2C) < 0) return -1;          /* 0x06360E jsr $63b2c(pc) */
    if (call(m, r, 0x00063616u, Kk_063B40) < 0) return -1;          /* 0x063612 jsr $63b40(pc) */
    if (call(m, r, 0x0006361Au, Kk_063B54) < 0) return -1;          /* 0x063616 jsr $63b54(pc) */
    if (call(m, r, 0x0006361Eu, Kk_063B68) < 0) return -1;          /* 0x06361A jsr $63b68(pc) */
    if (call(m, r, 0x00063622u, Kk_063B7C) < 0) return -1;          /* 0x06361E jsr $63b7c(pc) */
    r->a[0] = a5 + 0x67BAu;                                         /* 0x063622 lea.l $67ba(a5), a0 */
    if (rd8(m, r->a[0] + 0x0001u) == 0u) goto L_063638;             /* 0x063626..0x06362A tst.b $1(a0) ; beq.w $63638 */
L_06362E:
    r->d[4] = 0x68680000u; goto L_06364E;                           /* 0x06362E move.l #$68680000, d4 ; 0x063634 bra.w $6364e */
L_063638:
    r->d[0] = 0x00000001u;                                          /* 0x063638 moveq #$1, d0 */
    if (call(m, r, 0x00063640u, Kk_05E67C) < 0) return -1;          /* 0x06363A jsr $5e6fa.l */
    if ((uint8_t)r->d[0] <= 0x6Cu) goto L_0636D8;                   /* 0x063640..0x063644 cmpi.b #$6c, d0 ; bls.w $636d8 */
    r->d[4] = 0x00000000u;                                          /* 0x063648 moveq #$0, d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)r->d[0]);                 /* 0x06364A move.w d0, d4 */
    r->d[4] = (r->d[4] << 16) | (r->d[4] >> 16);                    /* 0x06364C swap d4 */
L_06364E:
    if (call(m, r, 0x00063652u, Kk_063A56) < 0) return -1;          /* 0x06364E jsr $63a56(pc) */
    if (call(m, r, 0x00063656u, Kk_063A6A) < 0) return -1;          /* 0x063652 jsr $63a6a(pc) */
    if (call(m, r, 0x0006365Au, Kk_063A7E) < 0) return -1;          /* 0x063656 jsr $63a7e(pc) */
    if (call(m, r, 0x0006365Eu, Kk_063A92) < 0) return -1;          /* 0x06365A jsr $63a92(pc) */
    if (call(m, r, 0x00063662u, Kk_063AA6) < 0) return -1;          /* 0x06365E jsr $63aa6(pc) */
    r->a[0] = a5 + 0x67BAu;                                         /* 0x063662 lea.l $67ba(a5), a0 */
    if (rd8(m, r->a[0] + 0x0002u) == 0u) goto L_063678;             /* 0x063666..0x06366A tst.b $2(a0) ; beq.w $63678 */
L_06366E:
    r->d[4] = 0x50500000u; goto L_06368E;                           /* 0x06366E move.l #$50500000, d4 ; 0x063674 bra.w $6368e */
L_063678:
    r->d[0] = 0x00000002u;                                          /* 0x063678 moveq #$2, d0 */
    if (call(m, r, 0x00063680u, Kk_05E67C) < 0) return -1;          /* 0x06367A jsr $5e6fa.l */
    if ((uint8_t)r->d[0] <= 0x53u) goto L_0636E6;                   /* 0x063680..0x063684 cmpi.b #$53, d0 ; bls.w $636e6 */
    r->d[4] = 0x00000000u;                                          /* 0x063688 moveq #$0, d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)r->d[0]);                 /* 0x06368A move.w d0, d4 */
    r->d[4] = (r->d[4] << 16) | (r->d[4] >> 16);                    /* 0x06368C swap d4 */
L_06368E:
    if (call(m, r, 0x00063692u, Kk_063B18) < 0) return -1;          /* 0x06368E jsr $63b18(pc) */
    if (call(m, r, 0x00063696u, Kk_063AC8) < 0) return -1;          /* 0x063692 jsr $63ac8(pc) */
    if (call(m, r, 0x0006369Au, Kk_063ADC) < 0) return -1;          /* 0x063696 jsr $63adc(pc) */
    if (call(m, r, 0x0006369Eu, Kk_063AF0) < 0) return -1;          /* 0x06369A jsr $63af0(pc) */
    if (call(m, r, 0x000636A2u, Kk_063B04) < 0) return -1;          /* 0x06369E jsr $63b04(pc) */
    r->d[4] = 0x00000000u;                                          /* 0x0636A2 moveq #$0, d4 */
    if (call(m, r, 0x000636A8u, Kk_063AB4) < 0) return -1;          /* 0x0636A4 jsr $63ab4(pc) */
    return yield(m, r, 0x0001u, 0x000636B0u);                       /* 0x0636A8..0x0636AC move.w #$1, -(a7) ; jsr $a86.w */
L_0636B0:
    r->a[7] += 2u;                                                  /* 0x0636B0 addq.l #$2, a7 */
    r->d[0] = set_word(r->d[0], 0x0018u);                           /* 0x0636B2 move.w #$18, d0 */
    r->pc = 0x05C6D8u;
    if (call(m, r, 0x000636BCu, Kk_05C6D8) < 0) return -1;          /* 0x0636B6 jsr $5c6d8.l */
    if (r->pc == 0x00000A86u) return 0;                              /* yielded inside the callee: the task goes on at 0x0636BC */
L_0636BC:
    if (rd32(m, a5 + 0x67BAu) != 0xFFFFFF00u) goto L_0635E4; else goto L_0636F4; /* 0x0636BC..0x0636C8 cmpi.l #$ffffff00, $67ba(a5) ; bne.w $635e4 ; bra.w $636f4 */
L_0636CC:
    r->a[0] = a5 + 0x67BAu;                                         /* 0x0636CC lea.l $67ba(a5), a0 */
    wr8(m, r->a[0], 0xFFu); goto L_0635EE;                          /* 0x0636D0 move.b #$ff, (a0) ; 0x0636D4 bra.w $635ee */
L_0636D8:
    r->a[0] = a5 + 0x67BAu;                                         /* 0x0636D8 lea.l $67ba(a5), a0 */
    wr8(m, r->a[0] + 0x0001u, 0xFFu); goto L_06362E;                /* 0x0636DC move.b #$ff, $1(a0) ; 0x0636E2 bra.w $6362e */
L_0636E6:
    r->a[0] = a5 + 0x67BAu;                                         /* 0x0636E6 lea.l $67ba(a5), a0 */
    wr8(m, r->a[0] + 0x0002u, 0xFFu); goto L_06366E;                /* 0x0636EA move.b #$ff, $2(a0) ; 0x0636F0 bra.w $6366e */
L_0636F4:
    r->d[0] = 0x80000008u;                                          /* 0x0636F4 move.l #$80000008, d0 */
    if (call(m, r, 0x00063700u, Kk_05DBD6) < 0) return -1;          /* 0x0636FA jsr $5dbd6.l */
L_063700:
    r->d[0] = 0x00000008u;                                          /* 0x063700 moveq #$8, d0 */
    if (call(m, r, 0x00063708u, Kk_05DBD6) < 0) return -1;          /* 0x063702 jsr $5dbd6.l */
    r->d[0] = 0x00000000u;                                          /* 0x063708 moveq #$0, d0 */
    if (call(m, r, 0x0006370Eu, Kk_06398A) < 0) return -1;          /* 0x06370A jsr $6398a(pc) */
    wr32(m, a5 + 0x677Eu, 0x00000000u);                             /* 0x06370E move.l #$0, $677e(a5) */
    wr32(m, a5 + 0x6782u, 0x00000000u);                             /* 0x063716 move.l #$0, $6782(a5) */
    r->d[4] = 0x00000000u;                                          /* 0x06371E moveq #$0, d4 */
    if (call(m, r, 0x00063724u, Kk_063AB4) < 0) return -1;          /* 0x063720 jsr $63ab4(pc) */
    return yield(m, r, 0x0001u, 0x0006372Cu);                       /* 0x063724..0x063728 move.w #$1, -(a7) ; jsr $a86.w */
L_06372C:
    r->a[7] += 2u;                                                  /* 0x06372C addq.l #$2, a7 */
    r->d[0] = set_word(r->d[0], 0x0018u);                           /* 0x06372E move.w #$18, d0 */
    r->pc = 0x05C6D8u;
    if (call(m, r, 0x00063738u, Kk_05C6D8) < 0) return -1;          /* 0x063732 jsr $5c6d8.l */
    if (r->pc == 0x00000A86u) return 0;                              /* yielded inside the callee: the task goes on at 0x063738 */
L_063738:
    if ((int16_t)(uint16_t)r->d[0] >= 0) goto L_063700;             /* 0x063738..0x06373A tst.w d0 ; bpl.b $63700 */
    r->d[0] = set_word(r->d[0], 0x0020u);                           /* 0x06373C move.w #$20, d0 */
L_063740:
    push_long(m, r, r->d[0]);                                       /* 0x063740 movem.l d0, -(a7) */
    r->d[0] = 0x00000008u;                                          /* 0x063744 moveq #$8, d0 */
    if (call(m, r, 0x0006374Cu, Kk_05DBD6) < 0) return -1;          /* 0x063746 jsr $5dbd6.l */
    if (call(m, r, 0x00063750u, Kk_06398A) < 0) return -1;          /* 0x06374C jsr $6398a(pc) */
    wr32(m, a5 + 0x677Eu, 0x00000000u);                             /* 0x063750 move.l #$0, $677e(a5) */
    wr32(m, a5 + 0x6782u, 0x00000000u);                             /* 0x063758 move.l #$0, $6782(a5) */
    r->d[4] = 0x00000000u;                                          /* 0x063760 moveq #$0, d4 */
    if (call(m, r, 0x00063766u, Kk_063AB4) < 0) return -1;          /* 0x063762 jsr $63ab4(pc) */
    pop_long(m, r, &r->d[0]);                                       /* 0x063766 movem.l (a7)+, d0 */
    return yield(m, r, 0x0001u, 0x00063772u);                       /* 0x06376A..0x06376E move.w #$1, -(a7) ; jsr $a86.w */
L_063772:
    r->a[7] += 2u;                                                  /* 0x063772 addq.l #$2, a7 */
    if (dbra(&r->d[0])) goto L_063740;                              /* 0x063774 dbra d0, $63740 */
    if (spawn(m, r, 0x00064104u, 0x002Bu, 0x00063786u) < 0) return -1; /* 0x063778..0x063786 move.l #$64104, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
    wr8(m, a5 + 0x67C2u, (uint8_t)(rd8(m, a5 + 0x67C2u) | 0x04u));  /* 0x063788 bset.b #$2, $67c2(a5) */
L_06378E:
    if (call(m, r, 0x00063792u, Kk_06398A) < 0) return -1;          /* 0x06378E jsr $6398a(pc) */
    wr32(m, a5 + 0x677Eu, 0x00000000u);                             /* 0x063792 move.l #$0, $677e(a5) */
    wr32(m, a5 + 0x6782u, 0x00000000u);                             /* 0x06379A move.l #$0, $6782(a5) */
    r->d[4] = 0x00000000u;                                          /* 0x0637A2 moveq #$0, d4 */
    if (call(m, r, 0x000637A8u, Kk_063AB4) < 0) return -1;          /* 0x0637A4 jsr $63ab4(pc) */
    return yield(m, r, 0x0001u, 0x000637B0u);                       /* 0x0637A8..0x0637AC move.w #$1, -(a7) ; jsr $a86.w */
L_0637B0:
    r->a[7] += 2u; goto L_06378E;                                   /* 0x0637B0 addq.l #$2, a7 ; 0x0637B2 bra.w $6378e */
}
