/* ROM 0x067012: ending scene script (scenes 1, 8 and 9 of the table 0x066FDE): texts 0x6A to 0x6D, three pictures, then 0x06AB12.
 * Its sprite tasks: 0x0672D8, 0x067336, 0x067360, 0x06737E, 0x0673B6; 0x0673A0 moves sprite script 2/0x5C.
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

int Kk_067012(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x067246u: goto L_067246;
    case 0x067158u: goto L_067158;
    case 0x0670FCu: goto L_0670FC;
    case 0x0670BCu: goto L_0670BC;
    case 0x067012u: goto L_067012;
    case 0x067016u: goto L_067016;
    case 0x067052u: goto L_067052;
    case 0x0670C0u: goto L_0670C0;
    case 0x0670E4u: goto L_0670E4;
    case 0x0670E8u: goto L_0670E8;
    case 0x067100u: goto L_067100;
    case 0x067114u: goto L_067114;
    case 0x06711Au: goto L_06711A;
    case 0x067132u: goto L_067132;
    case 0x0671E6u: goto L_0671E6;
    case 0x0671F4u: goto L_0671F4;
    case 0x0671FCu: goto L_0671FC;
    case 0x067202u: goto L_067202;
    case 0x067220u: goto L_067220;
    case 0x067294u: goto L_067294;
    case 0x0672AAu: goto L_0672AA;
    case 0x0672D2u: goto L_0672D2;
    case 0x0672D8u: goto L_0672D8;
    case 0x0672FAu: goto L_0672FA;
    case 0x067330u: goto L_067330;
    case 0x067336u: goto L_067336;
    case 0x06733Eu: goto L_06733E;
    case 0x067360u: goto L_067360;
    case 0x067378u: goto L_067378;
    case 0x06737Eu: goto L_06737E;
    case 0x06739Au: goto L_06739A;
    case 0x0673A0u: goto L_0673A0;
    case 0x0673B6u: goto L_0673B6;
    case 0x0673CEu: goto L_0673CE;
    default: return -1;
    }

L_067012:
    if (enter(m, r, 0x00067016u, 0x0006AB30u, Kk_06AB12) < 0) return -1; /* 0x067012 jsr $6ab30(pc) */
    if (r->pc == 0x00000A86u) return 0;
L_067016:
    r->d[0] = set_word(r->d[0], 0x2467u);                           /* 0x067016 move.w #$2467, d0 */
    if (call(m, r, 0x00067020u, sKk_048196) < 0) return -1;         /* 0x06701A jsr $48196.l */
    r->d[0] = set_word(r->d[0], 0x51E3u);                           /* 0x067020 move.w #$51e3, d0 */
    if (call(m, r, 0x0006702Au, Kk_04817C) < 0) return -1;          /* 0x067024 jsr $4817c.l */
    wr32(m, a5 + 0x6A48u, 0u);                                      /* 0x06702A clr.l $6a48(a5) */
    wr32(m, a5 + 0x6A4Cu, 0u);                                      /* 0x06702E clr.l $6a4c(a5) */
    wr8(m, a5 + 0x6A62u, 0u);                                       /* 0x067032 clr.b $6a62(a5) */
    wr8(m, a5 + 0x6A51u, 0u);                                       /* 0x067036 clr.b $6a51(a5) */
    wr32(m, a5 + 0x677Eu, 0x00000000u);                             /* 0x06703A move.l #$0, $677e(a5) */
    wr32(m, a5 + 0x6782u, 0x00000000u);                             /* 0x067042 move.l #$0, $6782(a5) */
    return yield(m, r, 0x0001u, 0x00067052u);                       /* 0x06704A..0x06704E move.w #$1, -(a7) ; jsr $a86.w */
L_067052:
    r->a[7] += 2u;                                                  /* 0x067052 addq.l #$2, a7 */
    r->d[0] = set_word(r->d[0], 0x0003u);                           /* 0x067054 move.w #$3, d0 */
    if (call(m, r, 0x0006705Eu, Kk_05FD28) < 0) return -1;          /* 0x067058 jsr $5fd28.l */
    r->d[0] = 0x00000057u;                                          /* 0x06705E moveq #$57, d0 */
    if (call(m, r, 0x00067066u, Kk_05FB48) < 0) return -1;          /* 0x067060 jsr $5fb48.l */
    r->d[0] = 0x00010059u;                                          /* 0x067066 move.l #$10059, d0 */
    if (call(m, r, 0x00067072u, Kk_05FB48) < 0) return -1;          /* 0x06706C jsr $5fb48.l */
    r->d[0] = 0x00020058u;                                          /* 0x067072 move.l #$20058, d0 */
    if (call(m, r, 0x0006707Eu, Kk_05FB48) < 0) return -1;          /* 0x067078 jsr $5fb48.l */
    wr16(m, a5 - 0x7ED4u, 0xFFE0u);                                 /* 0x06707E move.w #$ffe0, -$7ed4(a5) */
    r->a[0] = 0x000654E2u;                                          /* 0x067084 lea.l $654e2.l, a0 */
    r->d[0] = set_word(r->d[0], 0x0000u);                           /* 0x06708A move.w #$0, d0 */
    if (call(m, r, 0x00067094u, Kk_065640) < 0) return -1;          /* 0x06708E jsr $65640.l */
    r->d[0] = set_word(r->d[0], 0x0001u);                           /* 0x067094 move.w #$1, d0 */
    if (call(m, r, 0x0006709Eu, Kk_065640) < 0) return -1;          /* 0x067098 jsr $65640.l */
    if (spawn(m, r, 0x000672D8u, 0x002Bu, 0x000670ACu) < 0) return -1; /* 0x06709E..0x0670AC move.l #$672d8, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
    r->d[0] = set_word(r->d[0], 0xFF6Au);                           /* 0x0670AE move.w #$ff6a, d0 */
    r->d[1] = set_word(r->d[1], 0x0003u);                           /* 0x0670B2 move.w #$3, d1 */
    if (call(m, r, 0x000670BCu, Kk_05C6D8) < 0) return -1;          /* 0x0670B6 jsr $5c6d8.l */
    if (r->pc == 0x00000A86u) return 0;
L_0670BC:
    if (enter(m, r, 0x000670C0u, 0x0006AB72u, Kk_06AB44) < 0) return -1; /* 0x0670BC jsr $6ab72(pc) */
    if (r->pc == 0x00000A86u) return 0;
L_0670C0:
    if (spawn(m, r, 0x0006A964u, 0x0064u, 0x000670CEu) < 0) return -1; /* 0x0670C0..0x0670CE move.l #$6a964, -(a7) ; move.w #$64, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
    if (spawn(m, r, 0x00067336u, 0x002Bu, 0x000670DEu) < 0) return -1; /* 0x0670D0..0x0670DE move.l #$67336, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
    if (enter(m, r, 0x000670E4u, 0x0006AB44u, Kk_06AB44) < 0) return -1; /* 0x0670E0 jsr $6ab44(pc) */
    if (r->pc == 0x00000A86u) return 0;
L_0670E4:
    if (enter(m, r, 0x000670E8u, 0x0006AABCu, Kk_06AABC) < 0) return -1; /* 0x0670E4 jsr $6aabc(pc) */
    if (r->pc == 0x00000A86u) return 0;
L_0670E8:
    wr8(m, a5 + 0x6A62u, (uint8_t)(rd8(m, a5 + 0x6A62u) | 0x02u));  /* 0x0670E8 bset.b #$1, $6a62(a5) */
    r->d[0] = set_word(r->d[0], 0xFF6Bu);                           /* 0x0670EE move.w #$ff6b, d0 */
    r->d[1] = set_word(r->d[1], 0x0003u);                           /* 0x0670F2 move.w #$3, d1 */
    if (call(m, r, 0x000670FCu, Kk_05C6D8) < 0) return -1;          /* 0x0670F6 jsr $5c6d8.l */
    if (r->pc == 0x00000A86u) return 0;
L_0670FC:
    if (enter(m, r, 0x00067100u, 0x0006AB44u, Kk_06AB44) < 0) return -1; /* 0x0670FC jsr $6ab44(pc) */
    if (r->pc == 0x00000A86u) return 0;
L_067100:
    wr8(m, a5 + 0x6A62u, (uint8_t)(rd8(m, a5 + 0x6A62u) & ~0x02u)); /* 0x067100 bclr.b #$1, $6a62(a5) */
    wr8(m, a5 + 0x6A62u, (uint8_t)(rd8(m, a5 + 0x6A62u) | 0x01u));  /* 0x067106 bset.b #$0, $6a62(a5) */
    return yield(m, r, 0x0050u, 0x00067114u);                       /* 0x06710C..0x067110 move.w #$50, -(a7) ; jsr $a86.w */
L_067114:
    r->a[7] += 2u;                                                  /* 0x067114 addq.l #$2, a7 */
    if (enter(m, r, 0x0006711Au, 0x0006AABCu, Kk_06AABC) < 0) return -1; /* 0x067116 jsr $6aabc(pc) */
    if (r->pc == 0x00000A86u) return 0;
L_06711A:
    if (spawn(m, r, 0x00064074u, 0x002Bu, 0x00067128u) < 0) return -1; /* 0x06711A..0x067128 move.l #$64074, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
L_06712A:
    return yield(m, r, 0x0001u, 0x00067132u);                       /* 0x06712A..0x06712E move.w #$1, -(a7) ; jsr $a86.w */
L_067132:
    r->a[7] += 2u;                                                  /* 0x067132 addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x67C2u) & 0x20u) != 0u) goto L_06712A;        /* 0x067134..0x06713A btst.b #$5, $67c2(a5) ; bne.b $6712a */
    push_word(m, r, 0x002Bu);                                       /* 0x06713C move.w #$2b, -(a7) */
    if (call(m, r, 0x00067144u, Kk_000B56) < 0) return -1;          /* 0x067140 jsr $b56.w */
    r->a[7] += 2u;                                                  /* 0x067144 addq.l #$2, a7 */
    wr8(m, a5 + 0x6A51u, (uint8_t)(rd8(m, a5 + 0x6A51u) + 0x01u));  /* 0x067146 addq.b #$1, $6a51(a5) */
    r->d[0] = set_word(r->d[0], 0xFF6Cu);                           /* 0x06714A move.w #$ff6c, d0 */
    r->d[1] = set_word(r->d[1], 0x0003u);                           /* 0x06714E move.w #$3, d1 */
    if (call(m, r, 0x00067158u, Kk_05C6D8) < 0) return -1;          /* 0x067152 jsr $5c6d8.l */
    if (r->pc == 0x00000A86u) return 0;                             /* start call (D0.w < 0): it never waits, only step calls can */
L_067158:
    r->a[0] = 0x000654E2u;                                          /* 0x067158 lea.l $654e2.l, a0 */
    r->d[0] = set_word(r->d[0], 0x8002u);                           /* 0x06715E move.w #$8002, d0 */
    if (call(m, r, 0x00067168u, Kk_065640) < 0) return -1;          /* 0x067162 jsr $65640.l */
    r->d[0] = set_word(r->d[0], 0x8003u);                           /* 0x067168 move.w #$8003, d0 */
    if (call(m, r, 0x00067172u, Kk_065640) < 0) return -1;          /* 0x06716C jsr $65640.l */
    r->d[0] = 0x0000005Au;                                          /* 0x067172 moveq #$5a, d0 */
    r->d[1] = set_byte(r->d[1], 0xFFu);                             /* 0x067174 move.b #$ff, d1 */
    if (call(m, r, 0x0006717Eu, Kk_05FB48) < 0) return -1;          /* 0x067178 jsr $5fb48.l */
    r->d[0] = 0x0001005Bu;                                          /* 0x06717E move.l #$1005b, d0 */
    r->d[1] = set_byte(r->d[1], 0xFFu);                             /* 0x067184 move.b #$ff, d1 */
    if (call(m, r, 0x0006718Eu, Kk_05FB48) < 0) return -1;          /* 0x067188 jsr $5fb48.l */
    r->d[0] = 0x0002005Cu;                                          /* 0x06718E move.l #$2005c, d0 */
    r->d[1] = set_byte(r->d[1], 0xFFu);                             /* 0x067194 move.b #$ff, d1 */
    if (call(m, r, 0x0006719Eu, Kk_05FB48) < 0) return -1;          /* 0x067198 jsr $5fb48.l */
    if (spawn(m, r, 0x00064050u, 0x002Bu, 0x000671ACu) < 0) return -1; /* 0x06719E..0x0671AC move.l #$64050, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
    if (spawn(m, r, 0x00067500u, 0x002Bu, 0x000671BCu) < 0) return -1; /* 0x0671AE..0x0671BC move.l #$67500, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
    if (spawn(m, r, 0x00067360u, 0x002Bu, 0x000671CCu) < 0) return -1; /* 0x0671BE..0x0671CC move.l #$67360, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
    if (spawn(m, r, 0x0006737Eu, 0x002Bu, 0x000671DCu) < 0) return -1; /* 0x0671CE..0x0671DC move.l #$6737e, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
L_0671DE:
    return yield(m, r, 0x0001u, 0x000671E6u);                       /* 0x0671DE..0x0671E2 move.w #$1, -(a7) ; jsr $a86.w */
L_0671E6:
    r->a[7] += 2u;                                                  /* 0x0671E6 addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x67C2u) & 0x20u) != 0u) goto L_0671DE;        /* 0x0671E8..0x0671EE btst.b #$5, $67c2(a5) ; bne.b $671de */
    if (enter(m, r, 0x000671F4u, 0x0006AB44u, Kk_06AB44) < 0) return -1; /* 0x0671F0 jsr $6ab44(pc) */
    if (r->pc == 0x00000A86u) return 0;
L_0671F4:
    return yield(m, r, 0x0048u, 0x000671FCu);                       /* 0x0671F4..0x0671F8 move.w #$48, -(a7) ; jsr $a86.w */
L_0671FC:
    r->a[7] += 2u;                                                  /* 0x0671FC addq.l #$2, a7 */
    if (enter(m, r, 0x00067202u, 0x0006AABCu, Kk_06AABC) < 0) return -1; /* 0x0671FE jsr $6aabc(pc) */
    if (r->pc == 0x00000A86u) return 0;
L_067202:
    wr8(m, a5 + 0x67C2u, (uint8_t)(rd8(m, a5 + 0x67C2u) | 0x40u));  /* 0x067202 bset.b #$6, $67c2(a5) */
    if (spawn(m, r, 0x0006A74Eu, 0x0064u, 0x00067216u) < 0) return -1; /* 0x067208..0x067216 move.l #$6a74e, -(a7) ; move.w #$64, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
L_067218:
    return yield(m, r, 0x0001u, 0x00067220u);                       /* 0x067218..0x06721C move.w #$1, -(a7) ; jsr $a86.w */
L_067220:
    r->a[7] += 2u;                                                  /* 0x067220 addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x67C2u) & 0x20u) != 0u) goto L_067218;        /* 0x067222..0x067228 btst.b #$5, $67c2(a5) ; bne.b $67218 */
    push_word(m, r, 0x002Bu);                                       /* 0x06722A move.w #$2b, -(a7) */
    if (call(m, r, 0x00067232u, Kk_000B56) < 0) return -1;          /* 0x06722E jsr $b56.w */
    r->a[7] += 2u;                                                  /* 0x067232 addq.l #$2, a7 */
    wr8(m, a5 + 0x6A51u, (uint8_t)(rd8(m, a5 + 0x6A51u) + 0x01u));  /* 0x067234 addq.b #$1, $6a51(a5) */
    r->d[0] = set_word(r->d[0], 0xFF6Du);                           /* 0x067238 move.w #$ff6d, d0 */
    r->d[1] = set_word(r->d[1], 0x0003u);                           /* 0x06723C move.w #$3, d1 */
    if (call(m, r, 0x00067246u, Kk_05C6D8) < 0) return -1;          /* 0x067240 jsr $5c6d8.l */
    if (r->pc == 0x00000A86u) return 0;
L_067246:
    r->a[0] = 0x000654E2u;                                          /* 0x067246 lea.l $654e2.l, a0 */
    r->d[0] = set_word(r->d[0], 0x8004u);                           /* 0x06724C move.w #$8004, d0 */
    if (call(m, r, 0x00067256u, Kk_065640) < 0) return -1;          /* 0x067250 jsr $65640.l */
    r->d[0] = set_word(r->d[0], 0x0005u);                           /* 0x067256 move.w #$5, d0 */
    if (call(m, r, 0x00067260u, Kk_065640) < 0) return -1;          /* 0x06725A jsr $65640.l */
    r->d[0] = 0x0000005Du;                                          /* 0x067260 moveq #$5d, d0 */
    r->d[1] = set_byte(r->d[1], 0xFFu);                             /* 0x067262 move.b #$ff, d1 */
    if (call(m, r, 0x0006726Cu, Kk_05FB48) < 0) return -1;          /* 0x067266 jsr $5fb48.l */
    r->d[0] = 0x0001005Eu;                                          /* 0x06726C move.l #$1005e, d0 */
    r->d[1] = set_byte(r->d[1], 0xFFu);                             /* 0x067272 move.b #$ff, d1 */
    if (call(m, r, 0x0006727Cu, Kk_05FB48) < 0) return -1;          /* 0x067276 jsr $5fb48.l */
    if (spawn(m, r, 0x0006A776u, 0x0064u, 0x0006728Au) < 0) return -1; /* 0x06727C..0x06728A move.l #$6a776, -(a7) ; move.w #$64, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
L_06728C:
    return yield(m, r, 0x0001u, 0x00067294u);                       /* 0x06728C..0x067290 move.w #$1, -(a7) ; jsr $a86.w */
L_067294:
    r->a[7] += 2u;                                                  /* 0x067294 addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x67C2u) & 0x20u) != 0u) goto L_06728C;        /* 0x067296..0x06729C btst.b #$5, $67c2(a5) ; bne.w $6728c */
    wr8(m, a5 + 0x67C2u, (uint8_t)(rd8(m, a5 + 0x67C2u) & ~0x40u)); /* 0x0672A0 bclr.b #$6, $67c2(a5) */
    if (enter(m, r, 0x000672AAu, 0x0006AB44u, Kk_06AB44) < 0) return -1; /* 0x0672A6 jsr $6ab44(pc) */
    if (r->pc == 0x00000A86u) return 0;
L_0672AA:
    if (spawn(m, r, 0x000673E4u, 0x002Bu, 0x000672B8u) < 0) return -1; /* 0x0672AA..0x0672B8 move.l #$673e4, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
    if (spawn(m, r, 0x000673B6u, 0x002Bu, 0x000672C8u) < 0) return -1; /* 0x0672BA..0x0672C8 move.l #$673b6, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
    return yield(m, r, 0x0040u, 0x000672D2u);                       /* 0x0672CA..0x0672CE move.w #$40, -(a7) ; jsr $a86.w */
L_0672D2:
    r->a[7] += 2u; { r->pc = 0x0006AB12u; return Kk_06AB12(m, r); } /* 0x0672D2 addq.l #$2, a7 ; 0x0672D4 bra.w $6ab12 */
L_0672D8:
    wr16(m, a5 + 0x677Eu, rd16(m, a5 + 0x6A48u));                   /* 0x0672D8 move.w $6a48(a5), $677e(a5) */
    r->d[0] = 0x00000057u;                                          /* 0x0672DE moveq #$57, d0 */
    r->d[4] = 0x00000000u;                                          /* 0x0672E0 moveq #$0, d4 */
    r->d[1] = set_byte(r->d[1], 0xFFu);                             /* 0x0672E2 move.b #$ff, d1 */
    if (call(m, r, 0x000672ECu, Kk_05FB8A) < 0) return -1;          /* 0x0672E6 jsr $5fb8a.l */
    wr16(m, a5 + 0x677Eu, 0x0000u);                                 /* 0x0672EC move.w #$0, $677e(a5) */
    return yield(m, r, 0x0001u, 0x000672FAu);                       /* 0x0672F2..0x0672F6 move.w #$1, -(a7) ; jsr $a86.w */
L_0672FA:
    r->a[7] += 2u;                                                  /* 0x0672FA addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x6A62u) & 0x01u) == 0u) goto L_0672D8;        /* 0x0672FC..0x067304 btst.b #$0, $6a62(a5) ; bne.b $67308 ; bra.w $672d8 */
L_067308:
    wr16(m, a5 + 0x677Eu, rd16(m, a5 + 0x6A48u));                   /* 0x067308 move.w $6a48(a5), $677e(a5) */
    r->d[0] = 0x00010059u;                                          /* 0x06730E move.l #$10059, d0 */
    r->d[1] = set_byte(r->d[1], 0x04u);                             /* 0x067314 move.b #$4, d1 */
    r->d[4] = set_word(r->d[4], 0x0004u);                           /* 0x067318 move.w #$4, d4 */
    if (call(m, r, 0x00067322u, Kk_05FB8A) < 0) return -1;          /* 0x06731C jsr $5fb8a.l */
    wr16(m, a5 + 0x677Eu, 0x0000u);                                 /* 0x067322 move.w #$0, $677e(a5) */
    return yield(m, r, 0x0001u, 0x00067330u);                       /* 0x067328..0x06732C move.w #$1, -(a7) ; jsr $a86.w */
L_067330:
    r->a[7] += 2u; goto L_067308;                                   /* 0x067330 addq.l #$2, a7 ; 0x067332 bra.w $67308 */
L_067336:
    return yield(m, r, 0x0001u, 0x0006733Eu);                       /* 0x067336..0x06733A move.w #$1, -(a7) ; jsr $a86.w */
L_06733E:
    r->a[7] += 2u;                                                  /* 0x06733E addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x6A62u) & 0x02u) == 0u) goto L_067336;        /* 0x067340..0x067346 btst.b #$1, $6a62(a5) ; beq.b $67336 */
    r->d[0] = 0x00020058u;                                          /* 0x067348 move.l #$20058, d0 */
    r->d[1] = set_byte(r->d[1], 0xFFu);                             /* 0x06734E move.b #$ff, d1 */
    r->d[4] = set_word(r->d[4], 0x0004u);                           /* 0x067352 move.w #$4, d4 */
    if (call(m, r, 0x0006735Cu, Kk_05FB8A) < 0) return -1; else goto L_067336; /* 0x067356 jsr $5fb8a.l ; 0x06735C bra.w $67336 */
L_067360:
    r->d[0] = 0x0000005Au;                                          /* 0x067360 moveq #$5a, d0 */
    r->d[1] = set_byte(r->d[1], 0xFFu);                             /* 0x067362 move.b #$ff, d1 */
    r->d[4] = set_word(r->d[4], 0x0004u);                           /* 0x067366 move.w #$4, d4 */
    if (call(m, r, 0x00067370u, Kk_05FB8A) < 0) return -1;          /* 0x06736A jsr $5fb8a.l */
    return yield(m, r, 0x0001u, 0x00067378u);                       /* 0x067370..0x067374 move.w #$1, -(a7) ; jsr $a86.w */
L_067378:
    r->a[7] += 2u; goto L_067360;                                   /* 0x067378 addq.l #$2, a7 ; 0x06737A bra.w $67360 */
L_06737E:
    r->d[0] = 0x0001005Bu;                                          /* 0x06737E move.l #$1005b, d0 */
    r->d[1] = set_byte(r->d[1], 0xFFu);                             /* 0x067384 move.b #$ff, d1 */
    r->d[4] = set_word(r->d[4], 0x0004u);                           /* 0x067388 move.w #$4, d4 */
    if (call(m, r, 0x00067392u, Kk_05FB8A) < 0) return -1;          /* 0x06738C jsr $5fb8a.l */
    return yield(m, r, 0x0001u, 0x0006739Au);                       /* 0x067392..0x067396 move.w #$1, -(a7) ; jsr $a86.w */
L_06739A:
    r->a[7] += 2u; goto L_06737E;                                   /* 0x06739A addq.l #$2, a7 ; 0x06739C bra.w $6737e */
L_0673A0:
    r->d[0] = 0x0002005Cu;                                          /* 0x0673A0 move.l #$2005c, d0 */
    r->d[4] = set_word(r->d[4], 0x0005u);                           /* 0x0673A6 move.w #$5, d4 */
    r->d[1] = set_byte(r->d[1], 0xFFu);                             /* 0x0673AA move.b #$ff, d1 */
    if (call(m, r, 0x000673B4u, Kk_05FB8A) < 0) return -1;          /* 0x0673AE jsr $5fb8a.l */
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u; return 0;              /* 0x0673B4 rts */
L_0673B6:
    r->d[0] = 0x0000005Du;                                          /* 0x0673B6 moveq #$5d, d0 */
    r->d[4] = set_word(r->d[4], 0x0005u);                           /* 0x0673B8 move.w #$5, d4 */
    r->d[1] = set_byte(r->d[1], 0x00u);                             /* 0x0673BC move.b #$0, d1 */
    if (call(m, r, 0x000673C6u, Kk_05FB8A) < 0) return -1;          /* 0x0673C0 jsr $5fb8a.l */
    return yield(m, r, 0x0001u, 0x000673CEu);                       /* 0x0673C6..0x0673CA move.w #$1, -(a7) ; jsr $a86.w */
L_0673CE:
    r->a[7] += 2u; goto L_0673B6;                                   /* 0x0673CE addq.l #$2, a7 ; 0x0673D0 bra.w $673b6 */
}
