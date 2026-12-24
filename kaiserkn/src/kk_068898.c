/* ROM 0x06895A: ending scene script (scene 6 of the table 0x066FDE), texts 0x7E to 0x81. ROM 0x068898: move sprite script 3/0x6C.
 * ROM 0x0688AE, 0x0688F4, 0x068B72, 0x068BBE, 0x068C7E: its tasks. ROM 0x068CBE: starts at random one of eight sparks, for ever.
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

/* DATA 0x068D24-0x068D43: eight task addresses, read by the movea.l at 0x068D0E */

int Kk_068898(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x068B5Au: goto L_068B5A;
    case 0x068A60u: goto L_068A60;
    case 0x068A48u: goto L_068A48;
    case 0x068A02u: goto L_068A02;
    case 0x068898u: goto L_068898;
    case 0x0688AEu: goto L_0688AE;
    case 0x0688CCu: goto L_0688CC;
    case 0x0688EEu: goto L_0688EE;
    case 0x0688F4u: goto L_0688F4;
    case 0x068904u: goto L_068904;
    case 0x06892Eu: goto L_06892E;
    case 0x068954u: goto L_068954;
    case 0x06895Au: goto L_06895A;
    case 0x06895Eu: goto L_06895E;
    case 0x068A06u: goto L_068A06;
    case 0x068A0Au: goto L_068A0A;
    case 0x068A4Cu: goto L_068A4C;
    case 0x068A52u: goto L_068A52;
    case 0x068A64u: goto L_068A64;
    case 0x068A6Au: goto L_068A6A;
    case 0x068A82u: goto L_068A82;
    case 0x068AA8u: goto L_068AA8;
    case 0x068B30u: goto L_068B30;
    case 0x068B5Eu: goto L_068B5E;
    case 0x068B6Cu: goto L_068B6C;
    case 0x068B72u: goto L_068B72;
    case 0x068B8Au: goto L_068B8A;
    case 0x068BB8u: goto L_068BB8;
    case 0x068BBEu: goto L_068BBE;
    case 0x068BCAu: goto L_068BCA;
    case 0x068C00u: goto L_068C00;
    case 0x068C46u: goto L_068C46;
    case 0x068C4Cu: goto L_068C4C;
    case 0x068C5Au: goto L_068C5A;
    case 0x068C6Cu: goto L_068C6C;
    case 0x068C7Eu: goto L_068C7E;
    case 0x068C96u: goto L_068C96;
    case 0x068CBEu: goto L_068CBE;
    case 0x068CF6u: goto L_068CF6;
    case 0x068D00u: goto L_068D00;
    default: return -1;
    }

L_068898:
    r->d[4] = set_word(r->d[4], 0x0008u);                           /* 0x068898 move.w #$8, d4 */
    r->d[1] = set_word(r->d[1], 0xFFFFu);                           /* 0x06889C move.w #$ffff, d1 */
    r->d[0] = 0x0003006Cu;                                          /* 0x0688A0 move.l #$3006c, d0 */
    if (call(m, r, 0x000688ACu, Kk_05FB8A) < 0) return -1;          /* 0x0688A6 jsr $5fb8a.l */
    goto RTS;                                                       /* 0x0688AC rts */
L_0688AE:
    wr16(m, a5 + 0x6A48u, (uint16_t)(rd16(m, a5 + 0x6A48u) + 0xFFFEu)); /* 0x0688AE addi.w #$fffe, $6a48(a5) */
    wr16(m, a5 + 0x677Eu, rd16(m, a5 + 0x6A48u));                   /* 0x0688B4 move.w $6a48(a5), $677e(a5) */
    if (enter(m, r, 0x000688BEu, 0x00068798u, Kk_068788) < 0) return -1; /* 0x0688BA jsr $68798(pc) */
    wr16(m, a5 + 0x677Eu, 0x0000u);                                 /* 0x0688BE move.w #$0, $677e(a5) */
    return yield(m, r, 0x0001u, 0x000688CCu);                       /* 0x0688C4..0x0688C8 move.w #$1, -(a7) ; jsr $a86.w */
L_0688CC:
    r->a[7] += 2u;                                                  /* 0x0688CC addq.l #$2, a7 */
    if ((int16_t)rd16(m, a5 + 0x6A48u) > (int16_t)0xFF60u) goto L_0688AE; /* 0x0688CE..0x0688D4 cmpi.w #$ff60, $6a48(a5) ; bgt.b $688ae */
L_0688D6:
    wr16(m, a5 + 0x677Eu, rd16(m, a5 + 0x6A48u));                   /* 0x0688D6 move.w $6a48(a5), $677e(a5) */
    if (enter(m, r, 0x000688E0u, 0x00068798u, Kk_068788) < 0) return -1; /* 0x0688DC jsr $68798(pc) */
    wr16(m, a5 + 0x677Eu, 0x0000u);                                 /* 0x0688E0 move.w #$0, $677e(a5) */
    return yield(m, r, 0x0001u, 0x000688EEu);                       /* 0x0688E6..0x0688EA move.w #$1, -(a7) ; jsr $a86.w */
L_0688EE:
    r->a[7] += 2u; goto L_0688D6;                                   /* 0x0688EE addq.l #$2, a7 ; 0x0688F0 bra.w $688d6 */
L_0688F4:
    wr32(m, a5 - 0x7ED4u, rd32(m, a5 - 0x7ED4u) + 0x0001E000u);     /* 0x0688F4 addi.l #$1e000, -$7ed4(a5) */
    return yield(m, r, 0x0001u, 0x00068904u);                       /* 0x0688FC..0x068900 move.w #$1, -(a7) ; jsr $a86.w */
L_068904:
    r->a[7] += 2u;                                                  /* 0x068904 addq.l #$2, a7 */
    if ((int16_t)rd16(m, a5 - 0x7ED4u) < (int16_t)0x0070u) goto L_0688F4; /* 0x068906..0x06890C cmpi.w #$70, -$7ed4(a5) ; blt.b $688f4 */
L_06890E:
    wr32(m, a5 + 0x6A4Cu, rd32(m, a5 + 0x6A4Cu) + 0x0000C000u);     /* 0x06890E addi.l #$c000, $6a4c(a5) */
    wr16(m, a5 + 0x6782u, rd16(m, a5 + 0x6A4Cu));                   /* 0x068916 move.w $6a4c(a5), $6782(a5) */
    if (enter(m, r, 0x00068920u, 0x000687A4u, Kk_068788) < 0) return -1; /* 0x06891C jsr $687a4(pc) */
    wr16(m, a5 + 0x6782u, 0x0000u);                                 /* 0x068920 move.w #$0, $6782(a5) */
    return yield(m, r, 0x0001u, 0x0006892Eu);                       /* 0x068926..0x06892A move.w #$1, -(a7) ; jsr $a86.w */
L_06892E:
    r->a[7] += 2u;                                                  /* 0x06892E addq.l #$2, a7 */
    if ((int16_t)rd16(m, a5 + 0x6A4Cu) < (int16_t)0x0040u) goto L_06890E; /* 0x068930..0x068936 cmpi.w #$40, $6a4c(a5) ; blt.b $6890e */
L_068938:
    if (enter(m, r, 0x0006893Cu, 0x000687C0u, Kk_068788) < 0) return -1; /* 0x068938 jsr $687c0(pc) */
    wr16(m, a5 + 0x6782u, rd16(m, a5 + 0x6A4Cu));                   /* 0x06893C move.w $6a4c(a5), $6782(a5) */
    if (enter(m, r, 0x00068946u, 0x000687A4u, Kk_068788) < 0) return -1; /* 0x068942 jsr $687a4(pc) */
    wr16(m, a5 + 0x6782u, 0x0000u);                                 /* 0x068946 move.w #$0, $6782(a5) */
    return yield(m, r, 0x0001u, 0x00068954u);                       /* 0x06894C..0x068950 move.w #$1, -(a7) ; jsr $a86.w */
L_068954:
    r->a[7] += 2u; goto L_068938;                                   /* 0x068954 addq.l #$2, a7 ; 0x068956 bra.w $68938 */
L_06895A:
    if (enter(m, r, 0x0006895Eu, 0x0006AB30u, Kk_06AB12) < 0) return -1; /* 0x06895A jsr $6ab30(pc) */
    if (r->pc == 0x00000A86u) return 0;
L_06895E:
    r->d[0] = set_word(r->d[0], 0x2467u);                           /* 0x06895E move.w #$2467, d0 */
    if (call(m, r, 0x00068968u, sKk_048196) < 0) return -1;         /* 0x068962 jsr $48196.l */
    r->d[0] = set_word(r->d[0], 0x31E5u);                           /* 0x068968 move.w #$31e5, d0 */
    if (call(m, r, 0x00068972u, Kk_04817C) < 0) return -1;          /* 0x06896C jsr $4817c.l */
    wr32(m, a5 + 0x6A48u, 0u);                                      /* 0x068972 clr.l $6a48(a5) */
    wr32(m, a5 + 0x6A4Cu, 0u);                                      /* 0x068976 clr.l $6a4c(a5) */
    wr8(m, a5 + 0x6A62u, 0u);                                       /* 0x06897A clr.b $6a62(a5) */
    wr8(m, a5 + 0x6A51u, 0u);                                       /* 0x06897E clr.b $6a51(a5) */
    wr32(m, a5 + 0x677Eu, 0x00000000u);                             /* 0x068982 move.l #$0, $677e(a5) */
    wr32(m, a5 + 0x6782u, 0x00000000u);                             /* 0x06898A move.l #$0, $6782(a5) */
    r->a[0] = 0x000655B4u;                                          /* 0x068992 lea.l $655b4.l, a0 */
    r->d[0] = set_word(r->d[0], 0x0000u);                           /* 0x068998 move.w #$0, d0 */
    if (call(m, r, 0x000689A2u, Kk_065640) < 0) return -1;          /* 0x06899C jsr $65640.l */
    r->d[0] = set_word(r->d[0], 0x0001u);                           /* 0x0689A2 move.w #$1, d0 */
    if (call(m, r, 0x000689ACu, Kk_065640) < 0) return -1;          /* 0x0689A6 jsr $65640.l */
    r->d[0] = 0x00000084u;                                          /* 0x0689AC move.l #$84, d0 */
    if (call(m, r, 0x000689B8u, Kk_05FB48) < 0) return -1;          /* 0x0689B2 jsr $5fb48.l */
    r->d[0] = 0x00010076u;                                          /* 0x0689B8 move.l #$10076, d0 */
    r->d[1] = set_word(r->d[1], 0x000Bu);                           /* 0x0689BE move.w #$b, d1 */
L_0689C2:
    push_long(m, r, r->d[1]);                                       /* 0x0689C2 movem.l d1, -(a7) */
    if (call(m, r, 0x000689CCu, Kk_05FB48) < 0) return -1;          /* 0x0689C6 jsr $5fb48.l */
    pop_long(m, r, &r->d[1]);                                       /* 0x0689CC movem.l (a7)+, d1 */
    r->d[0] = r->d[0] + 0x00010001u;                                /* 0x0689D0 addi.l #$10001, d0 */
    if (dbra(&r->d[1])) goto L_0689C2;                              /* 0x0689D6 dbra d1, $689c2 */
    if (spawn(m, r, 0x00068C7Eu, 0x002Bu, 0x000689E8u) < 0) return -1; /* 0x0689DA..0x0689E8 move.l #$68c7e, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
    r->d[0] = set_word(r->d[0], 0x0003u);                           /* 0x0689EA move.w #$3, d0 */
    if (call(m, r, 0x000689F4u, Kk_05FD28) < 0) return -1;          /* 0x0689EE jsr $5fd28.l */
    r->d[0] = set_word(r->d[0], 0xFF7Eu);                           /* 0x0689F4 move.w #$ff7e, d0 */
    r->d[1] = set_word(r->d[1], 0x0003u);                           /* 0x0689F8 move.w #$3, d1 */
    if (call(m, r, 0x00068A02u, Kk_05C6D8) < 0) return -1;          /* 0x0689FC jsr $5c6d8.l */
    if (r->pc == 0x00000A86u) return 0;                             /* start call (D0.w < 0): it never waits, only step calls can */
L_068A02:
    if (enter(m, r, 0x00068A06u, 0x0006AB44u, Kk_06AB44) < 0) return -1; /* 0x068A02 jsr $6ab44(pc) */
    if (r->pc == 0x00000A86u) return 0;
L_068A06:
    if (enter(m, r, 0x00068A0Au, 0x0006AABCu, Kk_06AABC) < 0) return -1; /* 0x068A06 jsr $6aabc(pc) */
    if (r->pc == 0x00000A86u) return 0;
L_068A0A:
    if (spawn(m, r, 0x0006A98Eu, 0x0064u, 0x00068A18u) < 0) return -1; /* 0x068A0A..0x068A18 move.l #$6a98e, -(a7) ; move.w #$64, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
    if (spawn(m, r, 0x00068CBEu, 0x002Bu, 0x00068A28u) < 0) return -1; /* 0x068A1A..0x068A28 move.l #$68cbe, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
    if (spawn(m, r, 0x00068E4Eu, 0x0064u, 0x00068A38u) < 0) return -1; /* 0x068A2A..0x068A38 move.l #$68e4e, -(a7) ; move.w #$64, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
    r->d[0] = set_word(r->d[0], 0xFF7Fu);                           /* 0x068A3A move.w #$ff7f, d0 */
    r->d[1] = set_word(r->d[1], 0x0003u);                           /* 0x068A3E move.w #$3, d1 */
    if (call(m, r, 0x00068A48u, Kk_05C6D8) < 0) return -1;          /* 0x068A42 jsr $5c6d8.l */
    if (r->pc == 0x00000A86u) return 0;
L_068A48:
    if (enter(m, r, 0x00068A4Cu, 0x0006AB44u, Kk_06AB44) < 0) return -1; /* 0x068A48 jsr $6ab44(pc) */
    if (r->pc == 0x00000A86u) return 0;
L_068A4C:
    if (enter(m, r, 0x00068A52u, 0x0006AABCu, Kk_06AABC) < 0) return -1; /* 0x068A4C jsr $6aabc.l */
    if (r->pc == 0x00000A86u) return 0;
L_068A52:
    r->d[0] = set_word(r->d[0], 0xFF80u);                           /* 0x068A52 move.w #$ff80, d0 */
    r->d[1] = set_word(r->d[1], 0x0003u);                           /* 0x068A56 move.w #$3, d1 */
    if (call(m, r, 0x00068A60u, Kk_05C6D8) < 0) return -1;          /* 0x068A5A jsr $5c6d8.l */
    if (r->pc == 0x00000A86u) return 0;
L_068A60:
    if (enter(m, r, 0x00068A64u, 0x0006AB44u, Kk_06AB44) < 0) return -1; /* 0x068A60 jsr $6ab44(pc) */
    if (r->pc == 0x00000A86u) return 0;
L_068A64:
    if (enter(m, r, 0x00068A6Au, 0x0006AABCu, Kk_06AABC) < 0) return -1; /* 0x068A64 jsr $6aabc.l */
    if (r->pc == 0x00000A86u) return 0;
L_068A6A:
    if (spawn(m, r, 0x00064074u, 0x002Bu, 0x00068A78u) < 0) return -1; /* 0x068A6A..0x068A78 move.l #$64074, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
L_068A7A:
    return yield(m, r, 0x0001u, 0x00068A82u);                       /* 0x068A7A..0x068A7E move.w #$1, -(a7) ; jsr $a86.w */
L_068A82:
    r->a[7] += 2u;                                                  /* 0x068A82 addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x67C2u) & 0x20u) != 0u) goto L_068A7A;        /* 0x068A84..0x068A8A btst.b #$5, $67c2(a5) ; bne.b $68a7a */
    push_word(m, r, 0x002Bu);                                       /* 0x068A8C move.w #$2b, -(a7) */
    if (call(m, r, 0x00068A94u, Kk_000B56) < 0) return -1;          /* 0x068A90 jsr $b56.w */
    r->a[7] += 2u;                                                  /* 0x068A94 addq.l #$2, a7 */
    push_word(m, r, 0x0064u);                                       /* 0x068A96 move.w #$64, -(a7) */
    if (call(m, r, 0x00068A9Eu, Kk_000B56) < 0) return -1;          /* 0x068A9A jsr $b56.w */
    r->a[7] += 2u;                                                  /* 0x068A9E addq.l #$2, a7 */
    return yield(m, r, 0x0001u, 0x00068AA8u);                       /* 0x068AA0..0x068AA4 move.w #$1, -(a7) ; jsr $a86.w */
L_068AA8:
    r->a[7] += 2u;                                                  /* 0x068AA8 addq.l #$2, a7 */
    r->a[0] = 0x000669D8u;                                          /* 0x068AAA lea.l $669d8.l, a0 */
    r->d[0] = 0x03A0001Fu;                                          /* 0x068AB0 move.l #$3a0001f, d0 */
    if (call(m, r, 0x00068ABCu, Kk_0027FA) < 0) return -1;          /* 0x068AB6 jsr $27fa.l */
    r->a[0] = 0x000655B4u;                                          /* 0x068ABC lea.l $655b4.l, a0 */
    r->d[0] = set_word(r->d[0], 0x8002u);                           /* 0x068AC2 move.w #$8002, d0 */
    if (call(m, r, 0x00068ACCu, Kk_065640) < 0) return -1;          /* 0x068AC6 jsr $65640.l */
    r->d[0] = 0x00000017u;                                          /* 0x068ACC moveq #$17, d0 */
    if (enter(m, r, 0x00068AD4u, 0x0006570Au, Kk_06570A) < 0) return -1; /* 0x068ACE jsr $6570a.l */
    r->d[0] = 0x000D0082u;                                          /* 0x068AD4 move.l #$d0082, d0 */
    if (call(m, r, 0x00068AE0u, Kk_05FB48) < 0) return -1;          /* 0x068ADA jsr $5fb48.l */
    r->d[0] = 0x000E0083u;                                          /* 0x068AE0 move.l #$e0083, d0 */
    if (call(m, r, 0x00068AECu, Kk_05FB48) < 0) return -1;          /* 0x068AE6 jsr $5fb48.l */
    r->d[0] = 0x000F0085u;                                          /* 0x068AEC move.l #$f0085, d0 */
    if (call(m, r, 0x00068AF8u, Kk_05FB48) < 0) return -1;          /* 0x068AF2 jsr $5fb48.l */
    wr32(m, a5 - 0x7ED4u, 0x00000000u);                             /* 0x068AF8 move.l #$0, -$7ed4(a5) */
    wr32(m, a5 - 0x7EDCu, 0x00000000u);                             /* 0x068B00 move.l #$0, -$7edc(a5) */
    if (spawn(m, r, 0x00064050u, 0x002Bu, 0x00068B16u) < 0) return -1; /* 0x068B08..0x068B16 move.l #$64050, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
    if (spawn(m, r, 0x00068BBEu, 0x002Bu, 0x00068B26u) < 0) return -1; /* 0x068B18..0x068B26 move.l #$68bbe, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
L_068B28:
    return yield(m, r, 0x0001u, 0x00068B30u);                       /* 0x068B28..0x068B2C move.w #$1, -(a7) ; jsr $a86.w */
L_068B30:
    r->a[7] += 2u;                                                  /* 0x068B30 addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x67C2u) & 0x20u) != 0u) goto L_068B28;        /* 0x068B32..0x068B38 btst.b #$5, $67c2(a5) ; bne.w $68b28 */
    if (spawn(m, r, 0x00068B72u, 0x002Bu, 0x00068B4Au) < 0) return -1; /* 0x068B3C..0x068B4A move.l #$68b72, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
    r->d[0] = set_word(r->d[0], 0xFF81u);                           /* 0x068B4C move.w #$ff81, d0 */
    r->d[1] = set_word(r->d[1], 0x0003u);                           /* 0x068B50 move.w #$3, d1 */
    if (call(m, r, 0x00068B5Au, Kk_05C6D8) < 0) return -1;          /* 0x068B54 jsr $5c6d8.l */
    if (r->pc == 0x00000A86u) return 0;                             /* start call (D0.w < 0): it never waits, only step calls can */
L_068B5A:
    if (enter(m, r, 0x00068B5Eu, 0x0006AB44u, Kk_06AB44) < 0) return -1; /* 0x068B5A jsr $6ab44(pc) */
    if (r->pc == 0x00000A86u) return 0;
L_068B5E:
    wr8(m, a5 + 0x6A62u, (uint8_t)(rd8(m, a5 + 0x6A62u) | 0x01u));  /* 0x068B5E bset.b #$0, $6a62(a5) */
    return yield(m, r, 0x000Au, 0x00068B6Cu);                       /* 0x068B64..0x068B68 move.w #$a, -(a7) ; jsr $a86.w */
L_068B6C:
    r->a[7] += 2u; { r->pc = 0x0006AB12u; return Kk_06AB12(m, r); } /* 0x068B6C addq.l #$2, a7 ; 0x068B6E bra.w $6ab12 */
L_068B72:
    r->d[1] = set_word(r->d[1], 0xFFFFu);                           /* 0x068B72 move.w #$ffff, d1 */
    push_long(m, r, 0x00068B7Au); goto L_068C5A;                    /* 0x068B76 jsr $68c5a(pc) */
L_068B7A:
    r->d[1] = set_word(r->d[1], 0xFFFFu);                           /* 0x068B7A move.w #$ffff, d1 */
    push_long(m, r, 0x00068B82u); goto L_068C6C;                    /* 0x068B7E jsr $68c6c(pc) */
L_068B82:
    return yield(m, r, 0x0001u, 0x00068B8Au);                       /* 0x068B82..0x068B86 move.w #$1, -(a7) ; jsr $a86.w */
L_068B8A:
    r->a[7] += 2u;                                                  /* 0x068B8A addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x6A62u) & 0x01u) == 0u) goto L_068B72;        /* 0x068B8C..0x068B92 btst.b #$0, $6a62(a5) ; beq.b $68b72 */
L_068B94:
    r->d[1] = set_word(r->d[1], 0x0000u);                           /* 0x068B94 move.w #$0, d1 */
    r->d[4] = set_word(r->d[4], 0x0000u);                           /* 0x068B98 move.w #$0, d4 */
    r->d[0] = 0x000F0085u;                                          /* 0x068B9C move.l #$f0085, d0 */
    if (call(m, r, 0x00068BA8u, Kk_05FB8A) < 0) return -1;          /* 0x068BA2 jsr $5fb8a.l */
    r->d[1] = set_word(r->d[1], 0x0001u);                           /* 0x068BA8 move.w #$1, d1 */
    push_long(m, r, 0x00068BB0u); goto L_068C6C;                    /* 0x068BAC jsr $68c6c(pc) */
L_068BB0:
    return yield(m, r, 0x0001u, 0x00068BB8u);                       /* 0x068BB0..0x068BB4 move.w #$1, -(a7) ; jsr $a86.w */
L_068BB8:
    r->a[7] += 2u; goto L_068B94;                                   /* 0x068BB8 addq.l #$2, a7 ; 0x068BBA bra.w $68b94 */
L_068BBE:
    push_long(m, r, 0x00068BC2u); goto L_068C4C;                    /* 0x068BBE jsr $68c4c(pc) */
L_068BC2:
    return yield(m, r, 0x0001u, 0x00068BCAu);                       /* 0x068BC2..0x068BC6 move.w #$1, -(a7) ; jsr $a86.w */
L_068BCA:
    r->a[7] += 2u;                                                  /* 0x068BCA addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x6A62u) & 0x01u) == 0u) goto L_068BBE;        /* 0x068BCC..0x068BD2 btst.b #$0, $6a62(a5) ; beq.b $68bbe */
    r->d[1] = 0x00000000u;                                          /* 0x068BD4 moveq #$0, d1 */
    r->d[0] = set_word(r->d[0], 0x0009u);                           /* 0x068BD6 move.w #$9, d0 */
L_068BDA:
    push_long(m, r, r->d[0]);                                       /* 0x068BDA movem.l d0, -(a7) */
    r->d[1] = r->d[1] + 0x00038000u;                                /* 0x068BDE addi.l #$38000, d1 */
    wr32(m, a5 + 0x6782u, r->d[1]);                                 /* 0x068BE4 move.l d1, $6782(a5) */
    push_long(m, r, 0x00068BECu); goto L_068C4C;                    /* 0x068BE8 jsr $68c4c(pc) */
L_068BEC:
    wr32(m, a5 + 0x6782u, 0x00000000u);                             /* 0x068BEC move.l #$0, $6782(a5) */
    pop_long(m, r, &r->d[0]);                                       /* 0x068BF4 movem.l (a7)+, d0 */
    return yield(m, r, 0x0001u, 0x00068C00u);                       /* 0x068BF8..0x068BFC move.w #$1, -(a7) ; jsr $a86.w */
L_068C00:
    r->a[7] += 2u;                                                  /* 0x068C00 addq.l #$2, a7 */
    if (dbra(&r->d[0])) goto L_068BDA;                              /* 0x068C02 dbra d0, $68bda */
    push_long(m, r, r->d[1]);                                       /* 0x068C06 movem.l d1, -(a7) */
    if (spawn(m, r, 0x00068CBEu, 0x002Bu, 0x00068C18u) < 0) return -1; /* 0x068C0A..0x068C18 move.l #$68cbe, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
    if (spawn(m, r, 0x00068E4Eu, 0x002Bu, 0x00068C28u) < 0) return -1; /* 0x068C1A..0x068C28 move.l #$68e4e, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
    pop_long(m, r, &r->d[1]);                                       /* 0x068C2A movem.l (a7)+, d1 */
L_068C2E:
    wr32(m, a5 + 0x6782u, r->d[1]);                                 /* 0x068C2E move.l d1, $6782(a5) */
    push_long(m, r, 0x00068C36u); goto L_068C4C;                    /* 0x068C32 jsr $68c4c(pc) */
L_068C36:
    wr32(m, a5 + 0x6782u, 0x00000000u);                             /* 0x068C36 move.l #$0, $6782(a5) */
    return yield(m, r, 0x0001u, 0x00068C46u);                       /* 0x068C3E..0x068C42 move.w #$1, -(a7) ; jsr $a86.w */
L_068C46:
    r->a[7] += 2u; goto L_068C2E;                                   /* 0x068C46 addq.l #$2, a7 ; 0x068C48 bra.w $68c2e */
L_068C4C:
    r->d[0] = 0x00000000u;                                          /* 0x068C4C moveq #$0, d0 */
    r->d[4] = set_word(r->d[4], 0x000Fu);                           /* 0x068C4E move.w #$f, d4 */
    if (call(m, r, 0x00068C58u, Kk_065752) < 0) return -1;          /* 0x068C52 jsr $65752.l */
    goto RTS;                                                       /* 0x068C58 rts */
L_068C5A:
    r->d[0] = 0x000D0082u;                                          /* 0x068C5A move.l #$d0082, d0 */
    r->d[4] = set_word(r->d[4], 0x0000u);                           /* 0x068C60 move.w #$0, d4 */
    if (call(m, r, 0x00068C6Au, Kk_05FB8A) < 0) return -1;          /* 0x068C64 jsr $5fb8a.l */
    goto RTS;                                                       /* 0x068C6A rts */
L_068C6C:
    r->d[0] = 0x000E0083u;                                          /* 0x068C6C move.l #$e0083, d0 */
    r->d[4] = set_word(r->d[4], 0x0000u);                           /* 0x068C72 move.w #$0, d4 */
    if (call(m, r, 0x00068C7Cu, Kk_05FB8A) < 0) return -1;          /* 0x068C76 jsr $5fb8a.l */
    goto RTS;                                                       /* 0x068C7C rts */
L_068C7E:
    r->d[4] = set_word(r->d[4], 0x000Fu);                           /* 0x068C7E move.w #$f, d4 */
    r->d[0] = 0x00000084u;                                          /* 0x068C82 move.l #$84, d0 */
    if (call(m, r, 0x00068C8Eu, Kk_05FB8A) < 0) return -1;          /* 0x068C88 jsr $5fb8a.l */
    return yield(m, r, 0x0001u, 0x00068C96u);                       /* 0x068C8E..0x068C92 move.w #$1, -(a7) ; jsr $a86.w */
L_068C96:
    r->a[7] += 2u; goto L_068C7E;                                   /* 0x068C96 addq.l #$2, a7 ; 0x068C98 bra.w $68c7e */
L_068CBE:
    if (spawn(m, r, 0x00068D44u, 0x002Bu, 0x00068CCCu) < 0) return -1; /* 0x068CBE..0x068CCC move.l #$68d44, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
    if (spawn(m, r, 0x00068D64u, 0x002Bu, 0x00068CDCu) < 0) return -1; /* 0x068CCE..0x068CDC move.l #$68d64, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
    if (spawn(m, r, 0x00068D92u, 0x002Bu, 0x00068CECu) < 0) return -1; /* 0x068CDE..0x068CEC move.l #$68d92, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
    return yield(m, r, 0x0001u, 0x00068CF6u);                       /* 0x068CEE..0x068CF2 move.w #$1, -(a7) ; jsr $a86.w */
L_068CF6:
    r->a[7] += 2u;                                                  /* 0x068CF6 addq.l #$2, a7 */
L_068CF8:
    return yield(m, r, 0x0008u, 0x00068D00u);                       /* 0x068CF8..0x068CFC move.w #$8, -(a7) ; jsr $a86.w */
L_068D00:
    r->a[7] += 2u;                                                  /* 0x068D00 addq.l #$2, a7 */
    if (call(m, r, 0x00068D08u, sKk_001FF4) < 0) return -1;         /* 0x068D02 jsr $1ff4.l */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x0007u)); /* 0x068D08 andi.w #$7, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] << 2)); /* 0x068D0C lsl.w #$2, d0 */
    r->a[0] = rd32(m, 0x00068D24u + (uint32_t)(int32_t)(int16_t)r->d[0]); /* 0x068D0E movea.l $68d24(pc, d0.w), a0 */
    if (spawn(m, r, r->a[0], 0x002Bu, 0x00068D1Cu) < 0) return -1; else goto L_068CF8; /* 0x068D12..0x068D1C move.l a0, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 ; 0x068D1E bra.b $68cf8 */
RTS:
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;
    switch (r->pc) {                                                /* back to a caller inside this file */
    case 0x068B7Au: goto L_068B7A;
    case 0x068B82u: goto L_068B82;
    case 0x068BB0u: goto L_068BB0;
    case 0x068BC2u: goto L_068BC2;
    case 0x068BECu: goto L_068BEC;
    case 0x068C36u: goto L_068C36;
    default: return 0;
    }
}
