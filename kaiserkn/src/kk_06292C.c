/* ROM 0x06292C: ending cutscene task: shows the pictures of text pages 0x1B..0x1F, zooming two layers in for pages 0x1C and 0x1F
 * and stepping the background script (0x05DBD6) while each page scrolls. */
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

int Kk_06292C(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x062C80u: goto L_062C80;
    case 0x062BE0u: goto L_062BE0;
    case 0x062ABEu: goto L_062ABE;
    case 0x0629D6u: goto L_0629D6;
    case 0x062988u: goto L_062988;
    case 0x0629A4u: goto L_0629A4;
    case 0x062D18u: goto L_062D18;
    case 0x062CFEu: goto L_062CFE;
    case 0x062C90u: goto L_062C90;
    case 0x062C06u: goto L_062C06;
    case 0x062BEEu: goto L_062BEE;
    case 0x062ACAu: goto L_062ACA;
    case 0x062A4Eu: goto L_062A4E;
    case 0x0629E4u: goto L_0629E4;
    case 0x062992u: goto L_062992;
    case 0x06292Cu: goto L_06292C;
    case 0x062962u: goto L_062962;
    case 0x0629ACu: goto L_0629AC;
    case 0x0629BEu: goto L_0629BE;
    case 0x062A38u: goto L_062A38;
    case 0x062A5Cu: goto L_062A5C;
    case 0x062A6Au: goto L_062A6A;
    case 0x062A84u: goto L_062A84;
    case 0x062A98u: goto L_062A98;
    case 0x062AD8u: goto L_062AD8;
    case 0x062AE6u: goto L_062AE6;
    case 0x062B00u: goto L_062B00;
    case 0x062B22u: goto L_062B22;
    case 0x062BC8u: goto L_062BC8;
    case 0x062BF6u: goto L_062BF6;
    case 0x062C20u: goto L_062C20;
    case 0x062C4Au: goto L_062C4A;
    case 0x062C68u: goto L_062C68;
    case 0x062CE4u: goto L_062CE4;
    case 0x062D06u: goto L_062D06;
    case 0x062D26u: goto L_062D26;
    case 0x062D60u: goto L_062D60;
    case 0x062D90u: goto L_062D90;
    case 0x0629C8u: goto L_0629C8;
    default: return -1;
    }

L_06292C:
    r->d[0] = set_word(r->d[0], 0x1234u);                           /* 0x06292C move.w #$1234, d0 */
    if (call(m, r, 0x00062936u, sKk_048196) < 0) return -1;         /* 0x062930 jsr $48196.l */
    r->d[0] = set_word(r->d[0], 0x0003u);                           /* 0x062936 move.w #$3, d0 */
    if (call(m, r, 0x00062940u, Kk_05FD28) < 0) return -1;          /* 0x06293A jsr $5fd28.l */
    r->a[0] = 0x00065334u;                                          /* 0x062940 lea.l $65334.l, a0 */
    r->d[0] = set_word(r->d[0], 0x0000u);                           /* 0x062946 move.w #$0, d0 */
    if (call(m, r, 0x00062950u, Kk_065640) < 0) return -1;          /* 0x06294A jsr $65640.l */
    r->d[0] = set_word(r->d[0], 0x0003u);                           /* 0x062950 move.w #$3, d0 */
    if (call(m, r, 0x0006295Au, Kk_065640) < 0) return -1;          /* 0x062954 jsr $65640.l */
L_06295A:
    return yield(m, r, 0x0001u, 0x00062962u);                       /* 0x06295A..0x06295E move.w #$1, -(a7) ; jsr $a86.w */
L_062962:
    r->a[7] += 2u;                                                  /* 0x062962 addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x67C2u) & 0x40u) != 0u) goto L_06295A;        /* 0x062964..0x06296A btst.b #$6, $67c2(a5) ; bne.b $6295a */
    r->d[0] = 0x80008001u;                                          /* 0x06296C move.l #$80008001, d0 */
    if (call(m, r, 0x00062978u, Kk_05DBD6) < 0) return -1;          /* 0x062972 jsr $5dbd6.l */
    r->d[2] = 0x00000000u;                                          /* 0x062978 moveq #$0, d2 */
    r->d[0] = set_word(r->d[0], 0xFF1Bu);                           /* 0x06297A move.w #$ff1b, d0 */
    r->d[1] = set_word(r->d[1], 0x0003u);                           /* 0x06297E move.w #$3, d1 */
    if (call(m, r, 0x00062988u, Kk_05C6D8) < 0) return -1;          /* 0x062982 jsr $5c6d8.l */
    if (r->pc == 0x00000A86u) return 0;                             /* start call (D0.w < 0): it never waits, only step calls can */
L_062988:
    r->d[0] = set_word(r->d[0], 0x001Bu);                           /* 0x062988 move.w #$1b, d0 */
    r->pc = 0x05C6D8u;
    if (call(m, r, 0x00062992u, Kk_05C6D8) < 0) return -1;          /* 0x06298C jsr $5c6d8.l */
    if (r->pc == 0x00000A86u) return 0;                              /* yielded inside the callee: the task goes on at 0x062992 */
L_062992:
    if ((int16_t)(uint16_t)r->d[0] < 0) goto L_0629B2;              /* 0x062992..0x062994 tst.w d0 ; bmi.w $629b2 */
    r->d[0] = 0x00008001u;                                          /* 0x062998 move.l #$8001, d0 */
    if (call(m, r, 0x000629A4u, Kk_05DBD6) < 0) return -1;          /* 0x06299E jsr $5dbd6.l */
L_0629A4:
    return yield(m, r, 0x0001u, 0x000629ACu);                       /* 0x0629A4..0x0629A8 move.w #$1, -(a7) ; jsr $a86.w */
L_0629AC:
    r->a[7] += 2u; goto L_062988;                                   /* 0x0629AC addq.l #$2, a7 ; 0x0629AE bra.w $62988 */
L_0629B2:
    r->d[0] = set_word(r->d[0], 0x0040u);                           /* 0x0629B2 move.w #$40, d0 */
L_0629B6:
    return yield(m, r, 0x0001u, 0x000629BEu);                       /* 0x0629B6..0x0629BA move.w #$1, -(a7) ; jsr $a86.w */
L_0629BE:
    r->a[7] += 2u;                                                  /* 0x0629BE addq.l #$2, a7 */
    if (dbra(&r->d[0])) goto L_0629B6;                              /* 0x0629C0 dbra d0, $629b6 */
    r->pc = 0x00060CF2u;
    return call(m, r, 0x000629C8u, Kk_060CF2);                      /* 0x0629C4 jsr $60cf2(pc): yields there, comes back at 0x0629C8 */
L_0629C8:
    r->d[0] = set_word(r->d[0], 0xFF1Cu);                           /* 0x0629C8 move.w #$ff1c, d0 */
    r->d[1] = set_word(r->d[1], 0x0003u);                           /* 0x0629CC move.w #$3, d1 */
    if (call(m, r, 0x000629D6u, Kk_05C6D8) < 0) return -1;          /* 0x0629D0 jsr $5c6d8.l */
    if (r->pc == 0x00000A86u) return 0;                             /* start call (D0.w < 0): it never waits, only step calls can */
L_0629D6:
    r->d[5] = set_word(r->d[5], 0x0080u);                           /* 0x0629D6 move.w #$80, d5 */
L_0629DA:
    r->d[0] = set_word(r->d[0], 0x001Cu);                           /* 0x0629DA move.w #$1c, d0 */
    r->pc = 0x05C6D8u;
    if (call(m, r, 0x000629E4u, Kk_05C6D8) < 0) return -1;          /* 0x0629DE jsr $5c6d8.l */
    if (r->pc == 0x00000A86u) return 0;                              /* yielded inside the callee: the task goes on at 0x0629E4 */
L_0629E4:
    r->d[4] = 0x00010000u;                                          /* 0x0629E4 move.l #$10000, d4 */
    r->d[5] = set_byte(r->d[5], (uint8_t)((uint8_t)r->d[5] + 0xFEu)); /* 0x0629EA addi.b #$fe, d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[5] + 0x0400u)); /* 0x0629EE addi.w #$400, d5 */
    r->d[4] = set_word(r->d[4], (uint16_t)r->d[5]);                 /* 0x0629F2 move.w d5, d4 */
    r->d[2] = set_word(r->d[2], 0x0070u);                           /* 0x0629F4 move.w #$70, d2 */
    r->d[3] = set_word(r->d[3], 0x0065u);                           /* 0x0629F8 move.w #$65, d3 */
    if (call(m, r, 0x00062A02u, sKk_0481EE) < 0) return -1;         /* 0x0629FC jsr $481ee.l */
    if (call(m, r, 0x00062A08u, Kk_048246) < 0) return -1;          /* 0x062A02 jsr $48246.l */
    wr32(m, a5 - 0x7ED4u, r->d[2]);                                 /* 0x062A08 move.l d2, -$7ed4(a5) */
    wr32(m, a5 - 0x7EDCu, r->d[3]);                                 /* 0x062A0C move.l d3, -$7edc(a5) */
    r->d[4] = 0x00000000u;                                          /* 0x062A10 moveq #$0, d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)r->d[5]);                 /* 0x062A12 move.w d5, d4 */
    r->d[2] = set_word(r->d[2], 0x0070u);                           /* 0x062A14 move.w #$70, d2 */
    r->d[3] = set_word(r->d[3], 0x0080u);                           /* 0x062A18 move.w #$80, d3 */
    if (call(m, r, 0x00062A22u, sKk_0481EE) < 0) return -1;         /* 0x062A1C jsr $481ee.l */
    if (call(m, r, 0x00062A28u, Kk_048246) < 0) return -1;          /* 0x062A22 jsr $48246.l */
    wr32(m, a5 - 0x7EE4u, r->d[2]);                                 /* 0x062A28 move.l d2, -$7ee4(a5) */
    wr32(m, a5 - 0x7EECu, r->d[3]);                                 /* 0x062A2C move.l d3, -$7eec(a5) */
    return yield(m, r, 0x0001u, 0x00062A38u);                       /* 0x062A30..0x062A34 move.w #$1, -(a7) ; jsr $a86.w */
L_062A38:
    r->a[7] += 2u;                                                  /* 0x062A38 addq.l #$2, a7 */
    if ((uint8_t)r->d[5] != 0x40u) goto L_0629DA;                   /* 0x062A3A..0x062A42 cmpi.b #$40, d5 ; beq.w $62a44 ; bra.b $629da */
L_062A44:
    r->d[0] = set_word(r->d[0], 0x001Cu);                           /* 0x062A44 move.w #$1c, d0 */
    r->pc = 0x05C6D8u;
    if (call(m, r, 0x00062A4Eu, Kk_05C6D8) < 0) return -1;          /* 0x062A48 jsr $5c6d8.l */
    if (r->pc == 0x00000A86u) return 0;                              /* yielded inside the callee: the task goes on at 0x062A4E */
L_062A4E:
    if ((int16_t)(uint16_t)r->d[0] < 0) goto L_062A62;              /* 0x062A4E..0x062A50 tst.w d0 ; bmi.w $62a62 */
    return yield(m, r, 0x0001u, 0x00062A5Cu);                       /* 0x062A54..0x062A58 move.w #$1, -(a7) ; jsr $a86.w */
L_062A5C:
    r->a[7] += 2u; goto L_062A44;                                   /* 0x062A5C addq.l #$2, a7 ; 0x062A5E bra.w $62a44 */
L_062A62:
    return yield(m, r, 0x0040u, 0x00062A6Au);                       /* 0x062A62..0x062A66 move.w #$40, -(a7) ; jsr $a86.w */
L_062A6A:
    r->a[7] += 2u;                                                  /* 0x062A6A addq.l #$2, a7 */
    if (spawn(m, r, 0x00064104u, 0x002Bu, 0x00062A7Au) < 0) return -1; /* 0x062A6C..0x062A7A move.l #$64104, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
L_062A7C:
    return yield(m, r, 0x0001u, 0x00062A84u);                       /* 0x062A7C..0x062A80 move.w #$1, -(a7) ; jsr $a86.w */
L_062A84:
    r->a[7] += 2u;                                                  /* 0x062A84 addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x67C2u) & 0x20u) != 0u) goto L_062A7C;        /* 0x062A86..0x062A8C btst.b #$5, $67c2(a5) ; bne.b $62a7c */
    r->d[1] = 0x00000000u;                                          /* 0x062A8E moveq #$0, d1 */
L_062A90:
    return yield(m, r, 0x0001u, 0x00062A98u);                       /* 0x062A90..0x062A94 move.w #$1, -(a7) ; jsr $a86.w */
L_062A98:
    r->a[7] += 2u;                                                  /* 0x062A98 addq.l #$2, a7 */
    r->d[1] = r->d[1] + 0x00004000u;                                /* 0x062A9A addi.l #$4000, d1 */
    r->d[1] = (r->d[1] << 16) | (r->d[1] >> 16);                    /* 0x062AA0 swap d1 */
    wr16(m, a5 - 0x7EDCu, (uint16_t)(rd16(m, a5 - 0x7EDCu) + (uint16_t)r->d[1])); /* 0x062AA2 add.w d1, -$7edc(a5) */
    r->d[1] = (r->d[1] << 16) | (r->d[1] >> 16);                    /* 0x062AA6 swap d1 */
    if ((int32_t)r->d[1] <= (int32_t)0x00030000u) goto L_062A90;    /* 0x062AA8..0x062AAE cmpi.l #$30000, d1 ; ble.b $62a90 */
    r->d[0] = set_word(r->d[0], 0xFF1Du);                           /* 0x062AB0 move.w #$ff1d, d0 */
    r->d[1] = set_word(r->d[1], 0x0003u);                           /* 0x062AB4 move.w #$3, d1 */
    if (call(m, r, 0x00062ABEu, Kk_05C6D8) < 0) return -1;          /* 0x062AB8 jsr $5c6d8.l */
    if (r->pc == 0x00000A86u) return 0;
L_062ABE:
    r->d[1] = 0x00000000u;                                          /* 0x062ABE moveq #$0, d1 */
L_062AC0:
    r->d[0] = set_word(r->d[0], 0x001Du);                           /* 0x062AC0 move.w #$1d, d0 */
    r->pc = 0x05C6D8u;
    if (call(m, r, 0x00062ACAu, Kk_05C6D8) < 0) return -1;          /* 0x062AC4 jsr $5c6d8.l */
    if (r->pc == 0x00000A86u) return 0;                              /* yielded inside the callee: the task goes on at 0x062ACA */
L_062ACA:
    if ((int16_t)(uint16_t)r->d[0] < 0) goto L_062ADE;              /* 0x062ACA..0x062ACC tst.w d0 ; bmi.w $62ade */
    return yield(m, r, 0x0001u, 0x00062AD8u);                       /* 0x062AD0..0x062AD4 move.w #$1, -(a7) ; jsr $a86.w */
L_062AD8:
    r->a[7] += 2u; goto L_062AC0;                                   /* 0x062AD8 addq.l #$2, a7 ; 0x062ADA bra.w $62ac0 */
L_062ADE:
    return yield(m, r, 0x0040u, 0x00062AE6u);                       /* 0x062ADE..0x062AE2 move.w #$40, -(a7) ; jsr $a86.w */
L_062AE6:
    r->a[7] += 2u;                                                  /* 0x062AE6 addq.l #$2, a7 */
    if (spawn(m, r, 0x00064104u, 0x002Bu, 0x00062AF6u) < 0) return -1; /* 0x062AE8..0x062AF6 move.l #$64104, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
L_062AF8:
    return yield(m, r, 0x0001u, 0x00062B00u);                       /* 0x062AF8..0x062AFC move.w #$1, -(a7) ; jsr $a86.w */
L_062B00:
    r->a[7] += 2u;                                                  /* 0x062B00 addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x67C2u) & 0x20u) != 0u) goto L_062AF8;        /* 0x062B02..0x062B08 btst.b #$5, $67c2(a5) ; bne.b $62af8 */
    if (spawn(m, r, 0x00064074u, 0x002Bu, 0x00062B18u) < 0) return -1; /* 0x062B0A..0x062B18 move.l #$64074, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
L_062B1A:
    return yield(m, r, 0x0001u, 0x00062B22u);                       /* 0x062B1A..0x062B1E move.w #$1, -(a7) ; jsr $a86.w */
L_062B22:
    r->a[7] += 2u;                                                  /* 0x062B22 addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x67C2u) & 0x20u) != 0u) goto L_062B1A;        /* 0x062B24..0x062B2A btst.b #$5, $67c2(a5) ; bne.w $62b1a */
    r->d[4] = 0x00010080u;                                          /* 0x062B2E move.l #$10080, d4 */
    if (call(m, r, 0x00062B3Au, Kk_048246) < 0) return -1;          /* 0x062B34 jsr $48246.l */
    r->d[4] = 0x00000080u;                                          /* 0x062B3A move.l #$80, d4 */
    if (call(m, r, 0x00062B46u, Kk_048246) < 0) return -1;          /* 0x062B40 jsr $48246.l */
    wr16(m, a5 - 0x7ED4u, 0x0000u);                                 /* 0x062B46 move.w #$0, -$7ed4(a5) */
    wr16(m, a5 - 0x7EDCu, 0x0000u);                                 /* 0x062B4C move.w #$0, -$7edc(a5) */
    wr16(m, a5 - 0x7EE4u, 0x0000u);                                 /* 0x062B52 move.w #$0, -$7ee4(a5) */
    wr16(m, a5 - 0x7EECu, 0x0000u);                                 /* 0x062B58 move.w #$0, -$7eec(a5) */
    r->a[0] = 0x00065334u;                                          /* 0x062B5E lea.l $65334.l, a0 */
    r->d[0] = set_word(r->d[0], 0x0001u);                           /* 0x062B64 move.w #$1, d0 */
    if (call(m, r, 0x00062B6Eu, Kk_065640) < 0) return -1;          /* 0x062B68 jsr $65640.l */
    r->d[0] = set_word(r->d[0], 0x0006u);                           /* 0x062B6E move.w #$6, d0 */
    if (call(m, r, 0x00062B78u, Kk_065640) < 0) return -1;          /* 0x062B72 jsr $65640.l */
    r->d[0] = 0x80008002u;                                          /* 0x062B78 move.l #$80008002, d0 */
    if (call(m, r, 0x00062B84u, Kk_05DBD6) < 0) return -1;          /* 0x062B7E jsr $5dbd6.l */
    r->d[0] = 0x80018003u;                                          /* 0x062B84 move.l #$80018003, d0 */
    if (call(m, r, 0x00062B90u, Kk_05DBD6) < 0) return -1;          /* 0x062B8A jsr $5dbd6.l */
    if (spawn(m, r, 0x00064050u, 0x002Bu, 0x00062B9Eu) < 0) return -1; /* 0x062B90..0x062B9E move.l #$64050, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
    if (spawn(m, r, 0x00062D96u, 0x002Bu, 0x00062BAEu) < 0) return -1; /* 0x062BA0..0x062BAE move.l #$62d96, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
L_062BB0:
    r->d[0] = set_word(r->d[0], 0x000Eu);                           /* 0x062BB0 move.w #$e, d0 */
    r->d[0] = 0x00018003u;                                          /* 0x062BB4 move.l #$18003, d0 */
    if (call(m, r, 0x00062BC0u, Kk_05DBD6) < 0) return -1;          /* 0x062BBA jsr $5dbd6.l */
    return yield(m, r, 0x0001u, 0x00062BC8u);                       /* 0x062BC0..0x062BC4 move.w #$1, -(a7) ; jsr $a86.w */
L_062BC8:
    r->a[7] += 2u;                                                  /* 0x062BC8 addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x67C2u) & 0x20u) != 0u) goto L_062BB0;        /* 0x062BCA..0x062BD0 btst.b #$5, $67c2(a5) ; bne.b $62bb0 */
    r->d[0] = set_word(r->d[0], 0xFF1Eu);                           /* 0x062BD2 move.w #$ff1e, d0 */
    r->d[1] = set_word(r->d[1], 0x0003u);                           /* 0x062BD6 move.w #$3, d1 */
    if (call(m, r, 0x00062BE0u, Kk_05C6D8) < 0) return -1;          /* 0x062BDA jsr $5c6d8.l */
    if (r->pc == 0x00000A86u) return 0;                             /* start call (D0.w < 0): it never waits, only step calls can */
L_062BE0:
    r->d[1] = set_word(r->d[1], 0x0046u);                           /* 0x062BE0 move.w #$46, d1 */
L_062BE4:
    r->d[0] = set_word(r->d[0], 0x001Eu);                           /* 0x062BE4 move.w #$1e, d0 */
    r->pc = 0x05C6D8u;
    if (call(m, r, 0x00062BEEu, Kk_05C6D8) < 0) return -1;          /* 0x062BE8 jsr $5c6d8.l */
    if (r->pc == 0x00000A86u) return 0;                              /* yielded inside the callee: the task goes on at 0x062BEE */
L_062BEE:
    return yield(m, r, 0x0001u, 0x00062BF6u);                       /* 0x062BEE..0x062BF2 move.w #$1, -(a7) ; jsr $a86.w */
L_062BF6:
    r->a[7] += 2u;                                                  /* 0x062BF6 addq.l #$2, a7 */
    if (dbra(&r->d[1])) goto L_062BE4;                              /* 0x062BF8 dbra d1, $62be4 */
L_062BFC:
    r->d[0] = set_word(r->d[0], 0x001Eu);                           /* 0x062BFC move.w #$1e, d0 */
    r->pc = 0x05C6D8u;
    if (call(m, r, 0x00062C06u, Kk_05C6D8) < 0) return -1;          /* 0x062C00 jsr $5c6d8.l */
    if (r->pc == 0x00000A86u) return 0;                              /* yielded inside the callee: the task goes on at 0x062C06 */
L_062C06:
    if ((int16_t)(uint16_t)r->d[0] < 0) goto L_062C26;              /* 0x062C06..0x062C08 tst.w d0 ; bmi.w $62c26 */
    r->d[0] = 0x00018003u;                                          /* 0x062C0C move.l #$18003, d0 */
    if (call(m, r, 0x00062C18u, Kk_05DBD6) < 0) return -1;          /* 0x062C12 jsr $5dbd6.l */
    return yield(m, r, 0x0001u, 0x00062C20u);                       /* 0x062C18..0x062C1C move.w #$1, -(a7) ; jsr $a86.w */
L_062C20:
    r->a[7] += 2u; goto L_062BFC;                                   /* 0x062C20 addq.l #$2, a7 ; 0x062C22 bra.w $62bfc */
L_062C26:
    r->d[0] = set_word(r->d[0], 0x0040u);                           /* 0x062C26 move.w #$40, d0 */
L_062C2A:
    push_long(m, r, r->d[0]);                                       /* 0x062C2A movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], 0x000Eu);                           /* 0x062C2E move.w #$e, d0 */
    r->d[0] = 0x00018003u;                                          /* 0x062C32 move.l #$18003, d0 */
    if (call(m, r, 0x00062C3Eu, Kk_05DBD6) < 0) return -1;          /* 0x062C38 jsr $5dbd6.l */
    pop_long(m, r, &r->d[0]);                                       /* 0x062C3E movem.l (a7)+, d0 */
    return yield(m, r, 0x0001u, 0x00062C4Au);                       /* 0x062C42..0x062C46 move.w #$1, -(a7) ; jsr $a86.w */
L_062C4A:
    r->a[7] += 2u;                                                  /* 0x062C4A addq.l #$2, a7 */
    if (dbra(&r->d[0])) goto L_062C2A;                              /* 0x062C4C dbra d0, $62c2a */
    if (spawn(m, r, 0x00064104u, 0x002Bu, 0x00062C5Eu) < 0) return -1; /* 0x062C50..0x062C5E move.l #$64104, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
L_062C60:
    return yield(m, r, 0x0001u, 0x00062C68u);                       /* 0x062C60..0x062C64 move.w #$1, -(a7) ; jsr $a86.w */
L_062C68:
    r->a[7] += 2u;                                                  /* 0x062C68 addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x67C2u) & 0x20u) != 0u) goto L_062C60;        /* 0x062C6A..0x062C70 btst.b #$5, $67c2(a5) ; bne.b $62c60 */
    r->d[0] = set_word(r->d[0], 0xFF1Fu);                           /* 0x062C72 move.w #$ff1f, d0 */
    r->d[1] = set_word(r->d[1], 0x0003u);                           /* 0x062C76 move.w #$3, d1 */
    if (call(m, r, 0x00062C80u, Kk_05C6D8) < 0) return -1;          /* 0x062C7A jsr $5c6d8.l */
    if (r->pc == 0x00000A86u) return 0;                             /* start call (D0.w < 0): it never waits, only step calls can */
L_062C80:
    r->d[5] = set_word(r->d[5], 0x0080u);                           /* 0x062C80 move.w #$80, d5 */
    r->d[6] = 0x00000000u;                                          /* 0x062C84 moveq #$0, d6 */
L_062C86:
    r->d[0] = set_word(r->d[0], 0x001Fu);                           /* 0x062C86 move.w #$1f, d0 */
    r->pc = 0x05C6D8u;
    if (call(m, r, 0x00062C90u, Kk_05C6D8) < 0) return -1;          /* 0x062C8A jsr $5c6d8.l */
    if (r->pc == 0x00000A86u) return 0;                              /* yielded inside the callee: the task goes on at 0x062C90 */
L_062C90:
    r->d[4] = 0x00010000u;                                          /* 0x062C90 move.l #$10000, d4 */
    r->d[5] = set_byte(r->d[5], (uint8_t)((uint8_t)r->d[5] + 0xFEu)); /* 0x062C96 addi.b #$fe, d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[5] + 0x0400u)); /* 0x062C9A addi.w #$400, d5 */
    r->d[4] = set_word(r->d[4], (uint16_t)r->d[5]);                 /* 0x062C9E move.w d5, d4 */
    r->d[2] = set_word(r->d[2], 0x009Fu);                           /* 0x062CA0 move.w #$9f, d2 */
    r->d[3] = set_word(r->d[3], 0x009Bu);                           /* 0x062CA4 move.w #$9b, d3 */
    if (call(m, r, 0x00062CAEu, sKk_0481EE) < 0) return -1;         /* 0x062CA8 jsr $481ee.l */
    if (call(m, r, 0x00062CB4u, Kk_048246) < 0) return -1;          /* 0x062CAE jsr $48246.l */
    wr32(m, a5 - 0x7ED4u, r->d[2]);                                 /* 0x062CB4 move.l d2, -$7ed4(a5) */
    wr32(m, a5 - 0x7EDCu, r->d[3]);                                 /* 0x062CB8 move.l d3, -$7edc(a5) */
    r->d[4] = 0x00000000u;                                          /* 0x062CBC moveq #$0, d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)r->d[5]);                 /* 0x062CBE move.w d5, d4 */
    r->d[2] = set_word(r->d[2], 0x009Fu);                           /* 0x062CC0 move.w #$9f, d2 */
    r->d[3] = set_word(r->d[3], 0x009Bu);                           /* 0x062CC4 move.w #$9b, d3 */
    if (call(m, r, 0x00062CCEu, sKk_0481EE) < 0) return -1;         /* 0x062CC8 jsr $481ee.l */
    if (call(m, r, 0x00062CD4u, Kk_048246) < 0) return -1;          /* 0x062CCE jsr $48246.l */
    wr32(m, a5 - 0x7EE4u, r->d[2]);                                 /* 0x062CD4 move.l d2, -$7ee4(a5) */
    wr32(m, a5 - 0x7EECu, r->d[3]);                                 /* 0x062CD8 move.l d3, -$7eec(a5) */
    return yield(m, r, 0x0001u, 0x00062CE4u);                       /* 0x062CDC..0x062CE0 move.w #$1, -(a7) ; jsr $a86.w */
L_062CE4:
    r->a[7] += 2u;                                                  /* 0x062CE4 addq.l #$2, a7 */
    if ((uint8_t)r->d[5] != 0x40u) goto L_062C86;                   /* 0x062CE6..0x062CEE cmpi.b #$40, d5 ; beq.w $62cf0 ; bra.b $62c86 */
    r->d[1] = set_word(r->d[1], 0x0046u);                           /* 0x062CF0 move.w #$46, d1 */
L_062CF4:
    r->d[0] = set_word(r->d[0], 0x001Fu);                           /* 0x062CF4 move.w #$1f, d0 */
    r->pc = 0x05C6D8u;
    if (call(m, r, 0x00062CFEu, Kk_05C6D8) < 0) return -1;          /* 0x062CF8 jsr $5c6d8.l */
    if (r->pc == 0x00000A86u) return 0;                              /* yielded inside the callee: the task goes on at 0x062CFE */
L_062CFE:
    return yield(m, r, 0x0001u, 0x00062D06u);                       /* 0x062CFE..0x062D02 move.w #$1, -(a7) ; jsr $a86.w */
L_062D06:
    r->a[7] += 2u;                                                  /* 0x062D06 addq.l #$2, a7 */
    if (dbra(&r->d[1])) goto L_062CF4;                              /* 0x062D08 dbra d1, $62cf4 */
    r->d[3] = 0x00000000u;                                          /* 0x062D0C moveq #$0, d3 */
L_062D0E:
    r->d[0] = set_word(r->d[0], 0x001Fu);                           /* 0x062D0E move.w #$1f, d0 */
    r->pc = 0x05C6D8u;
    if (call(m, r, 0x00062D18u, Kk_05C6D8) < 0) return -1;          /* 0x062D12 jsr $5c6d8.l */
    if (r->pc == 0x00000A86u) return 0;                              /* yielded inside the callee: the task goes on at 0x062D18 */
L_062D18:
    if ((int16_t)(uint16_t)r->d[0] < 0) goto L_062D40;              /* 0x062D18..0x062D1A tst.w d0 ; bmi.w $62d40 */
    return yield(m, r, 0x0001u, 0x00062D26u);                       /* 0x062D1E..0x062D22 move.w #$1, -(a7) ; jsr $a86.w */
L_062D26:
    r->a[7] += 2u;                                                  /* 0x062D26 addq.l #$2, a7 */
    push_long(m, r, r->d[0]);                                       /* 0x062D28 movem.l d0, -(a7) */
    r->d[0] = 0x00018003u;                                          /* 0x062D2C move.l #$18003, d0 */
    if (call(m, r, 0x00062D38u, Kk_05DBD6) < 0) return -1;          /* 0x062D32 jsr $5dbd6.l */
    pop_long(m, r, &r->d[0]); goto L_062D0E;                        /* 0x062D38 movem.l (a7)+, d0 ; 0x062D3C bra.w $62d0e */
L_062D40:
    r->d[0] = set_word(r->d[0], 0x0020u);                           /* 0x062D40 move.w #$20, d0 */
L_062D44:
    push_long(m, r, r->d[0]);                                       /* 0x062D44 movem.l d0, -(a7) */
    r->d[0] = 0x00018003u;                                          /* 0x062D48 move.l #$18003, d0 */
    if (call(m, r, 0x00062D54u, Kk_05DBD6) < 0) return -1;          /* 0x062D4E jsr $5dbd6.l */
    pop_long(m, r, &r->d[0]);                                       /* 0x062D54 movem.l (a7)+, d0 */
    return yield(m, r, 0x0001u, 0x00062D60u);                       /* 0x062D58..0x062D5C move.w #$1, -(a7) ; jsr $a86.w */
L_062D60:
    r->a[7] += 2u;                                                  /* 0x062D60 addq.l #$2, a7 */
    if (dbra(&r->d[0])) goto L_062D44;                              /* 0x062D62 dbra d0, $62d44 */
    if (spawn(m, r, 0x00064104u, 0x002Bu, 0x00062D74u) < 0) return -1; /* 0x062D66..0x062D74 move.l #$64104, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
    wr8(m, a5 + 0x67C2u, (uint8_t)(rd8(m, a5 + 0x67C2u) | 0x04u));  /* 0x062D76 bset.b #$2, $67c2(a5) */
L_062D7C:
    r->d[0] = 0x00018003u;                                          /* 0x062D7C move.l #$18003, d0 */
    if (call(m, r, 0x00062D88u, Kk_05DBD6) < 0) return -1;          /* 0x062D82 jsr $5dbd6.l */
    return yield(m, r, 0x0001u, 0x00062D90u);                       /* 0x062D88..0x062D8C move.w #$1, -(a7) ; jsr $a86.w */
L_062D90:
    r->a[7] += 2u; goto L_062D7C;                                   /* 0x062D90 addq.l #$2, a7 ; 0x062D92 bra.w $62d7c */
}
