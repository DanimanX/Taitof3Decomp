/* ROM 0x069FE4 to 0x06A196: tasks of the scene 0x069BA6 (blinking, slides, zoom and shake of the layers).
 * ROM 0x06A1BC and 0x06A49A: ending scene scripts (scenes 7, 11 and 12 of the table 0x066FDE); 0x06A3B6, 0x06A3F8, 0x06A454, 0x06A56C: their tasks.
 * They share the counters A5+0x6A48/0x6A4C, the drawing offsets A5+0x677E/0x6782 and the flags A5+0x67C2 and A5+0x6A62. */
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

int Kk_069FE4(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x06A542u: goto L_06A542;
    case 0x06A3AEu: goto L_06A3AE;
    case 0x06A2E2u: goto L_06A2E2;
    case 0x06A2C0u: goto L_06A2C0;
    case 0x06A21Cu: goto L_06A21C;
    case 0x06A01Eu: goto L_06A01E;
    case 0x06A032u: goto L_06A032;
    case 0x069FE4u: goto L_069FE4;
    case 0x06A008u: goto L_06A008;
    case 0x06A00Cu: goto L_06A00C;
    case 0x06A040u: goto L_06A040;
    case 0x06A04Au: goto L_06A04A;
    case 0x06A05Au: goto L_06A05A;
    case 0x06A06Cu: goto L_06A06C;
    case 0x06A072u: goto L_06A072;
    case 0x06A086u: goto L_06A086;
    case 0x06A08Cu: goto L_06A08C;
    case 0x06A0B6u: goto L_06A0B6;
    case 0x06A0C6u: goto L_06A0C6;
    case 0x06A0D6u: goto L_06A0D6;
    case 0x06A0F6u: goto L_06A0F6;
    case 0x06A104u: goto L_06A104;
    case 0x06A150u: goto L_06A150;
    case 0x06A166u: goto L_06A166;
    case 0x06A186u: goto L_06A186;
    case 0x06A196u: goto L_06A196;
    case 0x06A1B6u: goto L_06A1B6;
    case 0x06A1BCu: goto L_06A1BC;
    case 0x06A1C0u: goto L_06A1C0;
    case 0x06A220u: goto L_06A220;
    case 0x06A234u: goto L_06A234;
    case 0x06A238u: goto L_06A238;
    case 0x06A250u: goto L_06A250;
    case 0x06A2A2u: goto L_06A2A2;
    case 0x06A2C4u: goto L_06A2C4;
    case 0x06A2C8u: goto L_06A2C8;
    case 0x06A2E6u: goto L_06A2E6;
    case 0x06A2EAu: goto L_06A2EA;
    case 0x06A308u: goto L_06A308;
    case 0x06A324u: goto L_06A324;
    case 0x06A396u: goto L_06A396;
    case 0x06A3B2u: goto L_06A3B2;
    case 0x06A3B6u: goto L_06A3B6;
    case 0x06A3F2u: goto L_06A3F2;
    case 0x06A3F8u: goto L_06A3F8;
    case 0x06A41Cu: goto L_06A41C;
    case 0x06A450u: goto L_06A450;
    case 0x06A454u: goto L_06A454;
    case 0x06A494u: goto L_06A494;
    case 0x06A49Au: goto L_06A49A;
    case 0x06A4F2u: goto L_06A4F2;
    case 0x06A51Cu: goto L_06A51C;
    case 0x06A546u: goto L_06A546;
    case 0x06A552u: goto L_06A552;
    case 0x06A566u: goto L_06A566;
    case 0x06A56Cu: goto L_06A56C;
    case 0x06A57Cu: goto L_06A57C;
    default: return -1;
    }

L_069FE4:
    if ((rd8(m, a5 + 0x67C2u) & 0x10u) == 0u) goto L_06A000;        /* 0x069FE4..0x069FEA btst.b #$4, $67c2(a5) ; beq.b $6a000 */
    wr32(m, a5 + 0x6782u, 0x00000000u);                             /* 0x069FEC move.l #$0, $6782(a5) */
    r->d[0] = 0x00000002u;                                          /* 0x069FF4 moveq #$2, d0 */
    r->d[4] = set_word(r->d[4], 0x000Fu);                           /* 0x069FF6 move.w #$f, d4 */
    if (call(m, r, 0x0006A000u, Kk_065752) < 0) return -1;          /* 0x069FFA jsr $65752.l */
L_06A000:
    return yield(m, r, 0x0001u, 0x0006A008u);                       /* 0x06A000..0x06A004 move.w #$1, -(a7) ; jsr $a86.w */
L_06A008:
    r->a[7] += 2u; goto L_069FE4;                                   /* 0x06A008 addq.l #$2, a7 ; 0x06A00A bra.b $69fe4 */
L_06A00C:
    r->d[0] = set_word(r->d[0], 0x0009u);                           /* 0x06A00C move.w #$9, d0 */
L_06A010:
    wr8(m, a5 + 0x67C2u, (uint8_t)(rd8(m, a5 + 0x67C2u) | 0x10u));  /* 0x06A010 bset.b #$4, $67c2(a5) */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[0]);                 /* 0x06A016 move.w d0, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 0x0007u)); /* 0x06A018 addq.w #$7, d1 */
    push_long(m, r, 0x0006A01Eu); goto L_06A04A;                    /* 0x06A01A jsr $6a04a(pc) */
L_06A01E:
    if ((int16_t)(uint16_t)r->d[1] >= 0) goto L_06A040;             /* 0x06A01E..0x06A020 tst.w d1 ; bpl.b $6a040 */
    wr8(m, a5 + 0x67C2u, (uint8_t)(rd8(m, a5 + 0x67C2u) & ~0x10u)); /* 0x06A022 bclr.b #$4, $67c2(a5) */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[0]);                 /* 0x06A028 move.w d0, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 0x0009u)); /* 0x06A02A addi.w #$9, d1 */
    push_long(m, r, 0x0006A032u); goto L_06A04A;                    /* 0x06A02E jsr $6a04a(pc) */
L_06A032:
    if ((int16_t)(uint16_t)r->d[1] >= 0) goto L_06A040;             /* 0x06A032..0x06A034 tst.w d1 ; bpl.b $6a040 */
    if ((int16_t)(uint16_t)r->d[0] < 0) goto L_06A03C;              /* 0x06A036..0x06A038 tst.w d0 ; bmi.b $6a03c */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 0x0003u)); /* 0x06A03A subq.w #$3, d0 */
L_06A03C:
    goto L_06A010;                                                  /* 0x06A03C bra.w $6a010 */
L_06A040:
    wr8(m, a5 + 0x67C2u, (uint8_t)(rd8(m, a5 + 0x67C2u) & ~0x10u)); /* 0x06A040 bclr.b #$4, $67c2(a5) */
    return call(m, r, 0x0006A04Au, sKk_000CFE);                     /* 0x06A046 jsr $cfe.w */
L_06A04A:
    if ((rd8(m, a5 + 0x67C2u) & 0x08u) != 0u) goto L_06A062;        /* 0x06A04A..0x06A050 btst.b #$3, $67c2(a5) ; bne.b $6a062 */
    return yield(m, r, 0x0001u, 0x0006A05Au);                       /* 0x06A052..0x06A056 move.w #$1, -(a7) ; jsr $a86.w */
L_06A05A:
    r->a[7] += 2u;                                                  /* 0x06A05A addq.l #$2, a7 */
    if (dbra(&r->d[1])) goto L_06A04A;                              /* 0x06A05C dbra d1, $6a04a */
    goto RTS;                                                       /* 0x06A060 rts */
L_06A062:
    wr8(m, a5 + 0x67C2u, (uint8_t)(rd8(m, a5 + 0x67C2u) ^ 0x10u));  /* 0x06A062 bchg.b #$4, $67c2(a5) */
    return call(m, r, 0x0006A06Cu, sKk_000CFE);                     /* 0x06A068 jsr $cfe.w */
L_06A06C:
    r->d[4] = set_byte(r->d[4], (uint8_t)((uint8_t)r->d[4] & ~0x01u)); goto L_06A076; /* 0x06A06C bclr.b #$0, d4 ; 0x06A070 bra.b $6a076 */
L_06A072:
    r->d[4] = set_byte(r->d[4], (uint8_t)((uint8_t)r->d[4] | 0x01u)); /* 0x06A072 bset.b #$0, d4 */
L_06A076:
    r->d[0] = 0x00028000u;                                          /* 0x06A076 move.l #$28000, d0 */
    r->a[0] = a5 + 0x6A48u;                                         /* 0x06A07C lea.l $6a48(a5), a0 */
    r->d[1] = set_word(r->d[1], 0x0024u); goto L_06A0A0;            /* 0x06A080 move.w #$24, d1 ; 0x06A084 bra.b $6a0a0 */
L_06A086:
    r->d[4] = set_byte(r->d[4], (uint8_t)((uint8_t)r->d[4] & ~0x01u)); goto L_06A090; /* 0x06A086 bclr.b #$0, d4 ; 0x06A08A bra.b $6a090 */
L_06A08C:
    r->d[4] = set_byte(r->d[4], (uint8_t)((uint8_t)r->d[4] | 0x01u)); /* 0x06A08C bset.b #$0, d4 */
L_06A090:
    r->d[0] = 0x00028000u;                                          /* 0x06A090 move.l #$28000, d0 */
    r->d[0] = (uint32_t)(0u - r->d[0]);                             /* 0x06A096 neg.l d0 */
    r->a[0] = a5 + 0x6A4Cu;                                         /* 0x06A098 lea.l $6a4c(a5), a0 */
    r->d[1] = set_word(r->d[1], 0x0017u);                           /* 0x06A09C move.w #$17, d1 */
L_06A0A0:
    r->d[2] = set_word(r->d[2], 0x0001u);                           /* 0x06A0A0 move.w #$1, d2 */
    wr32(m, r->a[0], 0x00000000u);                                  /* 0x06A0A4 move.l #$0, (a0) */
L_06A0AA:
    r->d[3] = set_word(r->d[3], (uint16_t)r->d[1]);                 /* 0x06A0AA move.w d1, d3 */
L_06A0AC:
    wr32(m, r->a[0], rd32(m, r->a[0]) + r->d[0]);                   /* 0x06A0AC add.l d0, (a0) */
    return yield(m, r, 0x0001u, 0x0006A0B6u);                       /* 0x06A0AE..0x06A0B2 move.w #$1, -(a7) ; jsr $a86.w */
L_06A0B6:
    r->a[7] += 2u;                                                  /* 0x06A0B6 addq.l #$2, a7 */
    if (dbra(&r->d[3])) goto L_06A0AC;                              /* 0x06A0B8 dbra d3, $6a0ac */
    r->d[0] = (uint32_t)(0u - r->d[0]);                             /* 0x06A0BC neg.l d0 */
    return yield(m, r, 0x0060u, 0x0006A0C6u);                       /* 0x06A0BE..0x06A0C2 move.w #$60, -(a7) ; jsr $a86.w */
L_06A0C6:
    r->a[7] += 2u;                                                  /* 0x06A0C6 addq.l #$2, a7 */
    if (((uint8_t)r->d[4] & 0x01u) != 0u) goto L_06A0D2;            /* 0x06A0C8..0x06A0CC btst.b #$0, d4 ; bne.b $6a0d2 */
    if (dbra(&r->d[2])) goto L_06A0AA;                              /* 0x06A0CE dbra d2, $6a0aa */
L_06A0D2:
    return call(m, r, 0x0006A0D6u, sKk_000CFE);                     /* 0x06A0D2 jsr $cfe.w */
L_06A0D6:
    r->a[0] = 0x000654B0u;                                          /* 0x06A0D6 lea.l $654b0.l, a0 */
    r->d[0] = set_word(r->d[0], 0x8004u);                           /* 0x06A0DC move.w #$8004, d0 */
    if (call(m, r, 0x0006A0E6u, Kk_065640) < 0) return -1;          /* 0x06A0E0 jsr $65640.l */
    r->d[0] = set_word(r->d[0], 0x0013u);                           /* 0x06A0E6 move.w #$13, d0 */
L_06A0EA:
    wr16(m, a5 - 0x7EE4u, (uint16_t)(rd16(m, a5 - 0x7EE4u) - 0x0008u)); /* 0x06A0EA subq.w #$8, -$7ee4(a5) */
    return yield(m, r, 0x0001u, 0x0006A0F6u);                       /* 0x06A0EE..0x06A0F2 move.w #$1, -(a7) ; jsr $a86.w */
L_06A0F6:
    r->a[7] += 2u;                                                  /* 0x06A0F6 addq.l #$2, a7 */
    if (dbra(&r->d[0])) goto L_06A0EA;                              /* 0x06A0F8 dbra d0, $6a0ea */
    return yield(m, r, 0x0010u, 0x0006A104u);                       /* 0x06A0FC..0x06A100 move.w #$10, -(a7) ; jsr $a86.w */
L_06A104:
    r->a[7] += 2u;                                                  /* 0x06A104 addq.l #$2, a7 */
    r->d[5] = rd32(m, a5 - 0x7EE4u);                                /* 0x06A106 move.l -$7ee4(a5), d5 */
    r->d[4] = 0x00000080u;                                          /* 0x06A10A move.l #$80, d4 */
    r->d[0] = set_word(r->d[0], 0x0800u);                           /* 0x06A110 move.w #$800, d0 */
    r->d[1] = set_word(r->d[1], 0x0004u);                           /* 0x06A114 move.w #$4, d1 */
    r->d[3] = set_word(r->d[3], 0x0001u);                           /* 0x06A118 move.w #$1, d3 */
L_06A11C:
    r->d[2] = set_word(r->d[2], 0x0010u);                           /* 0x06A11C move.w #$10, d2 */
L_06A120:
    push_long(m, r, r->d[5]);                                       /* 0x06A120 movem.l d0-d5, -(a7) */
    push_long(m, r, r->d[4]);
    push_long(m, r, r->d[3]);
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);
    r->d[2] = set_word(r->d[2], 0x00D0u);                           /* 0x06A124 move.w #$d0, d2 */
    r->d[3] = set_word(r->d[3], 0x0088u);                           /* 0x06A128 move.w #$88, d3 */
    if (call(m, r, 0x0006A132u, sKk_0481EE) < 0) return -1;         /* 0x06A12C jsr $481ee.l */
    if (call(m, r, 0x0006A138u, Kk_048246) < 0) return -1;          /* 0x06A132 jsr $48246.l */
    wr32(m, a5 - 0x7EE4u, r->d[2]);                                 /* 0x06A138 move.l d2, -$7ee4(a5) */
    wr32(m, a5 - 0x7EE4u, rd32(m, a5 - 0x7EE4u) + r->d[5]);         /* 0x06A13C add.l d5, -$7ee4(a5) */
    wr32(m, a5 - 0x7EECu, r->d[3]);                                 /* 0x06A140 move.l d3, -$7eec(a5) */
    pop_long(m, r, &r->d[0]);                                       /* 0x06A144 movem.l (a7)+, d0-d5 */
    pop_long(m, r, &r->d[1]);
    pop_long(m, r, &r->d[2]);
    pop_long(m, r, &r->d[3]);
    pop_long(m, r, &r->d[4]);
    pop_long(m, r, &r->d[5]);
    return yield(m, r, 0x0001u, 0x0006A150u);                       /* 0x06A148..0x06A14C move.w #$1, -(a7) ; jsr $a86.w */
L_06A150:
    r->a[7] += 2u;                                                  /* 0x06A150 addq.l #$2, a7 */
    r->d[4] = set_word(r->d[4], (uint16_t)((uint16_t)r->d[4] + (uint16_t)r->d[0])); /* 0x06A152 add.w d0, d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)((uint16_t)r->d[4] - (uint16_t)r->d[1])); /* 0x06A154 sub.w d1, d4 */
    if (dbra(&r->d[2])) goto L_06A120;                              /* 0x06A156 dbra d2, $6a120 */
    r->d[0] = set_word(r->d[0], (uint16_t)(0u - (uint16_t)r->d[0])); /* 0x06A15A neg.w d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)(0u - (uint16_t)r->d[1])); /* 0x06A15C neg.w d1 */
    return yield(m, r, 0x0020u, 0x0006A166u);                       /* 0x06A15E..0x06A162 move.w #$20, -(a7) ; jsr $a86.w */
L_06A166:
    r->a[7] += 2u;                                                  /* 0x06A166 addq.l #$2, a7 */
    if (dbra(&r->d[3])) goto L_06A11C;                              /* 0x06A168 dbra d3, $6a11c */
    r->d[1] = set_word(r->d[1], 0x000Bu);                           /* 0x06A16C move.w #$b, d1 */
    r->d[2] = 0x00010000u;                                          /* 0x06A170 move.l #$10000, d2 */
L_06A176:
    r->d[0] = set_word(r->d[0], 0x0009u);                           /* 0x06A176 move.w #$9, d0 */
L_06A17A:
    wr32(m, a5 - 0x7EECu, rd32(m, a5 - 0x7EECu) + r->d[2]);         /* 0x06A17A add.l d2, -$7eec(a5) */
    return yield(m, r, 0x0001u, 0x0006A186u);                       /* 0x06A17E..0x06A182 move.w #$1, -(a7) ; jsr $a86.w */
L_06A186:
    r->a[7] += 2u;                                                  /* 0x06A186 addq.l #$2, a7 */
    if (dbra(&r->d[0])) goto L_06A17A;                              /* 0x06A188 dbra d0, $6a17a */
    r->d[2] = (uint32_t)(0u - r->d[2]);                             /* 0x06A18C neg.l d2 */
    if (dbra(&r->d[1])) goto L_06A176;                              /* 0x06A18E dbra d1, $6a176 */
    return call(m, r, 0x0006A196u, sKk_000CFE);                     /* 0x06A192 jsr $cfe.w */
L_06A196:
    r->d[0] = 0x00000318u;                                          /* 0x06A196 move.l #$318, d0 */
    if (enter(m, r, 0x0006A1A2u, 0x0006570Au, Kk_06570A) < 0) return -1; /* 0x06A19C jsr $6570a.l */
L_06A1A2:
    r->d[4] = set_word(r->d[4], 0x0000u);                           /* 0x06A1A2 move.w #$0, d4 */
    r->d[0] = 0x00000003u;                                          /* 0x06A1A6 moveq #$3, d0 */
    if (call(m, r, 0x0006A1AEu, Kk_065752) < 0) return -1;          /* 0x06A1A8 jsr $65752.l */
    return yield(m, r, 0x0001u, 0x0006A1B6u);                       /* 0x06A1AE..0x06A1B2 move.w #$1, -(a7) ; jsr $a86.w */
L_06A1B6:
    r->a[7] += 2u; goto L_06A1A2;                                   /* 0x06A1B6 addq.l #$2, a7 ; 0x06A1B8 bra.w $6a1a2 */
L_06A1BC:
    if (enter(m, r, 0x0006A1C0u, 0x0006AB30u, Kk_06AB12) < 0) return -1; /* 0x06A1BC jsr $6ab30(pc) */
    if (r->pc == 0x00000A86u) return 0;
L_06A1C0:
    r->d[0] = set_word(r->d[0], 0x3467u);                           /* 0x06A1C0 move.w #$3467, d0 */
    if (call(m, r, 0x0006A1CAu, sKk_048196) < 0) return -1;         /* 0x06A1C4 jsr $48196.l */
    r->d[0] = set_word(r->d[0], 0x51EFu);                           /* 0x06A1CA move.w #$51ef, d0 */
    if (call(m, r, 0x0006A1D4u, Kk_04817C) < 0) return -1;          /* 0x06A1CE jsr $4817c.l */
    wr32(m, a5 + 0x6A48u, 0u);                                      /* 0x06A1D4 clr.l $6a48(a5) */
    wr32(m, a5 + 0x6A4Cu, 0u);                                      /* 0x06A1D8 clr.l $6a4c(a5) */
    wr8(m, a5 + 0x6A62u, 0u);                                       /* 0x06A1DC clr.b $6a62(a5) */
    wr8(m, a5 + 0x6A51u, 0u);                                       /* 0x06A1E0 clr.b $6a51(a5) */
    wr32(m, a5 + 0x677Eu, 0x00000000u);                             /* 0x06A1E4 move.l #$0, $677e(a5) */
    wr32(m, a5 + 0x6782u, 0x00000000u);                             /* 0x06A1EC move.l #$0, $6782(a5) */
    r->a[0] = 0x000655F0u;                                          /* 0x06A1F4 lea.l $655f0.l, a0 */
    r->d[0] = set_word(r->d[0], 0x8000u);                           /* 0x06A1FA move.w #$8000, d0 */
    if (call(m, r, 0x0006A204u, Kk_065640) < 0) return -1;          /* 0x06A1FE jsr $65640.l */
    r->d[0] = set_word(r->d[0], 0x0003u);                           /* 0x06A204 move.w #$3, d0 */
    if (call(m, r, 0x0006A20Eu, Kk_05FD28) < 0) return -1;          /* 0x06A208 jsr $5fd28.l */
    r->d[0] = set_word(r->d[0], 0xFF82u);                           /* 0x06A20E move.w #$ff82, d0 */
    r->d[1] = set_word(r->d[1], 0x0003u);                           /* 0x06A212 move.w #$3, d1 */
    if (call(m, r, 0x0006A21Cu, Kk_05C6D8) < 0) return -1;          /* 0x06A216 jsr $5c6d8.l */
    if (r->pc == 0x00000A86u) return 0;                             /* start call (D0.w < 0): it never waits, only step calls can */
L_06A21C:
    if (enter(m, r, 0x0006A220u, 0x0006AB72u, Kk_06AB44) < 0) return -1; /* 0x06A21C jsr $6ab72(pc) */
    if (r->pc == 0x00000A86u) return 0;
L_06A220:
    if (spawn(m, r, 0x0006A99Cu, 0x0064u, 0x0006A22Eu) < 0) return -1; /* 0x06A220..0x06A22E move.l #$6a99c, -(a7) ; move.w #$64, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
    if (enter(m, r, 0x0006A234u, 0x0006AB44u, Kk_06AB44) < 0) return -1; /* 0x06A230 jsr $6ab44(pc) */
    if (r->pc == 0x00000A86u) return 0;
L_06A234:
    if (enter(m, r, 0x0006A238u, 0x0006AABCu, Kk_06AABC) < 0) return -1; /* 0x06A234 jsr $6aabc(pc) */
    if (r->pc == 0x00000A86u) return 0;
L_06A238:
    if (spawn(m, r, 0x00064074u, 0x002Bu, 0x0006A246u) < 0) return -1; /* 0x06A238..0x06A246 move.l #$64074, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
L_06A248:
    return yield(m, r, 0x0001u, 0x0006A250u);                       /* 0x06A248..0x06A24C move.w #$1, -(a7) ; jsr $a86.w */
L_06A250:
    r->a[7] += 2u;                                                  /* 0x06A250 addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x67C2u) & 0x20u) != 0u) goto L_06A248;        /* 0x06A252..0x06A258 btst.b #$5, $67c2(a5) ; bne.b $6a248 */
    if (spawn(m, r, 0x0006A3B6u, 0x002Bu, 0x0006A268u) < 0) return -1; /* 0x06A25A..0x06A268 move.l #$6a3b6, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
    if (spawn(m, r, 0x0006A454u, 0x002Bu, 0x0006A278u) < 0) return -1; /* 0x06A26A..0x06A278 move.l #$6a454, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
    r->a[0] = 0x000655F0u;                                          /* 0x06A27A lea.l $655f0.l, a0 */
    r->d[0] = set_word(r->d[0], 0x8001u);                           /* 0x06A280 move.w #$8001, d0 */
    if (call(m, r, 0x0006A28Au, Kk_065640) < 0) return -1;          /* 0x06A284 jsr $65640.l */
    if (spawn(m, r, 0x00064050u, 0x002Bu, 0x0006A298u) < 0) return -1; /* 0x06A28A..0x06A298 move.l #$64050, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
L_06A29A:
    return yield(m, r, 0x0001u, 0x0006A2A2u);                       /* 0x06A29A..0x06A29E move.w #$1, -(a7) ; jsr $a86.w */
L_06A2A2:
    r->a[7] += 2u;                                                  /* 0x06A2A2 addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x67C2u) & 0x20u) != 0u) goto L_06A29A;        /* 0x06A2A4..0x06A2AA btst.b #$5, $67c2(a5) ; bne.b $6a29a */
    wr8(m, a5 + 0x67C2u, (uint8_t)(rd8(m, a5 + 0x67C2u) & ~0x08u)); /* 0x06A2AC bclr.b #$3, $67c2(a5) */
    r->d[0] = set_word(r->d[0], 0xFF83u);                           /* 0x06A2B2 move.w #$ff83, d0 */
    r->d[1] = set_word(r->d[1], 0x0003u);                           /* 0x06A2B6 move.w #$3, d1 */
    if (call(m, r, 0x0006A2C0u, Kk_05C6D8) < 0) return -1;          /* 0x06A2BA jsr $5c6d8.l */
    if (r->pc == 0x00000A86u) return 0;
L_06A2C0:
    if (enter(m, r, 0x0006A2C4u, 0x0006AB44u, Kk_06AB44) < 0) return -1; /* 0x06A2C0 jsr $6ab44(pc) */
    if (r->pc == 0x00000A86u) return 0;
L_06A2C4:
    if (enter(m, r, 0x0006A2C8u, 0x0006AABCu, Kk_06AABC) < 0) return -1; /* 0x06A2C4 jsr $6aabc(pc) */
    if (r->pc == 0x00000A86u) return 0;
L_06A2C8:
    wr8(m, a5 + 0x67C2u, (uint8_t)(rd8(m, a5 + 0x67C2u) | 0x08u));  /* 0x06A2C8 bset.b #$3, $67c2(a5) */
    r->d[3] = set_word(r->d[3], 0x0003u);                           /* 0x06A2CE move.w #$3, d3 */
    r->d[2] = set_word(r->d[2], 0xFF84u);                           /* 0x06A2D2 move.w #$ff84, d2 */
L_06A2D6:
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[2]);                 /* 0x06A2D6 move.w d2, d0 */
    r->d[1] = set_word(r->d[1], 0x0003u);                           /* 0x06A2D8 move.w #$3, d1 */
    if (call(m, r, 0x0006A2E2u, Kk_05C6D8) < 0) return -1;          /* 0x06A2DC jsr $5c6d8.l */
    if (r->pc == 0x00000A86u) return 0;                             /* start call (D0.w < 0): it never waits, only step calls can */
L_06A2E2:
    if (enter(m, r, 0x0006A2E6u, 0x0006AB44u, Kk_06AB44) < 0) return -1; /* 0x06A2E2 jsr $6ab44(pc) */
    if (r->pc == 0x00000A86u) return 0;
L_06A2E6:
    if (enter(m, r, 0x0006A2EAu, 0x0006AABCu, Kk_06AABC) < 0) return -1; /* 0x06A2E6 jsr $6aabc(pc) */
    if (r->pc == 0x00000A86u) return 0;
L_06A2EA:
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + 0x0001u)); /* 0x06A2EA addq.w #$1, d2 */
    if (dbra(&r->d[3])) goto L_06A2D6;                              /* 0x06A2EC dbra d3, $6a2d6 */
    if (spawn(m, r, 0x00064074u, 0x002Bu, 0x0006A2FEu) < 0) return -1; /* 0x06A2F0..0x06A2FE move.l #$64074, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
L_06A300:
    return yield(m, r, 0x0001u, 0x0006A308u);                       /* 0x06A300..0x06A304 move.w #$1, -(a7) ; jsr $a86.w */
L_06A308:
    r->a[7] += 2u;                                                  /* 0x06A308 addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x67C2u) & 0x20u) != 0u) goto L_06A300;        /* 0x06A30A..0x06A310 btst.b #$5, $67c2(a5) ; bne.b $6a300 */
    push_word(m, r, 0x002Bu);                                       /* 0x06A312 move.w #$2b, -(a7) */
    if (call(m, r, 0x0006A31Au, Kk_000B56) < 0) return -1;          /* 0x06A316 jsr $b56.w */
    r->a[7] += 2u;                                                  /* 0x06A31A addq.l #$2, a7 */
    return yield(m, r, 0x0001u, 0x0006A324u);                       /* 0x06A31C..0x06A320 move.w #$1, -(a7) ; jsr $a86.w */
L_06A324:
    r->a[7] += 2u;                                                  /* 0x06A324 addq.l #$2, a7 */
    r->a[0] = 0x000655F0u;                                          /* 0x06A326 lea.l $655f0.l, a0 */
    r->d[0] = set_word(r->d[0], 0x0002u);                           /* 0x06A32C move.w #$2, d0 */
    if (call(m, r, 0x0006A336u, Kk_065640) < 0) return -1;          /* 0x06A330 jsr $65640.l */
    r->d[0] = 0x00000011u;                                          /* 0x06A336 moveq #$11, d0 */
    if (enter(m, r, 0x0006A33Eu, 0x0006570Au, Kk_06570A) < 0) return -1; /* 0x06A338 jsr $6570a.l */
    r->d[0] = 0x00000112u;                                          /* 0x06A33E move.l #$112, d0 */
    if (enter(m, r, 0x0006A34Au, 0x0006570Au, Kk_06570A) < 0) return -1; /* 0x06A344 jsr $6570a.l */
    r->d[0] = 0x00000213u;                                          /* 0x06A34A move.l #$213, d0 */
    if (enter(m, r, 0x0006A356u, 0x0006570Au, Kk_06570A) < 0) return -1; /* 0x06A350 jsr $6570a.l */
    r->d[0] = 0x00000314u;                                          /* 0x06A356 move.l #$314, d0 */
    if (enter(m, r, 0x0006A362u, 0x0006570Au, Kk_06570A) < 0) return -1; /* 0x06A35C jsr $6570a.l */
    r->d[0] = 0x00000415u;                                          /* 0x06A362 move.l #$415, d0 */
    if (enter(m, r, 0x0006A36Eu, 0x0006570Au, Kk_06570A) < 0) return -1; /* 0x06A368 jsr $6570a.l */
    if (spawn(m, r, 0x0006A3F8u, 0x002Bu, 0x0006A37Cu) < 0) return -1; /* 0x06A36E..0x06A37C move.l #$6a3f8, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
    if (spawn(m, r, 0x00064050u, 0x002Bu, 0x0006A38Cu) < 0) return -1; /* 0x06A37E..0x06A38C move.l #$64050, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
L_06A38E:
    return yield(m, r, 0x0001u, 0x0006A396u);                       /* 0x06A38E..0x06A392 move.w #$1, -(a7) ; jsr $a86.w */
L_06A396:
    r->a[7] += 2u;                                                  /* 0x06A396 addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x67C2u) & 0x20u) != 0u) goto L_06A38E;        /* 0x06A398..0x06A39E btst.b #$5, $67c2(a5) ; bne.b $6a38e */
    r->d[0] = set_word(r->d[0], 0xFF88u);                           /* 0x06A3A0 move.w #$ff88, d0 */
    r->d[1] = set_word(r->d[1], 0x0003u);                           /* 0x06A3A4 move.w #$3, d1 */
    if (call(m, r, 0x0006A3AEu, Kk_05C6D8) < 0) return -1;          /* 0x06A3A8 jsr $5c6d8.l */
    if (r->pc == 0x00000A86u) return 0;                             /* start call (D0.w < 0): it never waits, only step calls can */
L_06A3AE:
    if (enter(m, r, 0x0006A3B2u, 0x0006AB44u, Kk_06AB44) < 0) return -1; /* 0x06A3AE jsr $6ab44(pc) */
    if (r->pc == 0x00000A86u) return 0;
L_06A3B2:
    { r->pc = 0x0006AB12u; return Kk_06AB12(m, r); }                /* 0x06A3B2 bra.w $6ab12 */
L_06A3B6:
    r->d[0] = 0x0000000Du;                                          /* 0x06A3B6 moveq #$d, d0 */
    if (enter(m, r, 0x0006A3BEu, 0x0006570Au, Kk_06570A) < 0) return -1; /* 0x06A3B8 jsr $6570a.l */
    r->d[0] = 0x0000010Eu;                                          /* 0x06A3BE move.l #$10e, d0 */
    if (enter(m, r, 0x0006A3CAu, 0x0006570Au, Kk_06570A) < 0) return -1; /* 0x06A3C4 jsr $6570a.l */
L_06A3CA:
    r->d[0] = 0x80000001u;                                          /* 0x06A3CA move.l #$80000001, d0 */
    if (call(m, r, 0x0006A3D6u, Kk_065752) < 0) return -1;          /* 0x06A3D0 jsr $65752.l */
    if ((rd8(m, a5 + 0x67C2u) & 0x08u) == 0u) goto L_06A3EA;        /* 0x06A3D6..0x06A3DC btst.b #$3, $67c2(a5) ; beq.b $6a3ea */
    r->d[0] = 0x80000000u;                                          /* 0x06A3DE move.l #$80000000, d0 */
    if (call(m, r, 0x0006A3EAu, Kk_065752) < 0) return -1;          /* 0x06A3E4 jsr $65752.l */
L_06A3EA:
    return yield(m, r, 0x0001u, 0x0006A3F2u);                       /* 0x06A3EA..0x06A3EE move.w #$1, -(a7) ; jsr $a86.w */
L_06A3F2:
    r->a[7] += 2u; goto L_06A3CA;                                   /* 0x06A3F2 addq.l #$2, a7 ; 0x06A3F4 bra.w $6a3ca */
L_06A3F8:
    r->d[1] = 0x00090000u;                                          /* 0x06A3F8 move.l #$90000, d1 */
    r->d[3] = 0x00000000u;                                          /* 0x06A3FE moveq #$0, d3 */
L_06A400:
    wr32(m, a5 + 0x677Eu, r->d[3]);                                 /* 0x06A400 move.l d3, $677e(a5) */
    r->d[0] = 0x00000000u;                                          /* 0x06A404 moveq #$0, d0 */
    if (call(m, r, 0x0006A40Cu, Kk_065752) < 0) return -1;          /* 0x06A406 jsr $65752.l */
    wr32(m, a5 + 0x677Eu, 0x00000000u);                             /* 0x06A40C move.l #$0, $677e(a5) */
    return yield(m, r, 0x0001u, 0x0006A41Cu);                       /* 0x06A414..0x06A418 move.w #$1, -(a7) ; jsr $a86.w */
L_06A41C:
    r->a[7] += 2u;                                                  /* 0x06A41C addq.l #$2, a7 */
    r->d[3] = r->d[3] - r->d[1];                                    /* 0x06A41E sub.l d1, d3 */
    if ((int32_t)r->d[1] < 0) goto L_06A42C;                        /* 0x06A420..0x06A422 tst.l d1 ; bmi.b $6a42c */
    r->d[1] = r->d[1] - 0x00004000u;                                /* 0x06A424 subi.l #$4000, d1 */
    r->d[2] = 0u;                                                   /* 0x06A42A clr.l d2 */
L_06A42C:
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + 0x0001u)); /* 0x06A42C addq.w #$1, d2 */
    if ((uint16_t)r->d[2] != 0x000Eu) goto L_06A400;                /* 0x06A42E..0x06A432 cmpi.w #$e, d2 ; bne.b $6a400 */
L_06A434:
    wr32(m, a5 + 0x677Eu, r->d[3]);                                 /* 0x06A434 move.l d3, $677e(a5) */
    r->d[0] = 0x00000000u;                                          /* 0x06A438 moveq #$0, d0 */
    if (call(m, r, 0x0006A440u, Kk_065752) < 0) return -1;          /* 0x06A43A jsr $65752.l */
    wr32(m, a5 + 0x677Eu, 0x00000000u);                             /* 0x06A440 move.l #$0, $677e(a5) */
    return yield(m, r, 0x0001u, 0x0006A450u);                       /* 0x06A448..0x06A44C move.w #$1, -(a7) ; jsr $a86.w */
L_06A450:
    r->a[7] += 2u; goto L_06A434;                                   /* 0x06A450 addq.l #$2, a7 ; 0x06A452 bra.b $6a434 */
L_06A454:
    r->d[0] = 0x0000020Fu;                                          /* 0x06A454 move.l #$20f, d0 */
    if (enter(m, r, 0x0006A460u, 0x0006570Au, Kk_06570A) < 0) return -1; /* 0x06A45A jsr $6570a.l */
    r->d[0] = 0x00000310u;                                          /* 0x06A460 move.l #$310, d0 */
    if (enter(m, r, 0x0006A46Cu, 0x0006570Au, Kk_06570A) < 0) return -1; /* 0x06A466 jsr $6570a.l */
L_06A46C:
    r->d[0] = 0x80000002u;                                          /* 0x06A46C move.l #$80000002, d0 */
    if (call(m, r, 0x0006A478u, Kk_065752) < 0) return -1;          /* 0x06A472 jsr $65752.l */
    if ((rd8(m, a5 + 0x67C2u) & 0x08u) != 0u) goto L_06A48C;        /* 0x06A478..0x06A47E btst.b #$3, $67c2(a5) ; bne.b $6a48c */
    r->d[0] = 0x80000003u;                                          /* 0x06A480 move.l #$80000003, d0 */
    if (call(m, r, 0x0006A48Cu, Kk_065752) < 0) return -1;          /* 0x06A486 jsr $65752.l */
L_06A48C:
    return yield(m, r, 0x0001u, 0x0006A494u);                       /* 0x06A48C..0x06A490 move.w #$1, -(a7) ; jsr $a86.w */
L_06A494:
    r->a[7] += 2u; goto L_06A46C;                                   /* 0x06A494 addq.l #$2, a7 ; 0x06A496 bra.w $6a46c */
L_06A49A:
    r->d[0] = set_word(r->d[0], 0x3267u);                           /* 0x06A49A move.w #$3267, d0 */
    if (call(m, r, 0x0006A4A4u, sKk_048196) < 0) return -1;         /* 0x06A49E jsr $48196.l */
    r->d[0] = set_word(r->d[0], 0x0003u);                           /* 0x06A4A4 move.w #$3, d0 */
    if (call(m, r, 0x0006A4AEu, Kk_05FD28) < 0) return -1;          /* 0x06A4A8 jsr $5fd28.l */
    r->d[0] = set_word(r->d[0], 0x41E4u);                           /* 0x06A4AE move.w #$41e4, d0 */
    if (call(m, r, 0x0006A4B8u, Kk_04817C) < 0) return -1;          /* 0x06A4B2 jsr $4817c.l */
    wr32(m, a5 + 0x6A48u, 0u);                                      /* 0x06A4B8 clr.l $6a48(a5) */
    wr32(m, a5 + 0x6A4Cu, 0u);                                      /* 0x06A4BC clr.l $6a4c(a5) */
    wr8(m, a5 + 0x6A62u, 0u);                                       /* 0x06A4C0 clr.b $6a62(a5) */
    wr8(m, a5 + 0x6A51u, 0u);                                       /* 0x06A4C4 clr.b $6a51(a5) */
    wr32(m, a5 + 0x677Eu, 0x00000000u);                             /* 0x06A4C8 move.l #$0, $677e(a5) */
    wr32(m, a5 + 0x6782u, 0x00000000u);                             /* 0x06A4D0 move.l #$0, $6782(a5) */
    r->a[0] = 0x00066F04u;                                          /* 0x06A4D8 lea.l $66f04.l, a0 */
    r->d[0] = 0x03A0001Fu;                                          /* 0x06A4DE move.l #$3a0001f, d0 */
    if (call(m, r, 0x0006A4EAu, Kk_0027FA) < 0) return -1;          /* 0x06A4E4 jsr $27fa.l */
    return yield(m, r, 0x0001u, 0x0006A4F2u);                       /* 0x06A4EA..0x06A4EE move.w #$1, -(a7) ; jsr $a86.w */
L_06A4F2:
    r->a[7] += 2u;                                                  /* 0x06A4F2 addq.l #$2, a7 */
    r->a[0] = 0x00065622u;                                          /* 0x06A4F4 lea.l $65622.l, a0 */
    r->d[0] = set_word(r->d[0], 0x0000u);                           /* 0x06A4FA move.w #$0, d0 */
    if (call(m, r, 0x0006A504u, Kk_065640) < 0) return -1;          /* 0x06A4FE jsr $65640.l */
    if (spawn(m, r, 0x0006A56Cu, 0x002Bu, 0x0006A512u) < 0) return -1; /* 0x06A504..0x06A512 move.l #$6a56c, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
L_06A514:
    return yield(m, r, 0x0001u, 0x0006A51Cu);                       /* 0x06A514..0x06A518 move.w #$1, -(a7) ; jsr $a86.w */
L_06A51C:
    r->a[7] += 2u;                                                  /* 0x06A51C addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x67C2u) & 0x40u) != 0u) goto L_06A514;        /* 0x06A51E..0x06A524 btst.b #$6, $67c2(a5) ; bne.b $6a514 */
    if (rd8(m, a5 + 0x6A50u) != 0x0Bu) goto L_06A534;               /* 0x06A526..0x06A52C cmpi.b #$b, $6a50(a5) ; bne.b $6a534 */
    r->d[0] = set_word(r->d[0], 0xFF8Eu); goto L_06A538;            /* 0x06A52E move.w #$ff8e, d0 ; 0x06A532 bra.b $6a538 */
L_06A534:
    r->d[0] = set_word(r->d[0], 0xFF8Cu);                           /* 0x06A534 move.w #$ff8c, d0 */
L_06A538:
    r->d[1] = set_word(r->d[1], 0x0003u);                           /* 0x06A538 move.w #$3, d1 */
    if (call(m, r, 0x0006A542u, Kk_05C6D8) < 0) return -1;          /* 0x06A53C jsr $5c6d8.l */
    if (r->pc == 0x00000A86u) return 0;                             /* start call (D0.w < 0): it never waits, only step calls can */
L_06A542:
    if (enter(m, r, 0x0006A546u, 0x0006AB44u, Kk_06AB44) < 0) return -1; /* 0x06A542 jsr $6ab44(pc) */
    if (r->pc == 0x00000A86u) return 0;
L_06A546:
    r->d[0] = set_word(r->d[0], 0x003Bu);                           /* 0x06A546 move.w #$3b, d0 */
L_06A54A:
    return yield(m, r, 0x0001u, 0x0006A552u);                       /* 0x06A54A..0x06A54E move.w #$1, -(a7) ; jsr $a86.w */
L_06A552:
    r->a[7] += 2u;                                                  /* 0x06A552 addq.l #$2, a7 */
    if (dbra(&r->d[0])) goto L_06A54A;                              /* 0x06A554 dbra d0, $6a54a */
    wr8(m, a5 + 0x67C2u, (uint8_t)(rd8(m, a5 + 0x67C2u) | 0x04u));  /* 0x06A558 bset.b #$2, $67c2(a5) */
L_06A55E:
    return yield(m, r, 0x0001u, 0x0006A566u);                       /* 0x06A55E..0x06A562 move.w #$1, -(a7) ; jsr $a86.w */
L_06A566:
    r->a[7] += 2u; goto L_06A55E;                                   /* 0x06A566 addq.l #$2, a7 ; 0x06A568 bra.w $6a55e */
L_06A56C:
    r->d[0] = 0x00000016u;                                          /* 0x06A56C moveq #$16, d0 */
    if (enter(m, r, 0x0006A574u, 0x0006570Au, Kk_06570A) < 0) return -1; /* 0x06A56E jsr $6570a.l */
L_06A574:
    return yield(m, r, 0x0001u, 0x0006A57Cu);                       /* 0x06A574..0x06A578 move.w #$1, -(a7) ; jsr $a86.w */
L_06A57C:
    r->a[7] += 2u;                                                  /* 0x06A57C addq.l #$2, a7 */
    r->d[0] = 0x00000000u;                                          /* 0x06A57E moveq #$0, d0 */
    if (call(m, r, 0x0006A586u, Kk_065752) < 0) return -1; else goto L_06A574; /* 0x06A580 jsr $65752.l ; 0x06A586 bra.w $6a574 */
RTS:
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;
    switch (r->pc) {                                                /* back to a caller inside this file */
    case 0x06A01Eu: goto L_06A01E;
    case 0x06A032u: goto L_06A032;
    default: return 0;
    }
}
