/* ROM 0x06956C: ending scene script (scene 0 of the table 0x066FDE), texts 0x64 to 0x69.
 * ROM 0x0697AA: swing the counter A5+0x6A48. ROM 0x0697FC: start the six debris tasks, then others at random, for ever.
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

/* DATA 0x0698C6-0x0698E5: eight task addresses, read by the movea.l at 0x0698B2 */

int Kk_06956C(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x069798u: goto L_069798;
    case 0x06969Cu: goto L_06969C;
    case 0x069676u: goto L_069676;
    case 0x069656u: goto L_069656;
    case 0x069624u: goto L_069624;
    case 0x0695EEu: goto L_0695EE;
    case 0x069638u: goto L_069638;
    case 0x06956Cu: goto L_06956C;
    case 0x069570u: goto L_069570;
    case 0x0695F2u: goto L_0695F2;
    case 0x069616u: goto L_069616;
    case 0x06962Cu: goto L_06962C;
    case 0x069644u: goto L_069644;
    case 0x069648u: goto L_069648;
    case 0x06965Au: goto L_06965A;
    case 0x069664u: goto L_069664;
    case 0x069668u: goto L_069668;
    case 0x06967Au: goto L_06967A;
    case 0x06967Eu: goto L_06967E;
    case 0x0696A0u: goto L_0696A0;
    case 0x0696A4u: goto L_0696A4;
    case 0x0696ACu: goto L_0696AC;
    case 0x069754u: goto L_069754;
    case 0x069778u: goto L_069778;
    case 0x069788u: goto L_069788;
    case 0x06979Cu: goto L_06979C;
    case 0x0697A6u: goto L_0697A6;
    case 0x0697AAu: goto L_0697AA;
    case 0x0697D4u: goto L_0697D4;
    case 0x0697ECu: goto L_0697EC;
    case 0x0697FCu: goto L_0697FC;
    case 0x06982Eu: goto L_06982E;
    case 0x069898u: goto L_069898;
    case 0x0698A2u: goto L_0698A2;
    default: return -1;
    }

L_06956C:
    if (enter(m, r, 0x00069570u, 0x0006AB30u, Kk_06AB12) < 0) return -1; /* 0x06956C jsr $6ab30(pc) */
    if (r->pc == 0x00000A86u) return 0;
L_069570:
    r->d[0] = set_word(r->d[0], 0x2367u);                           /* 0x069570 move.w #$2367, d0 */
    if (call(m, r, 0x0006957Au, sKk_048196) < 0) return -1;         /* 0x069574 jsr $48196.l */
    r->d[0] = set_word(r->d[0], 0x0003u);                           /* 0x06957A move.w #$3, d0 */
    r->d[0] = set_word(r->d[0], 0x41EFu);                           /* 0x06957E move.w #$41ef, d0 */
    if (call(m, r, 0x00069588u, Kk_04817C) < 0) return -1;          /* 0x069582 jsr $4817c.l */
    wr32(m, a5 + 0x6A48u, 0u);                                      /* 0x069588 clr.l $6a48(a5) */
    wr32(m, a5 + 0x6A4Cu, 0u);                                      /* 0x06958C clr.l $6a4c(a5) */
    wr8(m, a5 + 0x6A62u, 0u);                                       /* 0x069590 clr.b $6a62(a5) */
    wr8(m, a5 + 0x6A51u, 0u);                                       /* 0x069594 clr.b $6a51(a5) */
    wr32(m, a5 + 0x677Eu, 0x00000000u);                             /* 0x069598 move.l #$0, $677e(a5) */
    wr32(m, a5 + 0x6782u, 0x00000000u);                             /* 0x0695A0 move.l #$0, $6782(a5) */
    if (call(m, r, 0x000695AEu, Kk_05FD28) < 0) return -1;          /* 0x0695A8 jsr $5fd28.l */
    r->a[0] = 0x00065492u;                                          /* 0x0695AE lea.l $65492.l, a0 */
    r->d[0] = set_word(r->d[0], 0x8000u);                           /* 0x0695B4 move.w #$8000, d0 */
    if (call(m, r, 0x000695BEu, Kk_065640) < 0) return -1;          /* 0x0695B8 jsr $65640.l */
    r->d[0] = set_word(r->d[0], 0x8001u);                           /* 0x0695BE move.w #$8001, d0 */
    if (call(m, r, 0x000695C8u, Kk_065640) < 0) return -1;          /* 0x0695C2 jsr $65640.l */
    r->d[0] = 0x00000006u;                                          /* 0x0695C8 moveq #$6, d0 */
    if (enter(m, r, 0x000695D0u, 0x0006570Au, Kk_06570A) < 0) return -1; /* 0x0695CA jsr $6570a.l */
    if (spawn(m, r, 0x000699DAu, 0x002Bu, 0x000695DEu) < 0) return -1; /* 0x0695D0..0x0695DE move.l #$699da, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
    r->d[0] = set_word(r->d[0], 0xFF64u);                           /* 0x0695E0 move.w #$ff64, d0 */
    r->d[1] = set_word(r->d[1], 0x0003u);                           /* 0x0695E4 move.w #$3, d1 */
    if (call(m, r, 0x000695EEu, Kk_05C6D8) < 0) return -1;          /* 0x0695E8 jsr $5c6d8.l */
    if (r->pc == 0x00000A86u) return 0;
L_0695EE:
    if (enter(m, r, 0x000695F2u, 0x0006AB44u, Kk_06AB44) < 0) return -1; /* 0x0695EE jsr $6ab44(pc) */
    if (r->pc == 0x00000A86u) return 0;
L_0695F2:
    if (spawn(m, r, 0x0006A956u, 0x0064u, 0x00069600u) < 0) return -1; /* 0x0695F2..0x069600 move.l #$6a956, -(a7) ; move.w #$64, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
    if (spawn(m, r, 0x000697FCu, 0x002Bu, 0x00069610u) < 0) return -1; /* 0x069602..0x069610 move.l #$697fc, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
    if (enter(m, r, 0x00069616u, 0x0006AABCu, Kk_06AABC) < 0) return -1; /* 0x069612 jsr $6aabc(pc) */
    if (r->pc == 0x00000A86u) return 0;
L_069616:
    r->d[0] = set_word(r->d[0], 0xFF65u);                           /* 0x069616 move.w #$ff65, d0 */
    r->d[1] = set_word(r->d[1], 0x0003u);                           /* 0x06961A move.w #$3, d1 */
    if (call(m, r, 0x00069624u, Kk_05C6D8) < 0) return -1;          /* 0x06961E jsr $5c6d8.l */
    if (r->pc == 0x00000A86u) return 0;                             /* start call (D0.w < 0): it never waits, only step calls can */
L_069624:
    return yield(m, r, 0x0001u, 0x0006962Cu);                       /* 0x069624..0x069628 move.w #$1, -(a7) ; jsr $a86.w */
L_06962C:
    r->a[7] += 2u;                                                  /* 0x06962C addq.l #$2, a7 */
    r->d[0] = set_word(r->d[0], 0x0065u);                           /* 0x06962E move.w #$65, d0 */
    r->pc = 0x05C6D8u;
    if (call(m, r, 0x00069638u, Kk_05C6D8) < 0) return -1;          /* 0x069632 jsr $5c6d8.l */
    if (r->pc == 0x00000A86u) return 0;                              /* yielded inside the callee: the task goes on at 0x069638 */
L_069638:
    if ((rd8(m, a5 + 0x67C2u) & 0x20u) != 0u) goto L_069624;        /* 0x069638..0x06963E btst.b #$5, $67c2(a5) ; bne.b $69624 */
    if (enter(m, r, 0x00069644u, 0x0006AB44u, Kk_06AB44) < 0) return -1; /* 0x069640 jsr $6ab44(pc) */
    if (r->pc == 0x00000A86u) return 0;
L_069644:
    if (enter(m, r, 0x00069648u, 0x0006AABCu, Kk_06AABC) < 0) return -1; /* 0x069644 jsr $6aabc(pc) */
    if (r->pc == 0x00000A86u) return 0;
L_069648:
    r->d[0] = set_word(r->d[0], 0xFF66u);                           /* 0x069648 move.w #$ff66, d0 */
    r->d[1] = set_word(r->d[1], 0x0003u);                           /* 0x06964C move.w #$3, d1 */
    if (call(m, r, 0x00069656u, Kk_05C6D8) < 0) return -1;          /* 0x069650 jsr $5c6d8.l */
    if (r->pc == 0x00000A86u) return 0;                             /* start call (D0.w < 0): it never waits, only step calls can */
L_069656:
    if (enter(m, r, 0x0006965Au, 0x0006AB72u, Kk_06AB44) < 0) return -1; /* 0x069656 jsr $6ab72(pc) */
    if (r->pc == 0x00000A86u) return 0;
L_06965A:
    wr8(m, a5 + 0x67C2u, (uint8_t)(rd8(m, a5 + 0x67C2u) | 0x08u));  /* 0x06965A bset.b #$3, $67c2(a5) */
    if (enter(m, r, 0x00069664u, 0x0006AB44u, Kk_06AB44) < 0) return -1; /* 0x069660 jsr $6ab44(pc) */
    if (r->pc == 0x00000A86u) return 0;
L_069664:
    if (enter(m, r, 0x00069668u, 0x0006AABCu, Kk_06AABC) < 0) return -1; /* 0x069664 jsr $6aabc(pc) */
    if (r->pc == 0x00000A86u) return 0;
L_069668:
    r->d[0] = set_word(r->d[0], 0xFF67u);                           /* 0x069668 move.w #$ff67, d0 */
    r->d[1] = set_word(r->d[1], 0x0003u);                           /* 0x06966C move.w #$3, d1 */
    if (call(m, r, 0x00069676u, Kk_05C6D8) < 0) return -1;          /* 0x069670 jsr $5c6d8.l */
    if (r->pc == 0x00000A86u) return 0;                             /* start call (D0.w < 0): it never waits, only step calls can */
L_069676:
    if (enter(m, r, 0x0006967Au, 0x0006AB44u, Kk_06AB44) < 0) return -1; /* 0x069676 jsr $6ab44(pc) */
    if (r->pc == 0x00000A86u) return 0;
L_06967A:
    if (enter(m, r, 0x0006967Eu, 0x0006AABCu, Kk_06AABC) < 0) return -1; /* 0x06967A jsr $6aabc(pc) */
    if (r->pc == 0x00000A86u) return 0;
L_06967E:
    if (spawn(m, r, 0x0006A5C6u, 0x002Bu, 0x0006968Cu) < 0) return -1; /* 0x06967E..0x06968C move.l #$6a5c6, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
    r->d[0] = set_word(r->d[0], 0xFF68u);                           /* 0x06968E move.w #$ff68, d0 */
    r->d[1] = set_word(r->d[1], 0x0003u);                           /* 0x069692 move.w #$3, d1 */
    if (call(m, r, 0x0006969Cu, Kk_05C6D8) < 0) return -1;          /* 0x069696 jsr $5c6d8.l */
    if (r->pc == 0x00000A86u) return 0;
L_06969C:
    if (enter(m, r, 0x000696A0u, 0x0006AB44u, Kk_06AB44) < 0) return -1; /* 0x06969C jsr $6ab44(pc) */
    if (r->pc == 0x00000A86u) return 0;
L_0696A0:
    if (enter(m, r, 0x000696A4u, 0x0006AABCu, Kk_06AABC) < 0) return -1; /* 0x0696A0 jsr $6aabc(pc) */
    if (r->pc == 0x00000A86u) return 0;
L_0696A4:
    return yield(m, r, 0x0020u, 0x000696ACu);                       /* 0x0696A4..0x0696A8 move.w #$20, -(a7) ; jsr $a86.w */
L_0696AC:
    r->a[7] += 2u;                                                  /* 0x0696AC addq.l #$2, a7 */
    push_word(m, r, 0x002Bu);                                       /* 0x0696AE move.w #$2b, -(a7) */
    if (call(m, r, 0x000696B6u, Kk_000B56) < 0) return -1;          /* 0x0696B2 jsr $b56.w */
    r->a[7] += 2u;                                                  /* 0x0696B6 addq.l #$2, a7 */
    if (call(m, r, 0x000696BEu, sKk_0024FE) < 0) return -1;         /* 0x0696B8 jsr $24fe.l */
    wr32(m, a5 + 0x6A48u, 0x00000000u);                             /* 0x0696BE move.l #$0, $6a48(a5) */
    wr16(m, a5 - 0x7EE4u, 0xFFF0u);                                 /* 0x0696C6 move.w #$fff0, -$7ee4(a5) */
    wr16(m, a5 + 0x677Eu, 0x0010u);                                 /* 0x0696CC move.w #$10, $677e(a5) */
    r->a[0] = 0x00065492u;                                          /* 0x0696D2 lea.l $65492.l, a0 */
    r->d[0] = set_word(r->d[0], 0x0002u);                           /* 0x0696D8 move.w #$2, d0 */
    if (call(m, r, 0x000696E2u, Kk_065640) < 0) return -1;          /* 0x0696DC jsr $65640.l */
    r->d[0] = 0x00000000u;                                          /* 0x0696E2 moveq #$0, d0 */
    if (enter(m, r, 0x000696EAu, 0x0006570Au, Kk_06570A) < 0) return -1; /* 0x0696E4 jsr $6570a.l */
    r->d[0] = 0x00000101u;                                          /* 0x0696EA move.l #$101, d0 */
    if (enter(m, r, 0x000696F6u, 0x0006570Au, Kk_06570A) < 0) return -1; /* 0x0696F0 jsr $6570a.l */
    r->d[0] = 0x00000202u;                                          /* 0x0696F6 move.l #$202, d0 */
    if (enter(m, r, 0x00069702u, 0x0006570Au, Kk_06570A) < 0) return -1; /* 0x0696FC jsr $6570a.l */
    if (spawn(m, r, 0x00069AC8u, 0x002Bu, 0x00069710u) < 0) return -1; /* 0x069702..0x069710 move.l #$69ac8, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
    if (spawn(m, r, 0x00069A36u, 0x002Bu, 0x00069720u) < 0) return -1; /* 0x069712..0x069720 move.l #$69a36, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
    if (spawn(m, r, 0x00069A62u, 0x002Bu, 0x00069730u) < 0) return -1; /* 0x069722..0x069730 move.l #$69a62, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
    wr8(m, a5 + 0x67C2u, (uint8_t)(rd8(m, a5 + 0x67C2u) & ~0x08u)); /* 0x069732 bclr.b #$3, $67c2(a5) */
    wr8(m, a5 + 0x6A51u, (uint8_t)(rd8(m, a5 + 0x6A51u) + 0x01u));  /* 0x069738 addq.b #$1, $6a51(a5) */
    if (spawn(m, r, 0x00064050u, 0x002Bu, 0x0006974Au) < 0) return -1; /* 0x06973C..0x06974A move.l #$64050, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
L_06974C:
    return yield(m, r, 0x0001u, 0x00069754u);                       /* 0x06974C..0x069750 move.w #$1, -(a7) ; jsr $a86.w */
L_069754:
    r->a[7] += 2u;                                                  /* 0x069754 addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x67C2u) & 0x20u) != 0u) goto L_06974C;        /* 0x069756..0x06975C btst.b #$5, $67c2(a5) ; bne.w $6974c */
L_069760:
    wr32(m, a5 - 0x7EE4u, rd32(m, a5 - 0x7EE4u) + 0x00004000u);     /* 0x069760 addi.l #$4000, -$7ee4(a5) */
    wr32(m, a5 + 0x677Eu, rd32(m, a5 + 0x677Eu) - 0x00004000u);     /* 0x069768 subi.l #$4000, $677e(a5) */
    return yield(m, r, 0x0001u, 0x00069778u);                       /* 0x069770..0x069774 move.w #$1, -(a7) ; jsr $a86.w */
L_069778:
    r->a[7] += 2u;                                                  /* 0x069778 addq.l #$2, a7 */
    if ((int16_t)rd16(m, a5 - 0x7EE4u) < 0) goto L_069760;          /* 0x06977A..0x06977E tst.w -$7ee4(a5) ; bmi.b $69760 */
    return yield(m, r, 0x0040u, 0x00069788u);                       /* 0x069780..0x069784 move.w #$40, -(a7) ; jsr $a86.w */
L_069788:
    r->a[7] += 2u;                                                  /* 0x069788 addq.l #$2, a7 */
    r->d[0] = set_word(r->d[0], 0xFF69u);                           /* 0x06978A move.w #$ff69, d0 */
    r->d[1] = set_word(r->d[1], 0x0003u);                           /* 0x06978E move.w #$3, d1 */
    if (call(m, r, 0x00069798u, Kk_05C6D8) < 0) return -1;          /* 0x069792 jsr $5c6d8.l */
    if (r->pc == 0x00000A86u) return 0;
L_069798:
    if (enter(m, r, 0x0006979Cu, 0x0006AB72u, Kk_06AB44) < 0) return -1; /* 0x069798 jsr $6ab72(pc) */
    if (r->pc == 0x00000A86u) return 0;
L_06979C:
    wr8(m, a5 + 0x67C2u, (uint8_t)(rd8(m, a5 + 0x67C2u) | 0x08u));  /* 0x06979C bset.b #$3, $67c2(a5) */
    if (enter(m, r, 0x000697A6u, 0x0006AB44u, Kk_06AB44) < 0) return -1; /* 0x0697A2 jsr $6ab44(pc) */
    if (r->pc == 0x00000A86u) return 0;
L_0697A6:
    { r->pc = 0x0006AB12u; return Kk_06AB12(m, r); }                /* 0x0697A6 bra.w $6ab12 */
L_0697AA:
    wr32(m, a5 + 0x6A4Cu, 0x00010000u);                             /* 0x0697AA move.l #$10000, $6a4c(a5) */
    r->d[0] = 0x00014000u;                                          /* 0x0697B2 move.l #$14000, d0 */
    r->d[1] = 0x00000000u;                                          /* 0x0697B8 moveq #$0, d1 */
    wr32(m, a5 + 0x6A48u, 0x00000000u);                             /* 0x0697BA move.l #$0, $6a48(a5) */
    r->d[1] = 0x00004000u;                                          /* 0x0697C2 move.l #$4000, d1 */
L_0697C8:
    wr32(m, a5 + 0x6A48u, r->d[0]);                                 /* 0x0697C8 move.l d0, $6a48(a5) */
    return yield(m, r, 0x0001u, 0x000697D4u);                       /* 0x0697CC..0x0697D0 move.w #$1, -(a7) ; jsr $a86.w */
L_0697D4:
    r->a[7] += 2u;                                                  /* 0x0697D4 addq.l #$2, a7 */
    r->d[0] = r->d[0] - r->d[1];                                    /* 0x0697D6 sub.l d1, d0 */
    if ((int32_t)r->d[0] >= 0) goto L_0697C8;                       /* 0x0697D8 bpl.b $697c8 */
    r->d[0] = 0xFFFEC000u;                                          /* 0x0697DA move.l #$fffec000, d0 */
L_0697E0:
    wr32(m, a5 + 0x6A48u, r->d[0]);                                 /* 0x0697E0 move.l d0, $6a48(a5) */
    return yield(m, r, 0x0001u, 0x000697ECu);                       /* 0x0697E4..0x0697E8 move.w #$1, -(a7) ; jsr $a86.w */
L_0697EC:
    r->a[7] += 2u;                                                  /* 0x0697EC addq.l #$2, a7 */
    r->d[0] = r->d[0] + r->d[1];                                    /* 0x0697EE add.l d1, d0 */
    if ((int64_t)(int32_t)(r->d[0] - r->d[1]) + (int32_t)r->d[1] <= 0) goto L_0697E0;                       /* 0x0697F0 ble.b $697e0 */
    r->d[0] = 0x00014000u; goto L_0697C8;                           /* 0x0697F2 move.l #$14000, d0 ; 0x0697F8 bra.w $697c8 */
L_0697FC:
    r->d[0] = 0x00000107u;                                          /* 0x0697FC move.l #$107, d0 */
    r->d[1] = set_word(r->d[1], 0x0005u);                           /* 0x069802 move.w #$5, d1 */
L_069806:
    if (enter(m, r, 0x0006980Cu, 0x0006570Au, Kk_06570A) < 0) return -1; /* 0x069806 jsr $6570a.l */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0101u)); /* 0x06980C addi.w #$101, d0 */
    r->a[0] += 4u;                                                  /* 0x069810 addq.w #$4, a0 */
    if (dbra(&r->d[1])) goto L_069806;                              /* 0x069812 dbra d1, $69806 */
    if (spawn(m, r, 0x000697AAu, 0x002Bu, 0x00069824u) < 0) return -1; /* 0x069816..0x069824 move.l #$697aa, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
    return yield(m, r, 0x0001u, 0x0006982Eu);                       /* 0x069826..0x06982A move.w #$1, -(a7) ; jsr $a86.w */
L_06982E:
    r->a[7] += 2u;                                                  /* 0x06982E addq.l #$2, a7 */
    if (spawn(m, r, 0x000698E6u, 0x002Bu, 0x0006983Eu) < 0) return -1; /* 0x069830..0x06983E move.l #$698e6, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
    if (spawn(m, r, 0x000698F0u, 0x002Bu, 0x0006984Eu) < 0) return -1; /* 0x069840..0x06984E move.l #$698f0, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
    if (spawn(m, r, 0x000698FAu, 0x002Bu, 0x0006985Eu) < 0) return -1; /* 0x069850..0x06985E move.l #$698fa, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
    if (spawn(m, r, 0x00069904u, 0x002Bu, 0x0006986Eu) < 0) return -1; /* 0x069860..0x06986E move.l #$69904, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
    if (spawn(m, r, 0x0006990Eu, 0x002Bu, 0x0006987Eu) < 0) return -1; /* 0x069870..0x06987E move.l #$6990e, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
    if (spawn(m, r, 0x00069918u, 0x002Bu, 0x0006988Eu) < 0) return -1; /* 0x069880..0x06988E move.l #$69918, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
    return yield(m, r, 0x0001u, 0x00069898u);                       /* 0x069890..0x069894 move.w #$1, -(a7) ; jsr $a86.w */
L_069898:
    r->a[7] += 2u;                                                  /* 0x069898 addq.l #$2, a7 */
L_06989A:
    return yield(m, r, 0x0010u, 0x000698A2u);                       /* 0x06989A..0x06989E move.w #$10, -(a7) ; jsr $a86.w */
L_0698A2:
    r->a[7] += 2u;                                                  /* 0x0698A2 addq.l #$2, a7 */
    if (call(m, r, 0x000698AAu, sKk_001FF4) < 0) return -1;         /* 0x0698A4 jsr $1ff4.l */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x0007u)); /* 0x0698AA andi.w #$7, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[0])); /* 0x0698AE add.w d0, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[0])); /* 0x0698B0 add.w d0, d0 */
    r->a[0] = rd32(m, 0x000698C6u + (uint32_t)(int32_t)(int16_t)r->d[0]); /* 0x0698B2 movea.l $698c6(pc, d0.w), a0 */
    if (spawn(m, r, r->a[0], 0x002Bu, 0x000698C0u) < 0) return -1; else goto L_06989A; /* 0x0698B6..0x0698C0 move.l a0, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 ; 0x0698C2 bra.w $6989a */
}
