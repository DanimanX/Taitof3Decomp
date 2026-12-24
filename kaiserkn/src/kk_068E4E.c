/* ROM 0x068E4E: task: lightning (two palettes at random intervals) until bit 7 of A5+0x67C2.
 * ROM 0x068EA8: ending scene script (scene 10 of the table 0x066FDE), texts 0x89 to 0x8B. Its tasks: 0x069196, 0x0691F6, 0x06920C, 0x06925A,
 * 0x06940A. ROM 0x06937C: hop: rise and fall, drawing with the routine A0. ROM 0x0693D0..0x0693F8, 0x069452: move one sprite script.
 * They share the counters A5+0x6A48/0x6A4C, the drawing offsets A5+0x677E/0x6782 and the flags A5+0x67C2 and A5+0x6A62. */
#include "kk_auto.h"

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

/* ROM 0x0024FE: clear the tile page at 0x611000 and its line table at 0x62A200. */
static int sKk_0024FE(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00611000u;                                          /* 0x0024FE lea.l $611000.l, a0 */
    r->d[1] = 0x00001000u;                                          /* 0x002504 move.l #$1000, d1 */
    push_long(m, r, 0x00002510u);                                   /* 0x00250A jsr $1fc4.l */
    if (Kk_001FC4(m, r) < 0) return -1;
    r->a[0] = 0x0062A200u;                                          /* 0x002510 lea.l $62a200.l, a0 */
    r->d[1] = 0x00000200u;                                          /* 0x002516 move.l #$200, d1 */
    r->d[0] = set_word(r->d[0], 0x003Fu);                           /* 0x00251C move.w #$3f, d0 */
    return Kk_001FC6(m, r);                                         /* 0x002520 jmp $1fc6.l */
}

/* ROM 0x001FF4: advance the PRNG word at A5-0x1E40 twice (high and low words of D0) */
static int sKk_001FF4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w;

    push_long(m, r, 0x00001FF8u);                                   /* 0x001FF4 jsr $1ffa(pc) */
    d0w = rd16(m, a5 - 0x1E40u);                                    /* 0x001FFA move.w -$1e40(a5), d0 */
    d0w ^= 0x9630u;                                                 /* 0x001FFE eori.w #$9630, d0 */
    d0w = (uint16_t)(d0w - 0x6553u);                                /* 0x002002 subi.w #$6553, d0 */
    d0w = (uint16_t)((d0w << 2) | (d0w >> 14));                     /* 0x002006 rol.w #$2, d0 */
    wr16(m, a5 - 0x1E40u, d0w);                                     /* 0x002008 move.w d0, -$1e40(a5) */
    r->a[7] += 4u;                                                  /* 0x00200C rts */
    r->d[0] = set_word(r->d[0], d0w);
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                    /* 0x001FF8 swap d0 */
    d0w = rd16(m, a5 - 0x1E40u);                                    /* 0x001FFA move.w -$1e40(a5), d0 */
    d0w ^= 0x9630u;                                                 /* 0x001FFE eori.w #$9630, d0 */
    d0w = (uint16_t)(d0w - 0x6553u);                                /* 0x002002 subi.w #$6553, d0 */
    d0w = (uint16_t)((d0w << 2) | (d0w >> 14));                     /* 0x002006 rol.w #$2, d0 */
    wr16(m, a5 - 0x1E40u, d0w);                                     /* 0x002008 move.w d0, -$1e40(a5) */
    r->d[0] = set_word(r->d[0], d0w);
    r->a[7] += 4u;                                                  /* 0x00200C rts */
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

int Kk_068E4E(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x069204u: goto L_069204;
    case 0x069078u: goto L_069078;
    case 0x068F5Cu: goto L_068F5C;
    case 0x06926Eu: goto L_06926E;
    case 0x06929Cu: goto L_06929C;
    case 0x06917Au: goto L_06917A;
    case 0x06914Cu: goto L_06914C;
    case 0x068E4Eu: goto L_068E4E;
    case 0x068E64u: goto L_068E64;
    case 0x068E8Cu: goto L_068E8C;
    case 0x068EA8u: goto L_068EA8;
    case 0x068EEEu: goto L_068EEE;
    case 0x068F4Eu: goto L_068F4E;
    case 0x068F60u: goto L_068F60;
    case 0x068F6Au: goto L_068F6A;
    case 0x068F74u: goto L_068F74;
    case 0x068F8Cu: goto L_068F8C;
    case 0x06905Eu: goto L_06905E;
    case 0x06907Cu: goto L_06907C;
    case 0x069080u: goto L_069080;
    case 0x0690A8u: goto L_0690A8;
    case 0x0690C4u: goto L_0690C4;
    case 0x069154u: goto L_069154;
    case 0x06916Au: goto L_06916A;
    case 0x06918Cu: goto L_06918C;
    case 0x069196u: goto L_069196;
    case 0x0691ACu: goto L_0691AC;
    case 0x0691C6u: goto L_0691C6;
    case 0x0691F0u: goto L_0691F0;
    case 0x0691F6u: goto L_0691F6;
    case 0x069208u: goto L_069208;
    case 0x06920Cu: goto L_06920C;
    case 0x06921Eu: goto L_06921E;
    case 0x06923Au: goto L_06923A;
    case 0x069254u: goto L_069254;
    case 0x06925Au: goto L_06925A;
    case 0x06928Eu: goto L_06928E;
    case 0x0692BCu: goto L_0692BC;
    case 0x0692E6u: goto L_0692E6;
    case 0x069346u: goto L_069346;
    case 0x069376u: goto L_069376;
    case 0x06937Cu: goto L_06937C;
    case 0x0693A0u: goto L_0693A0;
    case 0x0693C4u: goto L_0693C4;
    case 0x0693D0u: goto L_0693D0;
    case 0x0693D4u: goto L_0693D4;
    case 0x0693E2u: goto L_0693E2;
    case 0x0693F4u: goto L_0693F4;
    case 0x0693F8u: goto L_0693F8;
    case 0x06940Au: goto L_06940A;
    case 0x06944Cu: goto L_06944C;
    case 0x069452u: goto L_069452;
    default: return -1;
    }

L_068E4E:
    if (call(m, r, 0x00068E54u, sKk_001FF4) < 0) return -1;         /* 0x068E4E jsr $1ff4.l */
    if ((uint16_t)r->d[0] == 0u) goto L_068E4E;                     /* 0x068E54 beq.b $68e4e */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x0003u)); /* 0x068E56 andi.w #$3, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] << 3)); /* 0x068E5A lsl.w #$3, d0 */
L_068E5C:
    return yield(m, r, 0x0001u, 0x00068E64u);                       /* 0x068E5C..0x068E60 move.w #$1, -(a7) ; jsr $a86.w */
L_068E64:
    r->a[7] += 2u;                                                  /* 0x068E64 addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x67C2u) & 0x80u) != 0u) goto L_068EA4;        /* 0x068E66..0x068E6C btst.b #$7, $67c2(a5) ; bne.b $68ea4 */
    if (dbra(&r->d[0])) goto L_068E5C;                              /* 0x068E6E dbra d0, $68e5c */
    r->a[0] = 0x00066EC4u;                                          /* 0x068E72 lea.l $66ec4.l, a0 */
    r->d[0] = 0x03A0001Fu;                                          /* 0x068E78 move.l #$3a0001f, d0 */
    if (call(m, r, 0x00068E84u, Kk_0027FA) < 0) return -1;          /* 0x068E7E jsr $27fa.l */
    return yield(m, r, 0x0004u, 0x00068E8Cu);                       /* 0x068E84..0x068E88 move.w #$4, -(a7) ; jsr $a86.w */
L_068E8C:
    r->a[7] += 2u;                                                  /* 0x068E8C addq.l #$2, a7 */
    r->a[0] = 0x000669D8u;                                          /* 0x068E8E lea.l $669d8.l, a0 */
    r->d[0] = 0x03A0001Fu;                                          /* 0x068E94 move.l #$3a0001f, d0 */
    if (call(m, r, 0x00068EA0u, Kk_0027FA) < 0) return -1; else goto L_068E4E; /* 0x068E9A jsr $27fa.l ; 0x068EA0 bra.w $68e4e */
L_068EA4:
    return call(m, r, 0x00068EA8u, sKk_000CFE);                     /* 0x068EA4 jsr $cfe.w */
L_068EA8:
    r->d[0] = set_word(r->d[0], 0x2467u);                           /* 0x068EA8 move.w #$2467, d0 */
    if (call(m, r, 0x00068EB2u, sKk_048196) < 0) return -1;         /* 0x068EAC jsr $48196.l */
    r->d[0] = set_word(r->d[0], 0x31EFu);                           /* 0x068EB2 move.w #$31ef, d0 */
    if (call(m, r, 0x00068EBCu, Kk_04817C) < 0) return -1;          /* 0x068EB6 jsr $4817c.l */
    wr32(m, a5 + 0x6A48u, 0u);                                      /* 0x068EBC clr.l $6a48(a5) */
    wr32(m, a5 + 0x6A4Cu, 0u);                                      /* 0x068EC0 clr.l $6a4c(a5) */
    wr8(m, a5 + 0x6A62u, 0u);                                       /* 0x068EC4 clr.b $6a62(a5) */
    wr8(m, a5 + 0x6A51u, 0u);                                       /* 0x068EC8 clr.b $6a51(a5) */
    wr32(m, a5 + 0x677Eu, 0x00000000u);                             /* 0x068ECC move.l #$0, $677e(a5) */
    wr32(m, a5 + 0x6782u, 0x00000000u);                             /* 0x068ED4 move.l #$0, $6782(a5) */
    r->d[0] = set_word(r->d[0], 0x0003u);                           /* 0x068EDC move.w #$3, d0 */
    if (call(m, r, 0x00068EE6u, Kk_05FD28) < 0) return -1;          /* 0x068EE0 jsr $5fd28.l */
    return yield(m, r, 0x0001u, 0x00068EEEu);                       /* 0x068EE6..0x068EEA move.w #$1, -(a7) ; jsr $a86.w */
L_068EEE:
    r->a[7] += 2u;                                                  /* 0x068EEE addq.l #$2, a7 */
    r->a[0] = 0x000655D2u;                                          /* 0x068EF0 lea.l $655d2.l, a0 */
    r->d[0] = set_word(r->d[0], 0x8000u);                           /* 0x068EF6 move.w #$8000, d0 */
    if (call(m, r, 0x00068F00u, Kk_065640) < 0) return -1;          /* 0x068EFA jsr $65640.l */
    r->d[0] = set_word(r->d[0], 0x8002u);                           /* 0x068F00 move.w #$8002, d0 */
    if (call(m, r, 0x00068F0Au, Kk_065640) < 0) return -1;          /* 0x068F04 jsr $65640.l */
    r->d[0] = 0x00000092u;                                          /* 0x068F0A move.l #$92, d0 */
    if (call(m, r, 0x00068F16u, Kk_05FB48) < 0) return -1;          /* 0x068F10 jsr $5fb48.l */
    r->d[0] = 0x00010093u;                                          /* 0x068F16 move.l #$10093, d0 */
    if (call(m, r, 0x00068F22u, Kk_05FB48) < 0) return -1;          /* 0x068F1C jsr $5fb48.l */
    r->d[0] = 0x00020094u;                                          /* 0x068F22 move.l #$20094, d0 */
    if (call(m, r, 0x00068F2Eu, Kk_05FB48) < 0) return -1;          /* 0x068F28 jsr $5fb48.l */
    r->d[0] = 0x0003009Cu;                                          /* 0x068F2E move.l #$3009c, d0 */
    if (call(m, r, 0x00068F3Au, Kk_05FB48) < 0) return -1;          /* 0x068F34 jsr $5fb48.l */
    if (spawn(m, r, 0x0006920Cu, 0x002Bu, 0x00068F48u) < 0) return -1; /* 0x068F3A..0x068F48 move.l #$6920c, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
    if (enter(m, r, 0x00068F4Eu, 0x0006AB30u, Kk_06AB12) < 0) return -1; /* 0x068F4A jsr $6ab30(pc) */
    if (r->pc == 0x00000A86u) return 0;
L_068F4E:
    r->d[0] = set_word(r->d[0], 0xFF89u);                           /* 0x068F4E move.w #$ff89, d0 */
    r->d[1] = set_word(r->d[1], 0x0003u);                           /* 0x068F52 move.w #$3, d1 */
    if (call(m, r, 0x00068F5Cu, Kk_05C6D8) < 0) return -1;          /* 0x068F56 jsr $5c6d8.l */
    if (r->pc == 0x00000A86u) return 0;
L_068F5C:
    if (enter(m, r, 0x00068F60u, 0x0006AB72u, Kk_06AB44) < 0) return -1; /* 0x068F5C jsr $6ab72(pc) */
    if (r->pc == 0x00000A86u) return 0;
L_068F60:
    wr8(m, a5 + 0x6A62u, (uint8_t)(rd8(m, a5 + 0x6A62u) | 0x01u));  /* 0x068F60 bset.b #$0, $6a62(a5) */
    if (enter(m, r, 0x00068F6Au, 0x0006AB44u, Kk_06AB44) < 0) return -1; /* 0x068F66 jsr $6ab44(pc) */
    if (r->pc == 0x00000A86u) return 0;
L_068F6A:
    wr8(m, a5 + 0x6A62u, (uint8_t)(rd8(m, a5 + 0x6A62u) & ~0x01u)); /* 0x068F6A bclr.b #$0, $6a62(a5) */
    if (enter(m, r, 0x00068F74u, 0x0006AABCu, Kk_06AABC) < 0) return -1; /* 0x068F70 jsr $6aabc(pc) */
    if (r->pc == 0x00000A86u) return 0;
L_068F74:
    if (spawn(m, r, 0x00064074u, 0x002Bu, 0x00068F82u) < 0) return -1; /* 0x068F74..0x068F82 move.l #$64074, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
L_068F84:
    return yield(m, r, 0x0001u, 0x00068F8Cu);                       /* 0x068F84..0x068F88 move.w #$1, -(a7) ; jsr $a86.w */
L_068F8C:
    r->a[7] += 2u;                                                  /* 0x068F8C addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x67C2u) & 0x20u) != 0u) goto L_068F84;        /* 0x068F8E..0x068F94 btst.b #$5, $67c2(a5) ; bne.b $68f84 */
    push_word(m, r, 0x002Bu);                                       /* 0x068F96 move.w #$2b, -(a7) */
    if (call(m, r, 0x00068F9Eu, Kk_000B56) < 0) return -1;          /* 0x068F9A jsr $b56.w */
    r->a[7] += 2u;                                                  /* 0x068F9E addq.l #$2, a7 */
    wr8(m, a5 + 0x6A51u, (uint8_t)(rd8(m, a5 + 0x6A51u) + 0x01u));  /* 0x068FA0 addq.b #$1, $6a51(a5) */
    r->d[0] = 0x00000095u;                                          /* 0x068FA4 move.l #$95, d0 */
    if (call(m, r, 0x00068FB0u, Kk_05FB48) < 0) return -1;          /* 0x068FAA jsr $5fb48.l */
    r->d[0] = 0x00010096u;                                          /* 0x068FB0 move.l #$10096, d0 */
    if (call(m, r, 0x00068FBCu, Kk_05FB48) < 0) return -1;          /* 0x068FB6 jsr $5fb48.l */
    r->d[0] = 0x00020097u;                                          /* 0x068FBC move.l #$20097, d0 */
    if (call(m, r, 0x00068FC8u, Kk_05FB48) < 0) return -1;          /* 0x068FC2 jsr $5fb48.l */
    r->d[0] = 0x00030098u;                                          /* 0x068FC8 move.l #$30098, d0 */
    if (call(m, r, 0x00068FD4u, Kk_05FB48) < 0) return -1;          /* 0x068FCE jsr $5fb48.l */
    r->d[0] = 0x00040099u;                                          /* 0x068FD4 move.l #$40099, d0 */
    if (call(m, r, 0x00068FE0u, Kk_05FB48) < 0) return -1;          /* 0x068FDA jsr $5fb48.l */
    r->d[0] = 0x0005009Au;                                          /* 0x068FE0 move.l #$5009a, d0 */
    if (call(m, r, 0x00068FECu, Kk_05FB48) < 0) return -1;          /* 0x068FE6 jsr $5fb48.l */
    r->d[0] = 0x0006009Eu;                                          /* 0x068FEC move.l #$6009e, d0 */
    if (call(m, r, 0x00068FF8u, Kk_05FB48) < 0) return -1;          /* 0x068FF2 jsr $5fb48.l */
    r->d[0] = 0x0007009Fu;                                          /* 0x068FF8 move.l #$7009f, d0 */
    if (call(m, r, 0x00069004u, Kk_05FB48) < 0) return -1;          /* 0x068FFE jsr $5fb48.l */
    r->a[0] = 0x000655D2u;                                          /* 0x069004 lea.l $655d2.l, a0 */
    r->d[0] = set_word(r->d[0], 0x0001u);                           /* 0x06900A move.w #$1, d0 */
    if (call(m, r, 0x00069014u, Kk_065640) < 0) return -1;          /* 0x06900E jsr $65640.l */
    if (call(m, r, 0x0006901Au, sKk_0024FE) < 0) return -1;         /* 0x069014 jsr $24fe.l */
    r->d[0] = 0xFF110001u;                                          /* 0x06901A move.l #$ff110001, d0 */
    if (call(m, r, 0x00069026u, Kk_05DE70) < 0) return -1;          /* 0x069020 jsr $5de70.l */
    if (spawn(m, r, 0x0006925Au, 0x002Bu, 0x00069034u) < 0) return -1; /* 0x069026..0x069034 move.l #$6925a, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
    if (spawn(m, r, 0x00064050u, 0x002Bu, 0x00069044u) < 0) return -1; /* 0x069036..0x069044 move.l #$64050, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
    if (spawn(m, r, 0x0006940Au, 0x002Bu, 0x00069054u) < 0) return -1; /* 0x069046..0x069054 move.l #$6940a, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
L_069056:
    return yield(m, r, 0x0001u, 0x0006905Eu);                       /* 0x069056..0x06905A move.w #$1, -(a7) ; jsr $a86.w */
L_06905E:
    r->a[7] += 2u;                                                  /* 0x06905E addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x67C2u) & 0x20u) != 0u) goto L_069056;        /* 0x069060..0x069066 btst.b #$5, $67c2(a5) ; bne.w $69056 */
    r->d[0] = set_word(r->d[0], 0xFF8Au);                           /* 0x06906A move.w #$ff8a, d0 */
    r->d[1] = set_word(r->d[1], 0x0003u);                           /* 0x06906E move.w #$3, d1 */
    if (call(m, r, 0x00069078u, Kk_05C6D8) < 0) return -1;          /* 0x069072 jsr $5c6d8.l */
    if (r->pc == 0x00000A86u) return 0;
L_069078:
    if (enter(m, r, 0x0006907Cu, 0x0006AB44u, Kk_06AB44) < 0) return -1; /* 0x069078 jsr $6ab44(pc) */
    if (r->pc == 0x00000A86u) return 0;
L_06907C:
    if (enter(m, r, 0x00069080u, 0x0006AABCu, Kk_06AABC) < 0) return -1; /* 0x06907C jsr $6aabc(pc) */
    if (r->pc == 0x00000A86u) return 0;
L_069080:
    if (spawn(m, r, 0x0006A5C6u, 0x002Bu, 0x0006908Eu) < 0) return -1; /* 0x069080..0x06908E move.l #$6a5c6, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
    if (spawn(m, r, 0x000691F6u, 0x002Bu, 0x0006909Eu) < 0) return -1; /* 0x069090..0x06909E move.l #$691f6, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
L_0690A0:
    return yield(m, r, 0x0001u, 0x000690A8u);                       /* 0x0690A0..0x0690A4 move.w #$1, -(a7) ; jsr $a86.w */
L_0690A8:
    r->a[7] += 2u;                                                  /* 0x0690A8 addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x67C2u) & 0x20u) != 0u) goto L_0690A0;        /* 0x0690AA..0x0690B0 btst.b #$5, $67c2(a5) ; bne.b $690a0 */
    push_word(m, r, 0x002Bu);                                       /* 0x0690B2 move.w #$2b, -(a7) */
    if (call(m, r, 0x000690BAu, Kk_000B56) < 0) return -1;          /* 0x0690B6 jsr $b56.w */
    r->a[7] += 2u;                                                  /* 0x0690BA addq.l #$2, a7 */
    return yield(m, r, 0x0001u, 0x000690C4u);                       /* 0x0690BC..0x0690C0 move.w #$1, -(a7) ; jsr $a86.w */
L_0690C4:
    r->a[7] += 2u;                                                  /* 0x0690C4 addq.l #$2, a7 */
    wr32(m, a5 - 0x7EE4u, 0u);                                      /* 0x0690C6 clr.l -$7ee4(a5) */
    wr8(m, a5 + 0x6A51u, 0u);                                       /* 0x0690CA clr.b $6a51(a5) */
    r->a[0] = 0x000655D2u;                                          /* 0x0690CE lea.l $655d2.l, a0 */
    r->d[0] = set_word(r->d[0], 0x8000u);                           /* 0x0690D4 move.w #$8000, d0 */
    if (call(m, r, 0x000690DEu, Kk_065640) < 0) return -1;          /* 0x0690D8 jsr $65640.l */
    r->d[0] = set_word(r->d[0], 0x0002u);                           /* 0x0690DE move.w #$2, d0 */
    if (call(m, r, 0x000690E8u, Kk_065640) < 0) return -1;          /* 0x0690E2 jsr $65640.l */
    r->d[0] = 0x00000092u;                                          /* 0x0690E8 move.l #$92, d0 */
    if (call(m, r, 0x000690F4u, Kk_05FB48) < 0) return -1;          /* 0x0690EE jsr $5fb48.l */
    r->d[0] = 0x00010093u;                                          /* 0x0690F4 move.l #$10093, d0 */
    if (call(m, r, 0x00069100u, Kk_05FB48) < 0) return -1;          /* 0x0690FA jsr $5fb48.l */
    r->d[0] = 0x00020094u;                                          /* 0x069100 move.l #$20094, d0 */
    if (call(m, r, 0x0006910Cu, Kk_05FB48) < 0) return -1;          /* 0x069106 jsr $5fb48.l */
    r->d[0] = 0x0003009Cu;                                          /* 0x06910C move.l #$3009c, d0 */
    if (call(m, r, 0x00069118u, Kk_05FB48) < 0) return -1;          /* 0x069112 jsr $5fb48.l */
    wr8(m, a5 + 0x6A62u, 0u);                                       /* 0x069118 clr.b $6a62(a5) */
    wr16(m, a5 - 0x7EE4u, 0x0000u);                                 /* 0x06911C move.w #$0, -$7ee4(a5) */
    if (spawn(m, r, 0x0006A59Cu, 0x002Bu, 0x00069130u) < 0) return -1; /* 0x069122..0x069130 move.l #$6a59c, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
    if (spawn(m, r, 0x00069196u, 0x002Bu, 0x00069140u) < 0) return -1; /* 0x069132..0x069140 move.l #$69196, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
L_069142:
    r->d[0] = set_word(r->d[0], 0x0000u);                           /* 0x069142 move.w #$0, d0 */
    r->pc = 0x05C6D8u;
    if (call(m, r, 0x0006914Cu, Kk_05C6D8) < 0) return -1;          /* 0x069146 jsr $5c6d8.l */
    if (r->pc == 0x00000A86u) return 0;                              /* yielded inside the callee: the task goes on at 0x06914C */
L_06914C:
    return yield(m, r, 0x0001u, 0x00069154u);                       /* 0x06914C..0x069150 move.w #$1, -(a7) ; jsr $a86.w */
L_069154:
    r->a[7] += 2u;                                                  /* 0x069154 addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x67C2u) & 0x20u) != 0u) goto L_069142;        /* 0x069156..0x06915C btst.b #$5, $67c2(a5) ; bne.b $69142 */
    r->d[0] = set_word(r->d[0], 0x0010u);                           /* 0x06915E move.w #$10, d0 */
L_069162:
    return yield(m, r, 0x0001u, 0x0006916Au);                       /* 0x069162..0x069166 move.w #$1, -(a7) ; jsr $a86.w */
L_06916A:
    r->a[7] += 2u;                                                  /* 0x06916A addq.l #$2, a7 */
    push_long(m, r, r->d[0]);                                       /* 0x06916C movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], 0x0000u);                           /* 0x069170 move.w #$0, d0 */
    r->pc = 0x05C6D8u;
    if (call(m, r, 0x0006917Au, Kk_05C6D8) < 0) return -1;          /* 0x069174 jsr $5c6d8.l */
    if (r->pc == 0x00000A86u) return 0;                              /* yielded inside the callee: the task goes on at 0x06917A */
L_06917A:
    pop_long(m, r, &r->d[0]);                                       /* 0x06917A movem.l (a7)+, d0 */
    if (dbra(&r->d[0])) goto L_069162;                              /* 0x06917E dbra d0, $69162 */
    wr8(m, a5 + 0x6A62u, (uint8_t)(rd8(m, a5 + 0x6A62u) | 0x01u));  /* 0x069182 bset.b #$0, $6a62(a5) */
    if (enter(m, r, 0x0006918Cu, 0x0006AB44u, Kk_06AB44) < 0) return -1; /* 0x069188 jsr $6ab44(pc) */
    if (r->pc == 0x00000A86u) return 0;
L_06918C:
    wr8(m, a5 + 0x6A62u, (uint8_t)(rd8(m, a5 + 0x6A62u) & ~0x01u)); { r->pc = 0x0006AB12u; return Kk_06AB12(m, r); } /* 0x06918C bclr.b #$0, $6a62(a5) ; 0x069192 bra.w $6ab12 */
L_069196:
    push_long(m, r, 0x0006919Cu); goto L_0693D0;                    /* 0x069196 jsr $693d0.l */
L_06919C:
    push_long(m, r, 0x000691A0u); goto L_0693E2;                    /* 0x06919C jsr $693e2(pc) */
L_0691A0:
    if (enter(m, r, 0x000691A4u, 0x000694E2u, Kk_0694E2) < 0) return -1; /* 0x0691A0 jsr $694e2(pc) */
    return yield(m, r, 0x0001u, 0x000691ACu);                       /* 0x0691A4..0x0691A8 move.w #$1, -(a7) ; jsr $a86.w */
L_0691AC:
    r->a[7] += 2u;                                                  /* 0x0691AC addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x6A62u) & 0x01u) == 0u) goto L_069196;        /* 0x0691AE..0x0691B4 btst.b #$0, $6a62(a5) ; beq.b $69196 */
L_0691B6:
    push_long(m, r, 0x000691BAu); goto L_0693F4;                    /* 0x0691B6 jsr $693f4(pc) */
L_0691BA:
    if (enter(m, r, 0x000691BEu, 0x000694E2u, Kk_0694E2) < 0) return -1; /* 0x0691BA jsr $694e2(pc) */
    return yield(m, r, 0x0001u, 0x000691C6u);                       /* 0x0691BE..0x0691C2 move.w #$1, -(a7) ; jsr $a86.w */
L_0691C6:
    r->a[7] += 2u;                                                  /* 0x0691C6 addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x6A62u) & 0x01u) != 0u) goto L_0691B6;        /* 0x0691C8..0x0691CE btst.b #$0, $6a62(a5) ; bne.b $691b6 */
L_0691D0:
    r->d[1] = set_word(r->d[1], 0x0001u);                           /* 0x0691D0 move.w #$1, d1 */
    push_long(m, r, 0x000691D8u); goto L_0693F8;                    /* 0x0691D4 jsr $693f8(pc) */
L_0691D8:
    if (enter(m, r, 0x000691DCu, 0x000694E2u, Kk_0694E2) < 0) return -1; /* 0x0691D8 jsr $694e2(pc) */
    push_long(m, r, 0x000691E0u); goto L_0693E2;                    /* 0x0691DC jsr $693e2(pc) */
L_0691E0:
    r->d[1] = set_word(r->d[1], 0x0000u);                           /* 0x0691E0 move.w #$0, d1 */
    push_long(m, r, 0x000691E8u); goto L_0693D4;                    /* 0x0691E4 jsr $693d4(pc) */
L_0691E8:
    return yield(m, r, 0x0001u, 0x000691F0u);                       /* 0x0691E8..0x0691EC move.w #$1, -(a7) ; jsr $a86.w */
L_0691F0:
    r->a[7] += 2u; goto L_0691D0;                                   /* 0x0691F0 addq.l #$2, a7 ; 0x0691F2 bra.w $691d0 */
L_0691F6:
    r->d[0] = set_word(r->d[0], 0xFF8Bu);                           /* 0x0691F6 move.w #$ff8b, d0 */
    r->d[1] = set_word(r->d[1], 0x0003u);                           /* 0x0691FA move.w #$3, d1 */
    if (call(m, r, 0x00069204u, Kk_05C6D8) < 0) return -1;          /* 0x0691FE jsr $5c6d8.l */
    if (r->pc == 0x00000A86u) return 0;                             /* start call (D0.w < 0): it never waits, only step calls can */
L_069204:
    if (enter(m, r, 0x00069208u, 0x0006AB44u, Kk_06AB44) < 0) return -1; /* 0x069204 jsr $6ab44(pc) */
    if (r->pc == 0x00000A86u) return 0;
L_069208:
    return call(m, r, 0x0006920Cu, sKk_000CFE);                     /* 0x069208 jsr $cfe.w */
L_06920C:
    if (enter(m, r, 0x00069210u, 0x000694E2u, Kk_0694E2) < 0) return -1; /* 0x06920C jsr $694e2(pc) */
    push_long(m, r, 0x00069216u); goto L_0693F4;                    /* 0x069210 jsr $693f4.l */
L_069216:
    return yield(m, r, 0x0001u, 0x0006921Eu);                       /* 0x069216..0x06921A move.w #$1, -(a7) ; jsr $a86.w */
L_06921E:
    r->a[7] += 2u;                                                  /* 0x06921E addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x6A62u) & 0x01u) == 0u) goto L_06920C;        /* 0x069220..0x069226 btst.b #$0, $6a62(a5) ; beq.b $6920c */
L_069228:
    push_long(m, r, 0x0006922Eu); goto L_0693D0;                    /* 0x069228 jsr $693d0.l */
L_06922E:
    if (enter(m, r, 0x00069232u, 0x000694E2u, Kk_0694E2) < 0) return -1; /* 0x06922E jsr $694e2(pc) */
    return yield(m, r, 0x0001u, 0x0006923Au);                       /* 0x069232..0x069236 move.w #$1, -(a7) ; jsr $a86.w */
L_06923A:
    r->a[7] += 2u;                                                  /* 0x06923A addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x6A62u) & 0x01u) != 0u) goto L_069228;        /* 0x06923C..0x069242 btst.b #$0, $6a62(a5) ; bne.b $69228 */
L_069244:
    push_long(m, r, 0x00069248u); goto L_0693E2;                    /* 0x069244 jsr $693e2(pc) */
L_069248:
    if (enter(m, r, 0x0006924Cu, 0x000694E2u, Kk_0694E2) < 0) return -1; /* 0x069248 jsr $694e2(pc) */
    return yield(m, r, 0x0001u, 0x00069254u);                       /* 0x06924C..0x069250 move.w #$1, -(a7) ; jsr $a86.w */
L_069254:
    r->a[7] += 2u; goto L_069244;                                   /* 0x069254 addq.l #$2, a7 ; 0x069256 bra.w $69244 */
L_06925A:
    wr32(m, a5 + 0x6A48u, 0u);                                      /* 0x06925A clr.l $6a48(a5) */
    wr32(m, a5 + 0x6A4Cu, 0u);                                      /* 0x06925E clr.l $6a4c(a5) */
    r->d[1] = set_word(r->d[1], 0x0003u);                           /* 0x069262 move.w #$3, d1 */
L_069266:
    r->a[0] = 0x00069530u;                                          /* 0x069266 lea.l $69530(pc), a0 */
    push_long(m, r, 0x0006926Eu); goto L_06937C;                    /* 0x06926A jsr $6937c(pc) */
L_06926E:
    r->d[0] = set_word(r->d[0], 0x0040u);                           /* 0x06926E move.w #$40, d0 */
L_069272:
    wr16(m, a5 + 0x6A48u, (uint16_t)(rd16(m, a5 + 0x6A48u) + 0x0001u)); /* 0x069272 addq.w #$1, $6a48(a5) */
    wr16(m, a5 + 0x677Eu, rd16(m, a5 + 0x6A48u));                   /* 0x069276 move.w $6a48(a5), $677e(a5) */
    push_long(m, r, 0x00069280u); goto L_069452;                    /* 0x06927C jsr $69452(pc) */
L_069280:
    wr16(m, a5 + 0x677Eu, 0x0000u);                                 /* 0x069280 move.w #$0, $677e(a5) */
    return yield(m, r, 0x0001u, 0x0006928Eu);                       /* 0x069286..0x06928A move.w #$1, -(a7) ; jsr $a86.w */
L_06928E:
    r->a[7] += 2u;                                                  /* 0x06928E addq.l #$2, a7 */
    if (dbra(&r->d[0])) goto L_069272;                              /* 0x069290 dbra d0, $69272 */
    r->a[0] = 0x000694F4u;                                          /* 0x069294 lea.l $694f4(pc), a0 */
    push_long(m, r, 0x0006929Cu); goto L_06937C;                    /* 0x069298 jsr $6937c(pc) */
L_06929C:
    r->d[0] = set_word(r->d[0], 0x0040u);                           /* 0x06929C move.w #$40, d0 */
L_0692A0:
    wr16(m, a5 + 0x6A48u, (uint16_t)(rd16(m, a5 + 0x6A48u) - 0x0001u)); /* 0x0692A0 subq.w #$1, $6a48(a5) */
    wr16(m, a5 + 0x677Eu, rd16(m, a5 + 0x6A48u));                   /* 0x0692A4 move.w $6a48(a5), $677e(a5) */
    if (call(m, r, 0x000692AEu, Kk_069482) < 0) return -1;          /* 0x0692AA jsr $69482(pc) */
    wr16(m, a5 + 0x677Eu, 0x0000u);                                 /* 0x0692AE move.w #$0, $677e(a5) */
    return yield(m, r, 0x0001u, 0x000692BCu);                       /* 0x0692B4..0x0692B8 move.w #$1, -(a7) ; jsr $a86.w */
L_0692BC:
    r->a[7] += 2u;                                                  /* 0x0692BC addq.l #$2, a7 */
    if (dbra(&r->d[0])) goto L_0692A0;                              /* 0x0692BE dbra d0, $692a0 */
    if (dbra(&r->d[1])) goto L_069266;                              /* 0x0692C2 dbra d1, $69266 */
    r->d[0] = set_word(r->d[0], 0x0020u);                           /* 0x0692C6 move.w #$20, d0 */
L_0692CA:
    wr16(m, a5 + 0x6A48u, (uint16_t)(rd16(m, a5 + 0x6A48u) + 0x0001u)); /* 0x0692CA addq.w #$1, $6a48(a5) */
    wr16(m, a5 + 0x677Eu, rd16(m, a5 + 0x6A48u));                   /* 0x0692CE move.w $6a48(a5), $677e(a5) */
    push_long(m, r, 0x000692D8u); goto L_069452;                    /* 0x0692D4 jsr $69452(pc) */
L_0692D8:
    wr16(m, a5 + 0x677Eu, 0x0000u);                                 /* 0x0692D8 move.w #$0, $677e(a5) */
    return yield(m, r, 0x0001u, 0x000692E6u);                       /* 0x0692DE..0x0692E2 move.w #$1, -(a7) ; jsr $a86.w */
L_0692E6:
    r->a[7] += 2u;                                                  /* 0x0692E6 addq.l #$2, a7 */
    if (dbra(&r->d[0])) goto L_0692CA;                              /* 0x0692E8 dbra d0, $692ca */
    r->d[0] = set_word(r->d[0], 0x0028u);                           /* 0x0692EC move.w #$28, d0 */
L_0692F0:
    push_long(m, r, r->d[0]);                                       /* 0x0692F0 movem.l d0, -(a7) */
    r->d[0] = 0x00110001u;                                          /* 0x0692F4 move.l #$110001, d0 */
    if (call(m, r, 0x00069300u, Kk_05DE70) < 0) return -1;          /* 0x0692FA jsr $5de70.l */
    if ((int16_t)(uint16_t)r->d[0] < 0) goto L_06934C;              /* 0x069300..0x069302 tst.w d0 ; bmi.b $6934c */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 0x0020u)); /* 0x069304 addi.w #$20, d1 */
    wr32(m, a5 + 0x6A48u, r->d[1]);                                 /* 0x069308 move.l d1, $6a48(a5) */
    wr16(m, a5 + 0x677Eu, (uint16_t)r->d[1]);                       /* 0x06930C move.w d1, $677e(a5) */
    r->d[1] = (r->d[1] << 16) | (r->d[1] >> 16);                    /* 0x069310 swap d1 */
    wr16(m, a5 + 0x6782u, (uint16_t)r->d[1]);                       /* 0x069312 move.w d1, $6782(a5) */
    if (call(m, r, 0x0006931Au, Kk_0694B2) < 0) return -1;          /* 0x069316 jsr $694b2(pc) */
    wr32(m, a5 + 0x677Eu, 0x00000000u);                             /* 0x06931A move.l #$0, $677e(a5) */
    wr32(m, a5 + 0x6782u, 0x00000000u);                             /* 0x069322 move.l #$0, $6782(a5) */
    wr32(m, a5 + 0x6A4Cu, rd32(m, a5 + 0x6A4Cu) - 0x0000A000u);     /* 0x06932A subi.l #$a000, $6a4c(a5) */
    wr32(m, a5 - 0x7EE4u, rd32(m, a5 - 0x7EE4u) - 0x00008000u);     /* 0x069332 subi.l #$8000, -$7ee4(a5) */
    pop_long(m, r, &r->d[0]);                                       /* 0x06933A movem.l (a7)+, d0 */
    return yield(m, r, 0x0001u, 0x00069346u);                       /* 0x06933E..0x069342 move.w #$1, -(a7) ; jsr $a86.w */
L_069346:
    r->a[7] += 2u;                                                  /* 0x069346 addq.l #$2, a7 */
    if (dbra(&r->d[0])) goto L_0692F0;                              /* 0x069348 dbra d0, $692f0 */
L_06934C:
    r->d[1] = rd32(m, a5 + 0x6A48u);                                /* 0x06934C move.l $6a48(a5), d1 */
    wr16(m, a5 + 0x677Eu, (uint16_t)r->d[1]);                       /* 0x069350 move.w d1, $677e(a5) */
    r->d[1] = (r->d[1] << 16) | (r->d[1] >> 16);                    /* 0x069354 swap d1 */
    wr16(m, a5 + 0x6782u, (uint16_t)r->d[1]);                       /* 0x069356 move.w d1, $6782(a5) */
    if (call(m, r, 0x0006935Eu, Kk_0694B2) < 0) return -1;          /* 0x06935A jsr $694b2(pc) */
    wr32(m, a5 + 0x677Eu, 0x00000000u);                             /* 0x06935E move.l #$0, $677e(a5) */
    wr32(m, a5 + 0x6782u, 0x00000000u);                             /* 0x069366 move.l #$0, $6782(a5) */
    return yield(m, r, 0x0001u, 0x00069376u);                       /* 0x06936E..0x069372 move.w #$1, -(a7) ; jsr $a86.w */
L_069376:
    r->a[7] += 2u; goto L_06934C;                                   /* 0x069376 addq.l #$2, a7 ; 0x069378 bra.w $6934c */
L_06937C:
    push_long(m, r, r->d[1]);                                       /* 0x06937C movem.l d0-d1, -(a7) */
    push_long(m, r, r->d[0]);
    r->d[0] = 0x00030000u;                                          /* 0x069380 move.l #$30000, d0 */
    r->d[1] = 0x00000000u;                                          /* 0x069386 moveq #$0, d1 */
L_069388:
    r->d[1] = r->d[1] + r->d[0];                                    /* 0x069388 add.l d0, d1 */
    r->d[0] = r->d[0] - 0x00008000u;                                /* 0x06938A subi.l #$8000, d0 */
    if (r->d[0] == 0u) goto L_0693A6;                               /* 0x069390 beq.b $693a6 */
    wr32(m, a5 + 0x6782u, r->d[1]);                                 /* 0x069392 move.l d1, $6782(a5) */
    if (call(m, r, 0x00069398u, r->a[0] == 0x0694F4u ? Kk_0694F4 : Kk_069530) < 0) return -1; /* 0x069396 jsr (a0)  <'NoneType' object is not subscriptable> */
    return yield(m, r, 0x0001u, 0x000693A0u);                       /* 0x069398..0x06939C move.w #$1, -(a7) ; jsr $a86.w */
L_0693A0:
    r->a[7] += 2u; goto L_069388;                                   /* 0x0693A0 addq.l #$2, a7 ; 0x0693A2 bra.w $69388 */
L_0693A6:
    r->d[1] = r->d[1] - r->d[0];                                    /* 0x0693A6 sub.l d0, d1 */
    r->d[0] = r->d[0] + 0x00008000u;                                /* 0x0693A8 addi.l #$8000, d0 */
    if (r->d[0] == 0x00030000u) goto L_0693CA;                      /* 0x0693AE..0x0693B4 cmpi.l #$30000, d0 ; beq.b $693ca */
    wr32(m, a5 + 0x6782u, r->d[1]);                                 /* 0x0693B6 move.l d1, $6782(a5) */
    if (call(m, r, 0x000693BCu, r->a[0] == 0x0694F4u ? Kk_0694F4 : Kk_069530) < 0) return -1; /* 0x0693BA jsr (a0)  <'NoneType' object is not subscriptable> */
    return yield(m, r, 0x0001u, 0x000693C4u);                       /* 0x0693BC..0x0693C0 move.w #$1, -(a7) ; jsr $a86.w */
L_0693C4:
    r->a[7] += 2u; goto L_0693A6;                                   /* 0x0693C4 addq.l #$2, a7 ; 0x0693C6 bra.w $693a6 */
L_0693CA:
    pop_long(m, r, &r->d[0]);                                       /* 0x0693CA movem.l (a7)+, d0-d1 */
    pop_long(m, r, &r->d[1]);
    goto RTS;                                                       /* 0x0693CE rts */
L_0693D0:
    r->d[1] = set_word(r->d[1], 0xFFFFu);                           /* 0x0693D0 move.w #$ffff, d1 */
L_0693D4:
    r->d[0] = 0x00000092u;                                          /* 0x0693D4 move.l #$92, d0 */
    if (call(m, r, 0x000693E0u, Kk_05FB8A) < 0) return -1;          /* 0x0693DA jsr $5fb8a.l */
    goto RTS;                                                       /* 0x0693E0 rts */
L_0693E2:
    r->d[0] = 0x00010093u;                                          /* 0x0693E2 move.l #$10093, d0 */
    r->d[1] = set_word(r->d[1], 0xFFFFu);                           /* 0x0693E8 move.w #$ffff, d1 */
    if (call(m, r, 0x000693F2u, Kk_05FB8A) < 0) return -1;          /* 0x0693EC jsr $5fb8a.l */
    goto RTS;                                                       /* 0x0693F2 rts */
L_0693F4:
    r->d[1] = set_word(r->d[1], 0xFFFFu);                           /* 0x0693F4 move.w #$ffff, d1 */
L_0693F8:
    r->d[0] = 0x00020094u;                                          /* 0x0693F8 move.l #$20094, d0 */
    r->d[4] = set_word(r->d[4], 0x0008u);                           /* 0x0693FE move.w #$8, d4 */
    if (call(m, r, 0x00069408u, Kk_05FB8A) < 0) return -1;          /* 0x069402 jsr $5fb8a.l */
    goto RTS;                                                       /* 0x069408 rts */
L_06940A:
    r->d[1] = set_word(r->d[1], 0xFFFFu);                           /* 0x06940A move.w #$ffff, d1 */
    if (rd16(m, a5 + 0x6A4Cu) == 0u) goto L_069422;                 /* 0x06940E..0x069412 tst.w $6a4c(a5) ; beq.b $69422 */
    r->d[1] = set_word(r->d[1], 0x0000u);                           /* 0x069414 move.w #$0, d1 */
    r->d[4] = set_word(r->d[4], 0x0008u);                           /* 0x069418 move.w #$8, d4 */
    wr16(m, a5 + 0x677Eu, rd16(m, a5 + 0x6A4Cu));                   /* 0x06941C move.w $6a4c(a5), $677e(a5) */
L_069422:
    r->d[0] = 0x00000095u;                                          /* 0x069422 move.l #$95, d0 */
    if (call(m, r, 0x0006942Eu, Kk_05FB8A) < 0) return -1;          /* 0x069428 jsr $5fb8a.l */
    r->d[1] = set_word(r->d[1], 0x0000u);                           /* 0x06942E move.w #$0, d1 */
    r->d[0] = 0x0005009Au;                                          /* 0x069432 move.l #$5009a, d0 */
    if (call(m, r, 0x0006943Eu, Kk_05FB8A) < 0) return -1;          /* 0x069438 jsr $5fb8a.l */
    wr16(m, a5 + 0x677Eu, 0x0000u);                                 /* 0x06943E move.w #$0, $677e(a5) */
    return yield(m, r, 0x0001u, 0x0006944Cu);                       /* 0x069444..0x069448 move.w #$1, -(a7) ; jsr $a86.w */
L_06944C:
    r->a[7] += 2u; goto L_06940A;                                   /* 0x06944C addq.l #$2, a7 ; 0x06944E bra.w $6940a */
L_069452:
    push_long(m, r, r->d[1]);                                       /* 0x069452 movem.l d0-d1, -(a7) */
    push_long(m, r, r->d[0]);
    r->d[0] = 0x00010096u;                                          /* 0x069456 move.l #$10096, d0 */
    r->d[1] = set_word(r->d[1], 0xFFFFu);                           /* 0x06945C move.w #$ffff, d1 */
    if (call(m, r, 0x00069466u, Kk_05FB8A) < 0) return -1;          /* 0x069460 jsr $5fb8a.l */
    wr16(m, a5 + 0x6782u, 0x0000u);                                 /* 0x069466 move.w #$0, $6782(a5) */
    r->d[1] = set_word(r->d[1], 0x0000u);                           /* 0x06946C move.w #$0, d1 */
    r->d[0] = 0x00020097u;                                          /* 0x069470 move.l #$20097, d0 */
    if (call(m, r, 0x0006947Cu, Kk_05FB8A) < 0) return -1;          /* 0x069476 jsr $5fb8a.l */
    pop_long(m, r, &r->d[0]);                                       /* 0x06947C movem.l (a7)+, d0-d1 */
    pop_long(m, r, &r->d[1]);
    goto RTS;                                                       /* 0x069480 rts */
RTS:
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;
    switch (r->pc) {                                                /* back to a caller inside this file */
    case 0x06919Cu: goto L_06919C;
    case 0x0691A0u: goto L_0691A0;
    case 0x0691BAu: goto L_0691BA;
    case 0x0691D8u: goto L_0691D8;
    case 0x0691E0u: goto L_0691E0;
    case 0x0691E8u: goto L_0691E8;
    case 0x069216u: goto L_069216;
    case 0x06922Eu: goto L_06922E;
    case 0x069248u: goto L_069248;
    case 0x06926Eu: goto L_06926E;
    case 0x069280u: goto L_069280;
    case 0x06929Cu: goto L_06929C;
    case 0x0692D8u: goto L_0692D8;
    default: return 0;
    }
}
