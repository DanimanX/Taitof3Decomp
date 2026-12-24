/* ROM 0x067500: task of scene 0x067012: shake up and down with 0x0673A0.
 * ROM 0x067570 and 0x0679F6: ending scene scripts (scenes 4 and 5 of the table 0x066FDE); the other entries are the tasks they start:
 * layer scrolls (0x06783E, 0x06785C, 0x067884, 0x0678A0), layer zooms (0x06794E, 0x0679A2), sprites and shakes.
 * ROM 0x067D9C: ending scene script (scene 3); it ends in kk_06804A.c.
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

int Kk_067500(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x067FBAu: goto L_067FBA;
    case 0x067E38u: goto L_067E38;
    case 0x067B0Cu: goto L_067B0C;
    case 0x067A60u: goto L_067A60;
    case 0x067836u: goto L_067836;
    case 0x0677BEu: goto L_0677BE;
    case 0x0676BEu: goto L_0676BE;
    case 0x067676u: goto L_067676;
    case 0x067620u: goto L_067620;
    case 0x067D52u: goto L_067D52;
    case 0x067D60u: goto L_067D60;
    case 0x067F1Eu: goto L_067F1E;
    case 0x0028A0u: goto L_0028A0;
    case 0x067500u: goto L_067500;
    case 0x067530u: goto L_067530;
    case 0x067566u: goto L_067566;
    case 0x067570u: goto L_067570;
    case 0x067578u: goto L_067578;
    case 0x067624u: goto L_067624;
    case 0x067628u: goto L_067628;
    case 0x06767Au: goto L_06767A;
    case 0x067684u: goto L_067684;
    case 0x06769Cu: goto L_06769C;
    case 0x067756u: goto L_067756;
    case 0x067766u: goto L_067766;
    case 0x06777Au: goto L_06777A;
    case 0x067792u: goto L_067792;
    case 0x0677AEu: goto L_0677AE;
    case 0x067814u: goto L_067814;
    case 0x067824u: goto L_067824;
    case 0x067828u: goto L_067828;
    case 0x06783Au: goto L_06783A;
    case 0x06783Eu: goto L_06783E;
    case 0x06784Eu: goto L_06784E;
    case 0x06785Cu: goto L_06785C;
    case 0x067874u: goto L_067874;
    case 0x067884u: goto L_067884;
    case 0x067894u: goto L_067894;
    case 0x0678A0u: goto L_0678A0;
    case 0x0678B0u: goto L_0678B0;
    case 0x0678BEu: goto L_0678BE;
    case 0x067910u: goto L_067910;
    case 0x067916u: goto L_067916;
    case 0x06792Eu: goto L_06792E;
    case 0x067934u: goto L_067934;
    case 0x067948u: goto L_067948;
    case 0x06794Eu: goto L_06794E;
    case 0x067956u: goto L_067956;
    case 0x067966u: goto L_067966;
    case 0x0679A2u: goto L_0679A2;
    case 0x0679AAu: goto L_0679AA;
    case 0x0679BAu: goto L_0679BA;
    case 0x0679F6u: goto L_0679F6;
    case 0x067A3Cu: goto L_067A3C;
    case 0x067AA4u: goto L_067AA4;
    case 0x067ACAu: goto L_067ACA;
    case 0x067ACEu: goto L_067ACE;
    case 0x067AD2u: goto L_067AD2;
    case 0x067AEAu: goto L_067AEA;
    case 0x067B9Eu: goto L_067B9E;
    case 0x067BB4u: goto L_067BB4;
    case 0x067BB8u: goto L_067BB8;
    case 0x067BC8u: goto L_067BC8;
    case 0x067BD6u: goto L_067BD6;
    case 0x067BECu: goto L_067BEC;
    case 0x067BFAu: goto L_067BFA;
    case 0x067C04u: goto L_067C04;
    case 0x067C08u: goto L_067C08;
    case 0x067C10u: goto L_067C10;
    case 0x067C52u: goto L_067C52;
    case 0x067C70u: goto L_067C70;
    case 0x067C8Eu: goto L_067C8E;
    case 0x067D00u: goto L_067D00;
    case 0x067D24u: goto L_067D24;
    case 0x067D34u: goto L_067D34;
    case 0x067D44u: goto L_067D44;
    case 0x067D64u: goto L_067D64;
    case 0x067D94u: goto L_067D94;
    case 0x067D9Cu: goto L_067D9C;
    case 0x067DF4u: goto L_067DF4;
    case 0x067E28u: goto L_067E28;
    case 0x067E78u: goto L_067E78;
    case 0x067E7Cu: goto L_067E7C;
    case 0x067E80u: goto L_067E80;
    case 0x067E98u: goto L_067E98;
    case 0x067F66u: goto L_067F66;
    case 0x067FA0u: goto L_067FA0;
    case 0x067FBEu: goto L_067FBE;
    case 0x067FD2u: goto L_067FD2;
    case 0x067FEAu: goto L_067FEA;
    default: return -1;
    }

L_067500:
    r->d[0] = set_word(r->d[0], 0x0007u);                           /* 0x067500 move.w #$7, d0 */
    wr32(m, a5 + 0x6A48u, 0u);                                      /* 0x067504 clr.l $6a48(a5) */
L_067508:
    push_long(m, r, r->d[0]);                                       /* 0x067508 movem.l d0, -(a7) */
    wr32(m, a5 + 0x6A48u, rd32(m, a5 + 0x6A48u) + 0x00002000u);     /* 0x06750C addi.l #$2000, $6a48(a5) */
    wr16(m, a5 + 0x677Eu, rd16(m, a5 + 0x6A48u));                   /* 0x067514 move.w $6a48(a5), $677e(a5) */
    if (enter(m, r, 0x0006751Eu, 0x000673A0u, Kk_067012) < 0) return -1; /* 0x06751A jsr $673a0(pc) */
    if (r->pc == 0x00000A86u) return 0;                             /* shake step 0x0673A0: it never waits */
    pop_long(m, r, &r->d[0]);                                       /* 0x06751E movem.l (a7)+, d0 */
    wr16(m, a5 + 0x677Eu, 0x0000u);                                 /* 0x067522 move.w #$0, $677e(a5) */
    return yield(m, r, 0x0001u, 0x00067530u);                       /* 0x067528..0x06752C move.w #$1, -(a7) ; jsr $a86.w */
L_067530:
    r->a[7] += 2u;                                                  /* 0x067530 addq.l #$2, a7 */
    if (dbra(&r->d[0])) goto L_067508;                              /* 0x067532 dbra d0, $67508 */
    r->d[0] = set_word(r->d[0], 0x0007u);                           /* 0x067536 move.w #$7, d0 */
    wr32(m, a5 + 0x6A48u, 0u);                                      /* 0x06753A clr.l $6a48(a5) */
L_06753E:
    push_long(m, r, r->d[0]);                                       /* 0x06753E movem.l d0, -(a7) */
    wr32(m, a5 + 0x6A48u, rd32(m, a5 + 0x6A48u) - 0x00002000u);     /* 0x067542 subi.l #$2000, $6a48(a5) */
    wr16(m, a5 + 0x677Eu, rd16(m, a5 + 0x6A48u));                   /* 0x06754A move.w $6a48(a5), $677e(a5) */
    if (enter(m, r, 0x00067554u, 0x000673A0u, Kk_067012) < 0) return -1; /* 0x067550 jsr $673a0(pc) */
    if (r->pc == 0x00000A86u) return 0;                             /* shake step 0x0673A0: it never waits */
    pop_long(m, r, &r->d[0]);                                       /* 0x067554 movem.l (a7)+, d0 */
    wr16(m, a5 + 0x677Eu, 0x0000u);                                 /* 0x067558 move.w #$0, $677e(a5) */
    return yield(m, r, 0x0001u, 0x00067566u);                       /* 0x06755E..0x067562 move.w #$1, -(a7) ; jsr $a86.w */
L_067566:
    r->a[7] += 2u;                                                  /* 0x067566 addq.l #$2, a7 */
    if (dbra(&r->d[0])) goto L_06753E; else goto L_067500;          /* 0x067568..0x06756C dbra d0, $6753e ; bra.w $67500 */
L_067570:
    wr8(m, a5 + 0x6A51u, 0u);                                       /* 0x067570 clr.b $6a51(a5) */
    if (enter(m, r, 0x00067578u, 0x0006AB30u, Kk_06AB12) < 0) return -1; /* 0x067574 jsr $6ab30(pc) */
    if (r->pc == 0x00000A86u) return 0;
L_067578:
    r->d[0] = set_word(r->d[0], 0x2467u);                           /* 0x067578 move.w #$2467, d0 */
    if (call(m, r, 0x00067582u, sKk_048196) < 0) return -1;         /* 0x06757C jsr $48196.l */
    r->d[0] = set_word(r->d[0], 0x51E3u);                           /* 0x067582 move.w #$51e3, d0 */
    if (call(m, r, 0x0006758Cu, Kk_04817C) < 0) return -1;          /* 0x067586 jsr $4817c.l */
    wr32(m, a5 + 0x6A48u, 0x0000C000u);                             /* 0x06758C move.l #$c000, $6a48(a5) */
    wr32(m, a5 + 0x6A4Cu, 0u);                                      /* 0x067594 clr.l $6a4c(a5) */
    wr8(m, a5 + 0x6A62u, 0u);                                       /* 0x067598 clr.b $6a62(a5) */
    wr8(m, a5 + 0x6A51u, 0u);                                       /* 0x06759C clr.b $6a51(a5) */
    wr32(m, a5 + 0x677Eu, 0x00000000u);                             /* 0x0675A0 move.l #$0, $677e(a5) */
    wr32(m, a5 + 0x6782u, 0x00000000u);                             /* 0x0675A8 move.l #$0, $6782(a5) */
    r->a[0] = 0x0006551Eu;                                          /* 0x0675B0 lea.l $6551e.l, a0 */
    r->d[0] = set_word(r->d[0], 0x0000u);                           /* 0x0675B6 move.w #$0, d0 */
    if (call(m, r, 0x000675C0u, Kk_065640) < 0) return -1;          /* 0x0675BA jsr $65640.l */
    r->d[0] = set_word(r->d[0], 0x0001u);                           /* 0x0675C0 move.w #$1, d0 */
    if (call(m, r, 0x000675CAu, Kk_065640) < 0) return -1;          /* 0x0675C4 jsr $65640.l */
    wr16(m, a5 - 0x7EE4u, 0xFFE0u);                                 /* 0x0675CA move.w #$ffe0, -$7ee4(a5) */
    wr16(m, a5 + 0x677Eu, 0x0000u);                                 /* 0x0675D0 move.w #$0, $677e(a5) */
    wr16(m, a5 + 0x6782u, 0x0000u);                                 /* 0x0675D6 move.w #$0, $6782(a5) */
    r->d[0] = 0x00000061u;                                          /* 0x0675DC moveq #$61, d0 */
    r->d[1] = set_byte(r->d[1], 0xFFu);                             /* 0x0675DE move.b #$ff, d1 */
    if (call(m, r, 0x000675E8u, Kk_05FB48) < 0) return -1;          /* 0x0675E2 jsr $5fb48.l */
    r->d[0] = 0x00010062u;                                          /* 0x0675E8 move.l #$10062, d0 */
    r->d[1] = set_byte(r->d[1], 0xFFu);                             /* 0x0675EE move.b #$ff, d1 */
    if (call(m, r, 0x000675F8u, Kk_05FB48) < 0) return -1;          /* 0x0675F2 jsr $5fb48.l */
    r->d[0] = 0x00020063u;                                          /* 0x0675F8 move.l #$20063, d0 */
    r->d[1] = set_byte(r->d[1], 0xFFu);                             /* 0x0675FE move.b #$ff, d1 */
    if (call(m, r, 0x00067608u, Kk_05FB48) < 0) return -1;          /* 0x067602 jsr $5fb48.l */
    r->d[0] = set_word(r->d[0], 0x0003u);                           /* 0x067608 move.w #$3, d0 */
    if (call(m, r, 0x00067612u, Kk_05FD28) < 0) return -1;          /* 0x06760C jsr $5fd28.l */
    r->d[0] = set_word(r->d[0], 0xFF77u);                           /* 0x067612 move.w #$ff77, d0 */
    r->d[1] = set_word(r->d[1], 0x0003u);                           /* 0x067616 move.w #$3, d1 */
    if (call(m, r, 0x00067620u, Kk_05C6D8) < 0) return -1;          /* 0x06761A jsr $5c6d8.l */
    if (r->pc == 0x00000A86u) return 0;
L_067620:
    if (enter(m, r, 0x00067624u, 0x0006AB44u, Kk_06AB44) < 0) return -1; /* 0x067620 jsr $6ab44(pc) */
    if (r->pc == 0x00000A86u) return 0;
L_067624:
    if (enter(m, r, 0x00067628u, 0x0006AABCu, Kk_06AABC) < 0) return -1; /* 0x067624 jsr $6aabc(pc) */
    if (r->pc == 0x00000A86u) return 0;
L_067628:
    if (spawn(m, r, 0x0006A980u, 0x0064u, 0x00067636u) < 0) return -1; /* 0x067628..0x067636 move.l #$6a980, -(a7) ; move.w #$64, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
    if (spawn(m, r, 0x00067884u, 0x002Bu, 0x00067646u) < 0) return -1; /* 0x067638..0x067646 move.l #$67884, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
    if (spawn(m, r, 0x0006785Cu, 0x002Bu, 0x00067656u) < 0) return -1; /* 0x067648..0x067656 move.l #$6785c, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
    if (spawn(m, r, 0x000678BEu, 0x002Bu, 0x00067666u) < 0) return -1; /* 0x067658..0x067666 move.l #$678be, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
    r->d[0] = set_word(r->d[0], 0xFF78u);                           /* 0x067668 move.w #$ff78, d0 */
    r->d[1] = set_word(r->d[1], 0x0003u);                           /* 0x06766C move.w #$3, d1 */
    if (call(m, r, 0x00067676u, Kk_05C6D8) < 0) return -1;          /* 0x067670 jsr $5c6d8.l */
    if (r->pc == 0x00000A86u) return 0;
L_067676:
    if (enter(m, r, 0x0006767Au, 0x0006AB44u, Kk_06AB44) < 0) return -1; /* 0x067676 jsr $6ab44(pc) */
    if (r->pc == 0x00000A86u) return 0;
L_06767A:
    wr8(m, a5 + 0x6A62u, (uint8_t)(rd8(m, a5 + 0x6A62u) | 0x01u));  /* 0x06767A bset.b #$0, $6a62(a5) */
    if (enter(m, r, 0x00067684u, 0x0006AABCu, Kk_06AABC) < 0) return -1; /* 0x067680 jsr $6aabc(pc) */
    if (r->pc == 0x00000A86u) return 0;
L_067684:
    if (spawn(m, r, 0x00064074u, 0x002Bu, 0x00067692u) < 0) return -1; /* 0x067684..0x067692 move.l #$64074, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
L_067694:
    return yield(m, r, 0x0001u, 0x0006769Cu);                       /* 0x067694..0x067698 move.w #$1, -(a7) ; jsr $a86.w */
L_06769C:
    r->a[7] += 2u;                                                  /* 0x06769C addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x67C2u) & 0x20u) != 0u) goto L_067694;        /* 0x06769E..0x0676A4 btst.b #$5, $67c2(a5) ; bne.b $67694 */
    push_word(m, r, 0x002Bu);                                       /* 0x0676A6 move.w #$2b, -(a7) */
    if (call(m, r, 0x000676AEu, Kk_000B56) < 0) return -1;          /* 0x0676AA jsr $b56.w */
    r->a[7] += 2u;                                                  /* 0x0676AE addq.l #$2, a7 */
    r->d[0] = set_word(r->d[0], 0xFF79u);                           /* 0x0676B0 move.w #$ff79, d0 */
    r->d[1] = set_word(r->d[1], 0x0003u);                           /* 0x0676B4 move.w #$3, d1 */
    if (call(m, r, 0x000676BEu, Kk_05C6D8) < 0) return -1;          /* 0x0676B8 jsr $5c6d8.l */
    if (r->pc == 0x00000A86u) return 0;
L_0676BE:
    r->a[0] = 0x0006551Eu;                                          /* 0x0676BE lea.l $6551e.l, a0 */
    r->d[0] = set_word(r->d[0], 0x0002u);                           /* 0x0676C4 move.w #$2, d0 */
    if (call(m, r, 0x000676CEu, Kk_065640) < 0) return -1;          /* 0x0676C8 jsr $65640.l */
    r->d[0] = set_word(r->d[0], 0x8003u);                           /* 0x0676CE move.w #$8003, d0 */
    if (call(m, r, 0x000676D8u, Kk_065640) < 0) return -1;          /* 0x0676D2 jsr $65640.l */
    r->d[0] = 0x00000064u;                                          /* 0x0676D8 moveq #$64, d0 */
    r->d[1] = set_byte(r->d[1], 0xFFu);                             /* 0x0676DA move.b #$ff, d1 */
    if (call(m, r, 0x000676E4u, Kk_05FB48) < 0) return -1;          /* 0x0676DE jsr $5fb48.l */
    r->d[0] = 0x0001009Bu;                                          /* 0x0676E4 move.l #$1009b, d0 */
    if (call(m, r, 0x000676F0u, Kk_05FB48) < 0) return -1;          /* 0x0676EA jsr $5fb48.l */
    wr16(m, a5 + 0x677Eu, 0x0000u);                                 /* 0x0676F0 move.w #$0, $677e(a5) */
    wr16(m, a5 - 0x7EE4u, 0x0000u);                                 /* 0x0676F6 move.w #$0, -$7ee4(a5) */
    wr8(m, a5 + 0x6A51u, (uint8_t)(rd8(m, a5 + 0x6A51u) + 0x01u));  /* 0x0676FC addq.b #$1, $6a51(a5) */
    wr16(m, a5 - 0x7ED4u, 0xFFF0u);                                 /* 0x067700 move.w #$fff0, -$7ed4(a5) */
    wr32(m, a5 + 0x6A4Cu, 0x00000000u);                             /* 0x067706 move.l #$0, $6a4c(a5) */
    if (spawn(m, r, 0x0006783Eu, 0x002Bu, 0x0006771Cu) < 0) return -1; /* 0x06770E..0x06771C move.l #$6783e, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
    if (spawn(m, r, 0x000678A0u, 0x002Bu, 0x0006772Cu) < 0) return -1; /* 0x06771E..0x06772C move.l #$678a0, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
    if (spawn(m, r, 0x00067934u, 0x002Bu, 0x0006773Cu) < 0) return -1; /* 0x06772E..0x06773C move.l #$67934, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
    if (spawn(m, r, 0x00064050u, 0x002Bu, 0x0006774Cu) < 0) return -1; /* 0x06773E..0x06774C move.l #$64050, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
L_06774E:
    return yield(m, r, 0x0001u, 0x00067756u);                       /* 0x06774E..0x067752 move.w #$1, -(a7) ; jsr $a86.w */
L_067756:
    r->a[7] += 2u;                                                  /* 0x067756 addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x67C2u) & 0x20u) != 0u) goto L_06774E;        /* 0x067758..0x06775E btst.b #$5, $67c2(a5) ; bne.w $6774e */
    if (enter(m, r, 0x00067766u, 0x0006AB44u, Kk_06AB44) < 0) return -1; /* 0x067762 jsr $6ab44(pc) */
    if (r->pc == 0x00000A86u) return 0;
L_067766:
    if (spawn(m, r, 0x00067916u, 0x002Bu, 0x00067774u) < 0) return -1; /* 0x067766..0x067774 move.l #$67916, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
    if (enter(m, r, 0x0006777Au, 0x0006AABCu, Kk_06AABC) < 0) return -1; /* 0x067776 jsr $6aabc(pc) */
    if (r->pc == 0x00000A86u) return 0;
L_06777A:
    if (spawn(m, r, 0x00064074u, 0x002Bu, 0x00067788u) < 0) return -1; /* 0x06777A..0x067788 move.l #$64074, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
L_06778A:
    return yield(m, r, 0x0001u, 0x00067792u);                       /* 0x06778A..0x06778E move.w #$1, -(a7) ; jsr $a86.w */
L_067792:
    r->a[7] += 2u;                                                  /* 0x067792 addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x67C2u) & 0x20u) != 0u) goto L_06778A;        /* 0x067794..0x06779A btst.b #$5, $67c2(a5) ; bne.b $6778a */
    push_word(m, r, 0x002Bu);                                       /* 0x06779C move.w #$2b, -(a7) */
    if (call(m, r, 0x000677A4u, Kk_000B56) < 0) return -1;          /* 0x0677A0 jsr $b56.w */
    r->a[7] += 2u;                                                  /* 0x0677A4 addq.l #$2, a7 */
    return yield(m, r, 0x0001u, 0x000677AEu);                       /* 0x0677A6..0x0677AA move.w #$1, -(a7) ; jsr $a86.w */
L_0677AE:
    r->a[7] += 2u;                                                  /* 0x0677AE addq.l #$2, a7 */
    r->d[0] = set_word(r->d[0], 0xFF7Au);                           /* 0x0677B0 move.w #$ff7a, d0 */
    r->d[1] = set_word(r->d[1], 0x0003u);                           /* 0x0677B4 move.w #$3, d1 */
    if (call(m, r, 0x000677BEu, Kk_05C6D8) < 0) return -1;          /* 0x0677B8 jsr $5c6d8.l */
    if (r->pc == 0x00000A86u) return 0;                             /* start call (D0.w < 0): it never waits, only step calls can */
L_0677BE:
    r->a[0] = 0x0006551Eu;                                          /* 0x0677BE lea.l $6551e.l, a0 */
    r->d[0] = set_word(r->d[0], 0x0004u);                           /* 0x0677C4 move.w #$4, d0 */
    if (call(m, r, 0x000677CEu, Kk_065640) < 0) return -1;          /* 0x0677C8 jsr $65640.l */
    r->d[0] = set_word(r->d[0], 0x0005u);                           /* 0x0677CE move.w #$5, d0 */
    if (call(m, r, 0x000677D8u, Kk_065640) < 0) return -1;          /* 0x0677D2 jsr $65640.l */
    wr8(m, a5 + 0x6A51u, (uint8_t)(rd8(m, a5 + 0x6A51u) + 0x01u));  /* 0x0677D8 addq.b #$1, $6a51(a5) */
    if (spawn(m, r, 0x0006794Eu, 0x002Bu, 0x000677EAu) < 0) return -1; /* 0x0677DC..0x0677EA move.l #$6794e, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
    if (spawn(m, r, 0x000679A2u, 0x002Bu, 0x000677FAu) < 0) return -1; /* 0x0677EC..0x0677FA move.l #$679a2, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
    if (spawn(m, r, 0x00064050u, 0x002Bu, 0x0006780Au) < 0) return -1; /* 0x0677FC..0x06780A move.l #$64050, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
L_06780C:
    return yield(m, r, 0x0001u, 0x00067814u);                       /* 0x06780C..0x067810 move.w #$1, -(a7) ; jsr $a86.w */
L_067814:
    r->a[7] += 2u;                                                  /* 0x067814 addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x67C2u) & 0x20u) != 0u) goto L_06780C;        /* 0x067816..0x06781C btst.b #$5, $67c2(a5) ; bne.w $6780c */
    if (enter(m, r, 0x00067824u, 0x0006AB44u, Kk_06AB44) < 0) return -1; /* 0x067820 jsr $6ab44(pc) */
    if (r->pc == 0x00000A86u) return 0;
L_067824:
    if (enter(m, r, 0x00067828u, 0x0006AABCu, Kk_06AABC) < 0) return -1; /* 0x067824 jsr $6aabc(pc) */
    if (r->pc == 0x00000A86u) return 0;
L_067828:
    r->d[0] = set_word(r->d[0], 0xFF7Bu);                           /* 0x067828 move.w #$ff7b, d0 */
    r->d[1] = set_word(r->d[1], 0x0003u);                           /* 0x06782C move.w #$3, d1 */
    if (call(m, r, 0x00067836u, Kk_05C6D8) < 0) return -1;          /* 0x067830 jsr $5c6d8.l */
    if (r->pc == 0x00000A86u) return 0;                             /* start call (D0.w < 0): it never waits, only step calls can */
L_067836:
    if (enter(m, r, 0x0006783Au, 0x0006AB44u, Kk_06AB44) < 0) return -1; /* 0x067836 jsr $6ab44(pc) */
    if (r->pc == 0x00000A86u) return 0;
L_06783A:
    { r->pc = 0x0006AB12u; return Kk_06AB12(m, r); }                /* 0x06783A bra.w $6ab12 */
L_06783E:
    wr32(m, a5 - 0x7EE4u, rd32(m, a5 - 0x7EE4u) - 0x00004000u);     /* 0x06783E subi.l #$4000, -$7ee4(a5) */
    return yield(m, r, 0x0001u, 0x0006784Eu);                       /* 0x067846..0x06784A move.w #$1, -(a7) ; jsr $a86.w */
L_06784E:
    r->a[7] += 2u;                                                  /* 0x06784E addq.l #$2, a7 */
    if ((int16_t)rd16(m, a5 - 0x7EE4u) > (int16_t)0xFFE0u) goto L_06783E; /* 0x067850..0x067856 cmpi.w #$ffe0, -$7ee4(a5) ; bgt.b $6783e */
    return call(m, r, 0x0006785Cu, sKk_000CFE);                     /* 0x067858 jsr $cfe.w */
L_06785C:
    wr32(m, a5 + 0x6A48u, rd32(m, a5 + 0x6A48u) + 0x00004000u);     /* 0x06785C addi.l #$4000, $6a48(a5) */
    wr32(m, a5 - 0x7ED4u, rd32(m, a5 - 0x7ED4u) - 0x00004000u);     /* 0x067864 subi.l #$4000, -$7ed4(a5) */
    return yield(m, r, 0x0001u, 0x00067874u);                       /* 0x06786C..0x067870 move.w #$1, -(a7) ; jsr $a86.w */
L_067874:
    r->a[7] += 2u;                                                  /* 0x067874 addq.l #$2, a7 */
    if ((int16_t)rd16(m, a5 - 0x7ED4u) > (int16_t)0xFFE0u) goto L_06785C; /* 0x067876..0x06787C cmpi.w #$ffe0, -$7ed4(a5) ; bgt.w $6785c */
    return call(m, r, 0x00067884u, sKk_000CFE);                     /* 0x067880 jsr $cfe.w */
L_067884:
    wr32(m, a5 - 0x7EE4u, rd32(m, a5 - 0x7EE4u) + 0x00004000u);     /* 0x067884 addi.l #$4000, -$7ee4(a5) */
    return yield(m, r, 0x0001u, 0x00067894u);                       /* 0x06788C..0x067890 move.w #$1, -(a7) ; jsr $a86.w */
L_067894:
    r->a[7] += 2u;                                                  /* 0x067894 addq.l #$2, a7 */
    if ((int16_t)rd16(m, a5 - 0x7EE4u) < 0) goto L_067884;          /* 0x067896..0x06789A tst.w -$7ee4(a5) ; blt.b $67884 */
    return call(m, r, 0x000678A0u, sKk_000CFE);                     /* 0x06789C jsr $cfe.w */
L_0678A0:
    wr32(m, a5 - 0x7ED4u, rd32(m, a5 - 0x7ED4u) + 0x00002000u);     /* 0x0678A0 addi.l #$2000, -$7ed4(a5) */
    return yield(m, r, 0x0001u, 0x000678B0u);                       /* 0x0678A8..0x0678AC move.w #$1, -(a7) ; jsr $a86.w */
L_0678B0:
    r->a[7] += 2u;                                                  /* 0x0678B0 addq.l #$2, a7 */
    if ((int16_t)rd16(m, a5 - 0x7ED4u) < (int16_t)0x0000u) goto L_0678A0; /* 0x0678B2..0x0678B8 cmpi.w #$0, -$7ed4(a5) ; blt.b $678a0 */
    return call(m, r, 0x000678BEu, sKk_000CFE);                     /* 0x0678BA jsr $cfe.w */
L_0678BE:
    if ((rd8(m, a5 + 0x6A62u) & 0x01u) != 0u) goto L_0678F8;        /* 0x0678BE..0x0678C4 btst.b #$0, $6a62(a5) ; bne.w $678f8 */
    wr16(m, a5 + 0x677Eu, rd16(m, a5 + 0x6A48u));                   /* 0x0678C8 move.w $6a48(a5), $677e(a5) */
    r->d[0] = 0x00010062u;                                          /* 0x0678CE move.l #$10062, d0 */
    r->d[4] = set_word(r->d[4], 0x0008u);                           /* 0x0678D4 move.w #$8, d4 */
    r->d[1] = set_word(r->d[1], 0xFFFFu);                           /* 0x0678D8 move.w #$ffff, d1 */
    if (call(m, r, 0x000678E2u, Kk_05FB8A) < 0) return -1;          /* 0x0678DC jsr $5fb8a.l */
    r->d[0] = 0x00020063u;                                          /* 0x0678E2 move.l #$20063, d0 */
    r->d[4] = set_word(r->d[4], 0x0008u);                           /* 0x0678E8 move.w #$8, d4 */
    if (call(m, r, 0x000678F2u, Kk_05FB8A) < 0) return -1;          /* 0x0678EC jsr $5fb8a.l */
    wr16(m, a5 + 0x677Eu, 0x0000u);                                 /* 0x0678F2 move.w #$0, $677e(a5) */
L_0678F8:
    r->d[1] = set_word(r->d[1], 0xFFFFu);                           /* 0x0678F8 move.w #$ffff, d1 */
    r->d[0] = 0x00000061u;                                          /* 0x0678FC moveq #$61, d0 */
    r->d[4] = set_word(r->d[4], 0x0000u);                           /* 0x0678FE move.w #$0, d4 */
    if (call(m, r, 0x00067908u, Kk_05FB8A) < 0) return -1;          /* 0x067902 jsr $5fb8a.l */
    return yield(m, r, 0x0001u, 0x00067910u);                       /* 0x067908..0x06790C move.w #$1, -(a7) ; jsr $a86.w */
L_067910:
    r->a[7] += 2u; goto L_0678BE;                                   /* 0x067910 addq.l #$2, a7 ; 0x067912 bra.w $678be */
L_067916:
    r->d[0] = 0x00000064u;                                          /* 0x067916 moveq #$64, d0 */
    r->d[4] = set_word(r->d[4], 0x0008u);                           /* 0x067918 move.w #$8, d4 */
    r->d[1] = set_word(r->d[1], 0x0000u);                           /* 0x06791C move.w #$0, d1 */
    if (call(m, r, 0x00067926u, Kk_05FB8A) < 0) return -1;          /* 0x067920 jsr $5fb8a.l */
    return yield(m, r, 0x0001u, 0x0006792Eu);                       /* 0x067926..0x06792A move.w #$1, -(a7) ; jsr $a86.w */
L_06792E:
    r->a[7] += 2u; goto L_067916;                                   /* 0x06792E addq.l #$2, a7 ; 0x067930 bra.w $67916 */
L_067934:
    r->d[0] = 0x0001009Bu;                                          /* 0x067934 move.l #$1009b, d0 */
    if (call(m, r, 0x00067940u, Kk_05FB8A) < 0) return -1;          /* 0x06793A jsr $5fb8a.l */
    return yield(m, r, 0x0001u, 0x00067948u);                       /* 0x067940..0x067944 move.w #$1, -(a7) ; jsr $a86.w */
L_067948:
    r->a[7] += 2u; goto L_067934;                                   /* 0x067948 addq.l #$2, a7 ; 0x06794A bra.w $67934 */
L_06794E:
    return yield(m, r, 0x0010u, 0x00067956u);                       /* 0x06794E..0x067952 move.w #$10, -(a7) ; jsr $a86.w */
L_067956:
    r->a[7] += 2u;                                                  /* 0x067956 addq.l #$2, a7 */
    r->d[5] = 0x00000080u;                                          /* 0x067958 move.l #$80, d5 */
L_06795E:
    return yield(m, r, 0x0004u, 0x00067966u);                       /* 0x06795E..0x067962 move.w #$4, -(a7) ; jsr $a86.w */
L_067966:
    r->a[7] += 2u;                                                  /* 0x067966 addq.l #$2, a7 */
    r->d[5] = set_byte(r->d[5], (uint8_t)((uint8_t)r->d[5] - 0x01u)); /* 0x067968 subq.b #$1, d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[5] + 0x0200u)); /* 0x06796A addi.w #$200, d5 */
    r->d[4] = 0x00000000u;                                          /* 0x06796E moveq #$0, d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)((uint16_t)r->d[4] + (uint16_t)r->d[5])); /* 0x067970 add.w d5, d4 */
    r->d[2] = set_word(r->d[2], 0x0098u);                           /* 0x067972 move.w #$98, d2 */
    r->d[3] = set_word(r->d[3], 0x0068u);                           /* 0x067976 move.w #$68, d3 */
    if (call(m, r, 0x00067980u, sKk_0481EE) < 0) return -1;         /* 0x06797A jsr $481ee.l */
    if (call(m, r, 0x00067986u, Kk_048246) < 0) return -1;          /* 0x067980 jsr $48246.l */
    wr32(m, a5 - 0x7EE4u, r->d[2]);                                 /* 0x067986 move.l d2, -$7ee4(a5) */
    wr32(m, a5 - 0x7EECu, r->d[3]);                                 /* 0x06798A move.l d3, -$7eec(a5) */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[5]);                 /* 0x06798E move.w d5, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0xFF00u)); /* 0x067990 andi.w #$ff00, d0 */
    if ((uint16_t)r->d[0] != 0x6000u) goto L_06795E;                /* 0x067994..0x06799A cmpi.w #$6000, d0 ; beq.b $6799e ; bra.w $6795e */
L_06799E:
    return call(m, r, 0x000679A2u, sKk_000CFE);                     /* 0x06799E jsr $cfe.w */
L_0679A2:
    return yield(m, r, 0x0088u, 0x000679AAu);                       /* 0x0679A2..0x0679A6 move.w #$88, -(a7) ; jsr $a86.w */
L_0679AA:
    r->a[7] += 2u;                                                  /* 0x0679AA addq.l #$2, a7 */
    r->d[5] = 0x00000080u;                                          /* 0x0679AC move.l #$80, d5 */
L_0679B2:
    return yield(m, r, 0x0002u, 0x000679BAu);                       /* 0x0679B2..0x0679B6 move.w #$2, -(a7) ; jsr $a86.w */
L_0679BA:
    r->a[7] += 2u;                                                  /* 0x0679BA addq.l #$2, a7 */
    r->d[5] = set_byte(r->d[5], (uint8_t)((uint8_t)r->d[5] - 0x01u)); /* 0x0679BC subq.b #$1, d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[5] + 0x0200u)); /* 0x0679BE addi.w #$200, d5 */
    r->d[4] = 0x00010000u;                                          /* 0x0679C2 move.l #$10000, d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)((uint16_t)r->d[4] + (uint16_t)r->d[5])); /* 0x0679C8 add.w d5, d4 */
    r->d[2] = set_word(r->d[2], 0x0088u);                           /* 0x0679CA move.w #$88, d2 */
    r->d[3] = set_word(r->d[3], 0x0088u);                           /* 0x0679CE move.w #$88, d3 */
    if (call(m, r, 0x000679D8u, sKk_0481EE) < 0) return -1;         /* 0x0679D2 jsr $481ee.l */
    if (call(m, r, 0x000679DEu, Kk_048246) < 0) return -1;          /* 0x0679D8 jsr $48246.l */
    wr32(m, a5 - 0x7ED4u, r->d[2]);                                 /* 0x0679DE move.l d2, -$7ed4(a5) */
    wr32(m, a5 - 0x7EDCu, r->d[3]);                                 /* 0x0679E2 move.l d3, -$7edc(a5) */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[5]);                 /* 0x0679E6 move.w d5, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0xFF00u)); /* 0x0679E8 andi.w #$ff00, d0 */
    if ((uint16_t)r->d[0] == 0x4000u) goto L_06799E; else goto L_0679B2; /* 0x0679EC..0x0679F2 cmpi.w #$4000, d0 ; beq.b $6799e ; bra.w $679b2 */
L_0679F6:
    r->d[0] = set_word(r->d[0], 0x2467u);                           /* 0x0679F6 move.w #$2467, d0 */
    if (call(m, r, 0x00067A00u, sKk_048196) < 0) return -1;         /* 0x0679FA jsr $48196.l */
    r->d[0] = set_word(r->d[0], 0x0003u);                           /* 0x067A00 move.w #$3, d0 */
    if (call(m, r, 0x00067A0Au, Kk_05FD28) < 0) return -1;          /* 0x067A04 jsr $5fd28.l */
    r->d[0] = set_word(r->d[0], 0x51E3u);                           /* 0x067A0A move.w #$51e3, d0 */
    if (call(m, r, 0x00067A14u, Kk_04817C) < 0) return -1;          /* 0x067A0E jsr $4817c.l */
    wr32(m, a5 + 0x6A48u, 0u);                                      /* 0x067A14 clr.l $6a48(a5) */
    wr32(m, a5 + 0x6A4Cu, 0u);                                      /* 0x067A18 clr.l $6a4c(a5) */
    wr8(m, a5 + 0x6A62u, 0u);                                       /* 0x067A1C clr.b $6a62(a5) */
    wr8(m, a5 + 0x6A51u, 0u);                                       /* 0x067A20 clr.b $6a51(a5) */
    wr32(m, a5 + 0x677Eu, 0x00000000u);                             /* 0x067A24 move.l #$0, $677e(a5) */
    wr32(m, a5 + 0x6782u, 0x00000000u);                             /* 0x067A2C move.l #$0, $6782(a5) */
    return yield(m, r, 0x0001u, 0x00067A3Cu);                       /* 0x067A34..0x067A38 move.w #$1, -(a7) ; jsr $a86.w */
L_067A3C:
    r->a[7] += 2u;                                                  /* 0x067A3C addq.l #$2, a7 */
    wr8(m, a5 + 0x6A51u, 0u);                                       /* 0x067A3E clr.b $6a51(a5) */
    r->a[0] = 0x0006555Au;                                          /* 0x067A42 lea.l $6555a.l, a0 */
    r->d[0] = set_word(r->d[0], 0x8000u);                           /* 0x067A48 move.w #$8000, d0 */
    if (call(m, r, 0x00067A52u, Kk_065640) < 0) return -1;          /* 0x067A4C jsr $65640.l */
    r->d[0] = set_word(r->d[0], 0xFF7Cu);                           /* 0x067A52 move.w #$ff7c, d0 */
    r->d[1] = set_word(r->d[1], 0x0003u);                           /* 0x067A56 move.w #$3, d1 */
    if (call(m, r, 0x00067A60u, Kk_05C6D8) < 0) return -1;          /* 0x067A5A jsr $5c6d8.l */
    if (r->pc == 0x00000A86u) return 0;
L_067A60:
    wr16(m, a5 + 0x677Eu, 0x0000u);                                 /* 0x067A60 move.w #$0, $677e(a5) */
    wr16(m, a5 + 0x6782u, 0x0000u);                                 /* 0x067A66 move.w #$0, $6782(a5) */
    r->d[0] = 0x00000065u;                                          /* 0x067A6C moveq #$65, d0 */
    r->d[1] = set_byte(r->d[1], 0xFFu);                             /* 0x067A6E move.b #$ff, d1 */
    if (call(m, r, 0x00067A78u, Kk_05FB48) < 0) return -1;          /* 0x067A72 jsr $5fb48.l */
    r->d[0] = 0x00010066u;                                          /* 0x067A78 move.l #$10066, d0 */
    r->d[1] = set_byte(r->d[1], 0xFFu);                             /* 0x067A7E move.b #$ff, d1 */
    if (call(m, r, 0x00067A88u, Kk_05FB48) < 0) return -1;          /* 0x067A82 jsr $5fb48.l */
    r->d[0] = 0x00020067u;                                          /* 0x067A88 move.l #$20067, d0 */
    r->d[4] = set_word(r->d[4], 0x0004u);                           /* 0x067A8E move.w #$4, d4 */
    r->d[1] = set_byte(r->d[1], 0xFFu);                             /* 0x067A92 move.b #$ff, d1 */
    if (call(m, r, 0x00067A9Cu, Kk_05FB48) < 0) return -1;          /* 0x067A96 jsr $5fb48.l */
    return yield(m, r, 0x0001u, 0x00067AA4u);                       /* 0x067A9C..0x067AA0 move.w #$1, -(a7) ; jsr $a86.w */
L_067AA4:
    r->a[7] += 2u;                                                  /* 0x067AA4 addq.l #$2, a7 */
    if (spawn(m, r, 0x00067C8Eu, 0x002Bu, 0x00067AB4u) < 0) return -1; /* 0x067AA6..0x067AB4 move.l #$67c8e, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
    if (spawn(m, r, 0x00067D44u, 0x002Bu, 0x00067AC4u) < 0) return -1; /* 0x067AB6..0x067AC4 move.l #$67d44, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
    if (enter(m, r, 0x00067ACAu, 0x0006AB30u, Kk_06AB12) < 0) return -1; /* 0x067AC6 jsr $6ab30(pc) */
    if (r->pc == 0x00000A86u) return 0;
L_067ACA:
    if (enter(m, r, 0x00067ACEu, 0x0006AB44u, Kk_06AB44) < 0) return -1; /* 0x067ACA jsr $6ab44(pc) */
    if (r->pc == 0x00000A86u) return 0;
L_067ACE:
    if (enter(m, r, 0x00067AD2u, 0x0006AABCu, Kk_06AABC) < 0) return -1; /* 0x067ACE jsr $6aabc(pc) */
    if (r->pc == 0x00000A86u) return 0;
L_067AD2:
    if (spawn(m, r, 0x00064074u, 0x002Bu, 0x00067AE0u) < 0) return -1; /* 0x067AD2..0x067AE0 move.l #$64074, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
L_067AE2:
    return yield(m, r, 0x0001u, 0x00067AEAu);                       /* 0x067AE2..0x067AE6 move.w #$1, -(a7) ; jsr $a86.w */
L_067AEA:
    r->a[7] += 2u;                                                  /* 0x067AEA addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x67C2u) & 0x20u) != 0u) goto L_067AE2;        /* 0x067AEC..0x067AF2 btst.b #$5, $67c2(a5) ; bne.b $67ae2 */
    push_word(m, r, 0x002Bu);                                       /* 0x067AF4 move.w #$2b, -(a7) */
    if (call(m, r, 0x00067AFCu, Kk_000B56) < 0) return -1;          /* 0x067AF8 jsr $b56.w */
    r->a[7] += 2u;                                                  /* 0x067AFC addq.l #$2, a7 */
    r->d[0] = set_word(r->d[0], 0xFF7Du);                           /* 0x067AFE move.w #$ff7d, d0 */
    r->d[1] = set_word(r->d[1], 0x0003u);                           /* 0x067B02 move.w #$3, d1 */
    if (call(m, r, 0x00067B0Cu, Kk_05C6D8) < 0) return -1;          /* 0x067B06 jsr $5c6d8.l */
    if (r->pc == 0x00000A86u) return 0;                             /* start call (D0.w < 0): it never waits, only step calls can */
L_067B0C:
    r->d[4] = 0x00008040u;                                          /* 0x067B0C move.l #$8040, d4 */
    r->d[2] = set_word(r->d[2], 0x0098u);                           /* 0x067B12 move.w #$98, d2 */
    r->d[3] = set_word(r->d[3], 0x0068u);                           /* 0x067B16 move.w #$68, d3 */
    if (call(m, r, 0x00067B20u, sKk_0481EE) < 0) return -1;         /* 0x067B1A jsr $481ee.l */
    if (call(m, r, 0x00067B26u, Kk_048246) < 0) return -1;          /* 0x067B20 jsr $48246.l */
    wr32(m, a5 - 0x7EE4u, r->d[2]);                                 /* 0x067B26 move.l d2, -$7ee4(a5) */
    wr32(m, a5 - 0x7EECu, r->d[3]);                                 /* 0x067B2A move.l d3, -$7eec(a5) */
    wr32(m, a5 + 0x6A48u, 0x00000000u);                             /* 0x067B2E move.l #$0, $6a48(a5) */
    r->a[0] = 0x0006555Au;                                          /* 0x067B36 lea.l $6555a.l, a0 */
    r->d[0] = set_word(r->d[0], 0x0001u);                           /* 0x067B3C move.w #$1, d0 */
    if (call(m, r, 0x00067B46u, Kk_065640) < 0) return -1;          /* 0x067B40 jsr $65640.l */
    r->d[0] = 0x00000068u;                                          /* 0x067B46 moveq #$68, d0 */
    r->d[1] = set_word(r->d[1], 0xFFFFu);                           /* 0x067B48 move.w #$ffff, d1 */
    if (call(m, r, 0x00067B52u, Kk_05FB48) < 0) return -1;          /* 0x067B4C jsr $5fb48.l */
    r->d[0] = 0x00010069u;                                          /* 0x067B52 move.l #$10069, d0 */
    r->d[1] = set_word(r->d[1], 0xFFFFu);                           /* 0x067B58 move.w #$ffff, d1 */
    if (call(m, r, 0x00067B62u, Kk_05FB48) < 0) return -1;          /* 0x067B5C jsr $5fb48.l */
    wr8(m, a5 + 0x6A62u, 0u);                                       /* 0x067B62 clr.b $6a62(a5) */
    if (spawn(m, r, 0x00067BB8u, 0x002Bu, 0x00067B74u) < 0) return -1; /* 0x067B66..0x067B74 move.l #$67bb8, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
    if (spawn(m, r, 0x00067C08u, 0x002Bu, 0x00067B84u) < 0) return -1; /* 0x067B76..0x067B84 move.l #$67c08, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
    if (spawn(m, r, 0x00064050u, 0x002Bu, 0x00067B94u) < 0) return -1; /* 0x067B86..0x067B94 move.l #$64050, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
L_067B96:
    return yield(m, r, 0x0001u, 0x00067B9Eu);                       /* 0x067B96..0x067B9A move.w #$1, -(a7) ; jsr $a86.w */
L_067B9E:
    r->a[7] += 2u;                                                  /* 0x067B9E addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x67C2u) & 0x20u) != 0u) goto L_067B96;        /* 0x067BA0..0x067BA6 btst.b #$5, $67c2(a5) ; bne.w $67b96 */
    wr8(m, a5 + 0x6A62u, (uint8_t)(rd8(m, a5 + 0x6A62u) | 0x01u));  /* 0x067BAA bset.b #$0, $6a62(a5) */
    if (enter(m, r, 0x00067BB4u, 0x0006AB44u, Kk_06AB44) < 0) return -1; /* 0x067BB0 jsr $6ab44(pc) */
    if (r->pc == 0x00000A86u) return 0;
L_067BB4:
    { r->pc = 0x0006AB12u; return Kk_06AB12(m, r); }                /* 0x067BB4 bra.w $6ab12 */
L_067BB8:
    r->d[0] = set_word(r->d[0], 0x0002u);                           /* 0x067BB8 move.w #$2, d0 */
L_067BBC:
    wr16(m, a5 + 0x6A48u, (uint16_t)(rd16(m, a5 + 0x6A48u) + 0x0001u)); /* 0x067BBC addq.w #$1, $6a48(a5) */
    return yield(m, r, 0x0001u, 0x00067BC8u);                       /* 0x067BC0..0x067BC4 move.w #$1, -(a7) ; jsr $a86.w */
L_067BC8:
    r->a[7] += 2u;                                                  /* 0x067BC8 addq.l #$2, a7 */
    wr16(m, a5 - 0x7EDCu, (uint16_t)(rd16(m, a5 - 0x7EDCu) - 0x0001u)); /* 0x067BCA subq.w #$1, -$7edc(a5) */
    return yield(m, r, 0x0001u, 0x00067BD6u);                       /* 0x067BCE..0x067BD2 move.w #$1, -(a7) ; jsr $a86.w */
L_067BD6:
    r->a[7] += 2u;                                                  /* 0x067BD6 addq.l #$2, a7 */
    if (dbra(&r->d[0])) goto L_067BBC;                              /* 0x067BD8 dbra d0, $67bbc */
    r->d[0] = set_word(r->d[0], 0x0002u);                           /* 0x067BDC move.w #$2, d0 */
L_067BE0:
    wr16(m, a5 + 0x6A48u, (uint16_t)(rd16(m, a5 + 0x6A48u) - 0x0001u)); /* 0x067BE0 subq.w #$1, $6a48(a5) */
    return yield(m, r, 0x0001u, 0x00067BECu);                       /* 0x067BE4..0x067BE8 move.w #$1, -(a7) ; jsr $a86.w */
L_067BEC:
    r->a[7] += 2u;                                                  /* 0x067BEC addq.l #$2, a7 */
    wr16(m, a5 - 0x7EDCu, (uint16_t)(rd16(m, a5 - 0x7EDCu) + 0x0001u)); /* 0x067BEE addq.w #$1, -$7edc(a5) */
    return yield(m, r, 0x0001u, 0x00067BFAu);                       /* 0x067BF2..0x067BF6 move.w #$1, -(a7) ; jsr $a86.w */
L_067BFA:
    r->a[7] += 2u;                                                  /* 0x067BFA addq.l #$2, a7 */
    if (dbra(&r->d[0])) goto L_067BE0; else goto L_067BB8;          /* 0x067BFC..0x067C00 dbra d0, $67be0 ; bra.w $67bb8 */
L_067C04:
    return call(m, r, 0x00067C08u, sKk_000CFE);                     /* 0x067C04 jsr $cfe.w */
L_067C08:
    return yield(m, r, 0x0001u, 0x00067C10u);                       /* 0x067C08..0x067C0C move.w #$1, -(a7) ; jsr $a86.w */
L_067C10:
    r->a[7] += 2u;                                                  /* 0x067C10 addq.l #$2, a7 */
    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x6A48u));             /* 0x067C12 move.w $6a48(a5), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(0u - (uint16_t)r->d[0])); /* 0x067C16 neg.w d0 */
    wr16(m, a5 + 0x6782u, (uint16_t)r->d[0]);                       /* 0x067C18 move.w d0, $6782(a5) */
    r->d[0] = 0x00000068u;                                          /* 0x067C1C moveq #$68, d0 */
    r->d[1] = set_word(r->d[1], 0x0000u);                           /* 0x067C1E move.w #$0, d1 */
    r->d[4] = set_word(r->d[4], 0x0005u);                           /* 0x067C22 move.w #$5, d4 */
    if (call(m, r, 0x00067C2Cu, Kk_05FB8A) < 0) return -1;          /* 0x067C26 jsr $5fb8a.l */
    if ((rd8(m, a5 + 0x6A62u) & 0x01u) == 0u) goto L_067C08;        /* 0x067C2C..0x067C32 btst.b #$0, $6a62(a5) ; beq.b $67c08 */
    wr16(m, a5 + 0x6782u, rd16(m, a5 + 0x6A48u));                   /* 0x067C34 move.w $6a48(a5), $6782(a5) */
    r->d[0] = 0x00010069u;                                          /* 0x067C3A move.l #$10069, d0 */
    r->d[1] = set_word(r->d[1], 0xFFFFu);                           /* 0x067C40 move.w #$ffff, d1 */
    r->d[4] = set_word(r->d[4], 0x0004u);                           /* 0x067C44 move.w #$4, d4 */
    if (call(m, r, 0x00067C4Eu, Kk_05FB8A) < 0) return -1; else goto L_067C08; /* 0x067C48 jsr $5fb8a.l ; 0x067C4E bra.w $67c08 */
L_067C52:
    push_long(m, r, r->d[1]);                                       /* 0x067C52 movem.l d0-d1, -(a7) */
    push_long(m, r, r->d[0]);
    r->d[0] = 0x00010066u;                                          /* 0x067C56 move.l #$10066, d0 */
    r->d[1] = set_word(r->d[1], 0x0000u);                           /* 0x067C5C move.w #$0, d1 */
    r->d[4] = set_word(r->d[4], 0x0004u);                           /* 0x067C60 move.w #$4, d4 */
    if (call(m, r, 0x00067C6Au, Kk_05FB8A) < 0) return -1;          /* 0x067C64 jsr $5fb8a.l */
    pop_long(m, r, &r->d[0]);                                       /* 0x067C6A movem.l (a7)+, d0-d1 */
    pop_long(m, r, &r->d[1]);
    goto RTS;                                                       /* 0x067C6E rts */
L_067C70:
    push_long(m, r, r->d[0]);                                       /* 0x067C70 movem.l d0, -(a7) */
    r->d[0] = 0x00020067u;                                          /* 0x067C74 move.l #$20067, d0 */
    r->d[1] = set_word(r->d[1], 0x0000u);                           /* 0x067C7A move.w #$0, d1 */
    r->d[4] = set_word(r->d[4], 0x0004u);                           /* 0x067C7E move.w #$4, d4 */
    if (call(m, r, 0x00067C88u, Kk_05FB8A) < 0) return -1;          /* 0x067C82 jsr $5fb8a.l */
    pop_long(m, r, &r->d[0]);                                       /* 0x067C88 movem.l (a7)+, d0 */
    goto RTS;                                                       /* 0x067C8C rts */
L_067C8E:
    if (call(m, r, 0x00067C94u, sKk_001FF4) < 0) return -1;         /* 0x067C8E jsr $1ff4.l */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x0003u)); /* 0x067C94 andi.w #$3, d0 */
    r->d[1] = 0x0000C000u;                                          /* 0x067C98 move.l #$c000, d1 */
L_067C9E:
    r->d[1] = r->d[1] + 0x00005000u;                                /* 0x067C9E addi.l #$5000, d1 */
    if (dbra(&r->d[0])) goto L_067C9E;                              /* 0x067CA4 dbra d0, $67c9e */
    push_long(m, r, r->d[1]);                                       /* 0x067CA8 movem.l d1, -(a7) */
    if (call(m, r, 0x00067CB2u, sKk_001FF4) < 0) return -1;         /* 0x067CAC jsr $1ff4.l */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x000Fu)); /* 0x067CB2 andi.w #$f, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0008u)); /* 0x067CB6 addq.w #$8, d0 */
    push_long(m, r, r->d[0]);                                       /* 0x067CB8 movem.l d0, -(a7) */
    if (call(m, r, 0x00067CC2u, sKk_001FF4) < 0) return -1;         /* 0x067CBC jsr $1ff4.l */
    pop_long(m, r, &r->d[6]);                                       /* 0x067CC2 movem.l (a7)+, d6 */
    pop_long(m, r, &r->d[5]);                                       /* 0x067CC6 movem.l (a7)+, d5 */
    r->a[0] = 0x00067D34u;                                          /* 0x067CCA lea.l $67d34(pc), a0 */
    r->a[1] = 0x00067C52u;                                          /* 0x067CCE lea.l $67c52(pc), a1 */
    if (((uint8_t)r->d[0] & 0x01u) == 0u) goto L_067CE2;            /* 0x067CD2..0x067CD6 btst.b #$0, d0 ; beq.b $67ce2 */
L_067CD8:
    r->d[5] = (uint32_t)(0u - r->d[5]);                             /* 0x067CD8 neg.l d5 */
    r->a[0] = 0x00067D24u;                                          /* 0x067CDA lea.l $67d24(pc), a0 */
    r->a[1] = 0x00067C70u;                                          /* 0x067CDE lea.l $67c70(pc), a1 */
L_067CE2:
    wr32(m, a5 + 0x6A48u, rd32(m, a5 + 0x6A48u) + r->d[5]);         /* 0x067CE2 add.l d5, $6a48(a5) */
    wr16(m, a5 + 0x677Eu, rd16(m, a5 + 0x6A48u));                   /* 0x067CE6 move.w $6a48(a5), $677e(a5) */
    push_long(m, r, 0x00067CEEu);                                   /* 0x067CEC jsr (a0) */
    switch (r->a[0]) {
    case 0x067D24u: goto L_067D24;
    case 0x067D34u: goto L_067D34;
    default: return -1;
    }
L_067CEE:
    if ((uint8_t)r->d[0] == 0u) goto L_067D0A;                      /* 0x067CEE beq.b $67d0a */
    push_long(m, r, 0x00067CF2u);                                   /* 0x067CF0 jsr (a1) */
    switch (r->a[1]) {
    case 0x067C52u: goto L_067C52;
    case 0x067C70u: goto L_067C70;
    default: return -1;
    }
L_067CF2:
    wr16(m, a5 + 0x677Eu, 0x0000u);                                 /* 0x067CF2 move.w #$0, $677e(a5) */
    return yield(m, r, 0x0001u, 0x00067D00u);                       /* 0x067CF8..0x067CFC move.w #$1, -(a7) ; jsr $a86.w */
L_067D00:
    r->a[7] += 2u;                                                  /* 0x067D00 addq.l #$2, a7 */
    if (dbra(&r->d[6])) goto L_067CE2; else goto L_067C8E;          /* 0x067D02..0x067D06 dbra d6, $67ce2 ; bra.w $67c8e */
L_067D0A:
    r->d[6] = set_word(r->d[6], 0x0008u);                           /* 0x067D0A move.w #$8, d6 */
    if ((int16_t)rd16(m, a5 + 0x6A48u) >= (int16_t)0x0020u) goto L_067CD8; /* 0x067D0E..0x067D14 cmpi.w #$20, $6a48(a5) ; bge.w $67cd8 */
    r->d[5] = (uint32_t)(0u - r->d[5]);                             /* 0x067D18 neg.l d5 */
    r->a[0] = 0x00067D34u;                                          /* 0x067D1A lea.l $67d34(pc), a0 */
    r->a[1] = 0x00067C52u; goto L_067CE2;                           /* 0x067D1E lea.l $67c52(pc), a1 ; 0x067D22 bra.b $67ce2 */
L_067D24:
    r->d[0] = set_byte(r->d[0], 0xFFu);                             /* 0x067D24 move.b #$ff, d0 */
    if ((int16_t)rd16(m, a5 + 0x6A48u) > (int16_t)0xFFE0u) goto L_067D42; /* 0x067D28..0x067D2E cmpi.w #$ffe0, $6a48(a5) ; bgt.b $67d42 */
    r->d[0] = set_byte(r->d[0], 0u); goto L_067D42;                 /* 0x067D30 clr.b d0 ; 0x067D32 bra.b $67d42 */
L_067D34:
    r->d[0] = set_byte(r->d[0], 0xFFu);                             /* 0x067D34 move.b #$ff, d0 */
    if ((int16_t)rd16(m, a5 + 0x6A48u) < (int16_t)0x0020u) goto L_067D42; /* 0x067D38..0x067D3E cmpi.w #$20, $6a48(a5) ; blt.b $67d42 */
    r->d[0] = set_byte(r->d[0], 0u);                                /* 0x067D40 clr.b d0 */
L_067D42:
    goto RTS;                                                       /* 0x067D42 rts */
L_067D44:
    r->d[0] = set_word(r->d[0], 0x0020u);                           /* 0x067D44 move.w #$20, d0 */
    r->d[1] = set_word(r->d[1], 0x0001u);                           /* 0x067D48 move.w #$1, d1 */
    push_long(m, r, 0x00067D52u); goto L_067D64;                    /* 0x067D4C jsr $67d64.l */
L_067D52:
    r->d[0] = set_word(r->d[0], 0x0020u);                           /* 0x067D52 move.w #$20, d0 */
    r->d[1] = set_word(r->d[1], 0xFFFFu);                           /* 0x067D56 move.w #$ffff, d1 */
    push_long(m, r, 0x00067D60u); goto L_067D64;                    /* 0x067D5A jsr $67d64.l */
L_067D60:
    goto L_067D44;                                                  /* 0x067D60 bra.w $67d44 */
L_067D64:
    wr16(m, a5 + 0x6A4Cu, (uint16_t)(rd16(m, a5 + 0x6A4Cu) + (uint16_t)r->d[1])); /* 0x067D64 add.w d1, $6a4c(a5) */
    wr16(m, a5 + 0x677Eu, rd16(m, a5 + 0x6A4Cu));                   /* 0x067D68 move.w $6a4c(a5), $677e(a5) */
    push_long(m, r, r->d[1]);                                       /* 0x067D6E movem.l d0-d1, -(a7) */
    push_long(m, r, r->d[0]);
    r->d[0] = 0x00000065u;                                          /* 0x067D72 moveq #$65, d0 */
    r->d[4] = set_word(r->d[4], 0x0000u);                           /* 0x067D74 move.w #$0, d4 */
    r->d[1] = set_word(r->d[1], 0xFFFFu);                           /* 0x067D78 move.w #$ffff, d1 */
    if (call(m, r, 0x00067D82u, Kk_05FB8A) < 0) return -1;          /* 0x067D7C jsr $5fb8a.l */
    pop_long(m, r, &r->d[0]);                                       /* 0x067D82 movem.l (a7)+, d0-d1 */
    pop_long(m, r, &r->d[1]);
    wr16(m, a5 + 0x677Eu, 0x0000u);                                 /* 0x067D86 move.w #$0, $677e(a5) */
    return yield(m, r, 0x0001u, 0x00067D94u);                       /* 0x067D8C..0x067D90 move.w #$1, -(a7) ; jsr $a86.w */
L_067D94:
    r->a[7] += 2u;                                                  /* 0x067D94 addq.l #$2, a7 */
    if (dbra(&r->d[0])) goto L_067D64;                              /* 0x067D96 dbra d0, $67d64 */
    goto RTS;                                                       /* 0x067D9A rts */
L_067D9C:
    r->d[0] = set_word(r->d[0], 0x2356u);                           /* 0x067D9C move.w #$2356, d0 */
    if (call(m, r, 0x00067DA6u, sKk_048196) < 0) return -1;         /* 0x067DA0 jsr $48196.l */
    r->d[0] = set_word(r->d[0], 0x0003u);                           /* 0x067DA6 move.w #$3, d0 */
    if (call(m, r, 0x00067DB0u, Kk_05FD28) < 0) return -1;          /* 0x067DAA jsr $5fd28.l */
    r->d[0] = set_word(r->d[0], 0x41E2u);                           /* 0x067DB0 move.w #$41e2, d0 */
    if (call(m, r, 0x00067DBAu, Kk_04817C) < 0) return -1;          /* 0x067DB4 jsr $4817c.l */
    r->d[0] = 0x0620001Fu;                                          /* 0x067DBA move.l #$620001f, d0 */
    r->a[0] = 0x00066F04u;                                          /* 0x067DC0 lea.l $66f04.l, a0 */
    if (call(m, r, 0x00067DCCu, Kk_0027FA) < 0) return -1;          /* 0x067DC6 jsr $27fa.l */
    wr32(m, a5 + 0x6A48u, 0u);                                      /* 0x067DCC clr.l $6a48(a5) */
    wr32(m, a5 + 0x6A4Cu, 0u);                                      /* 0x067DD0 clr.l $6a4c(a5) */
    wr8(m, a5 + 0x6A62u, 0u);                                       /* 0x067DD4 clr.b $6a62(a5) */
    wr8(m, a5 + 0x6A51u, 0u);                                       /* 0x067DD8 clr.b $6a51(a5) */
    wr32(m, a5 + 0x677Eu, 0x00000000u);                             /* 0x067DDC move.l #$0, $677e(a5) */
    wr32(m, a5 + 0x6782u, 0x00000000u);                             /* 0x067DE4 move.l #$0, $6782(a5) */
    return yield(m, r, 0x0001u, 0x00067DF4u);                       /* 0x067DEC..0x067DF0 move.w #$1, -(a7) ; jsr $a86.w */
L_067DF4:
    r->a[7] += 2u;                                                  /* 0x067DF4 addq.l #$2, a7 */
    r->d[0] = 0x00000007u;                                          /* 0x067DF6 moveq #$7, d0 */
    if (call(m, r, 0x00067DFEu, Kk_05FB48) < 0) return -1;          /* 0x067DF8 jsr $5fb48.l */
    wr16(m, a5 + 0x677Eu, 0x0000u);                                 /* 0x067DFE move.w #$0, $677e(a5) */
    r->a[0] = 0x0006556Eu;                                          /* 0x067E04 lea.l $6556e.l, a0 */
    r->d[0] = set_word(r->d[0], 0x8003u);                           /* 0x067E0A move.w #$8003, d0 */
    if (call(m, r, 0x00067E14u, Kk_065640) < 0) return -1;          /* 0x067E0E jsr $65640.l */
    r->d[0] = 0x00008006u;                                          /* 0x067E14 move.l #$8006, d0 */
    if (call(m, r, 0x00067E20u, Kk_065640) < 0) return -1;          /* 0x067E1A jsr $65640.l */
    return yield(m, r, 0x0001u, 0x00067E28u);                       /* 0x067E20..0x067E24 move.w #$1, -(a7) ; jsr $a86.w */
L_067E28:
    r->a[7] += 2u;                                                  /* 0x067E28 addq.l #$2, a7 */
    r->d[0] = set_word(r->d[0], 0xFF74u);                           /* 0x067E2A move.w #$ff74, d0 */
    r->d[1] = set_word(r->d[1], 0x0003u);                           /* 0x067E2E move.w #$3, d1 */
    if (call(m, r, 0x00067E38u, Kk_05C6D8) < 0) return -1;          /* 0x067E32 jsr $5c6d8.l */
    if (r->pc == 0x00000A86u) return 0;                             /* start call (D0.w < 0): it never waits, only step calls can */
L_067E38:
    r->d[0] = 0x80008000u;                                          /* 0x067E38 move.l #$80008000, d0 */
    if (call(m, r, 0x00067E44u, Kk_05DBD6) < 0) return -1;          /* 0x067E3E jsr $5dbd6.l */
    if (spawn(m, r, 0x000686A6u, 0x002Bu, 0x00067E52u) < 0) return -1; /* 0x067E44..0x067E52 move.l #$686a6, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
    if (spawn(m, r, 0x0006873Cu, 0x002Bu, 0x00067E62u) < 0) return -1; /* 0x067E54..0x067E62 move.l #$6873c, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
    if (spawn(m, r, 0x000686CCu, 0x002Bu, 0x00067E72u) < 0) return -1; /* 0x067E64..0x067E72 move.l #$686cc, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
    if (enter(m, r, 0x00067E78u, 0x0006AB30u, Kk_06AB12) < 0) return -1; /* 0x067E74 jsr $6ab30(pc) */
    if (r->pc == 0x00000A86u) return 0;
L_067E78:
    if (enter(m, r, 0x00067E7Cu, 0x0006AB44u, Kk_06AB44) < 0) return -1; /* 0x067E78 jsr $6ab44(pc) */
    if (r->pc == 0x00000A86u) return 0;
L_067E7C:
    if (enter(m, r, 0x00067E80u, 0x0006AABCu, Kk_06AABC) < 0) return -1; /* 0x067E7C jsr $6aabc(pc) */
    if (r->pc == 0x00000A86u) return 0;
L_067E80:
    if (spawn(m, r, 0x00064074u, 0x002Bu, 0x00067E8Eu) < 0) return -1; /* 0x067E80..0x067E8E move.l #$64074, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
L_067E90:
    return yield(m, r, 0x0001u, 0x00067E98u);                       /* 0x067E90..0x067E94 move.w #$1, -(a7) ; jsr $a86.w */
L_067E98:
    r->a[7] += 2u;                                                  /* 0x067E98 addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x67C2u) & 0x20u) != 0u) goto L_067E90;        /* 0x067E9A..0x067EA0 btst.b #$5, $67c2(a5) ; bne.b $67e90 */
    push_word(m, r, 0x002Bu);                                       /* 0x067EA2 move.w #$2b, -(a7) */
    if (call(m, r, 0x00067EAAu, Kk_000B56) < 0) return -1;          /* 0x067EA6 jsr $b56.w */
    r->a[7] += 2u;                                                  /* 0x067EAA addq.l #$2, a7 */
    wr8(m, a5 + 0x6A51u, (uint8_t)(rd8(m, a5 + 0x6A51u) + 0x01u));  /* 0x067EAC addq.b #$1, $6a51(a5) */
    r->d[0] = 0x00000006u;                                          /* 0x067EB0 moveq #$6, d0 */
    r->d[4] = 0x00000000u;                                          /* 0x067EB2 moveq #$0, d4 */
    if (call(m, r, 0x00067EBAu, Kk_05FB48) < 0) return -1;          /* 0x067EB4 jsr $5fb48.l */
    r->d[0] = 0x0003000Cu;                                          /* 0x067EBA move.l #$3000c, d0 */
    r->d[4] = 0x00000000u;                                          /* 0x067EC0 moveq #$0, d4 */
    if (call(m, r, 0x00067EC8u, Kk_05FB48) < 0) return -1;          /* 0x067EC2 jsr $5fb48.l */
    r->d[0] = 0x00010008u;                                          /* 0x067EC8 move.l #$10008, d0 */
    r->d[4] = 0x00000001u;                                          /* 0x067ECE moveq #$1, d4 */
    if (call(m, r, 0x00067ED6u, Kk_05FB48) < 0) return -1;          /* 0x067ED0 jsr $5fb48.l */
    r->d[0] = 0x00020009u;                                          /* 0x067ED6 move.l #$20009, d0 */
    r->d[4] = 0x00000001u;                                          /* 0x067EDC moveq #$1, d4 */
    if (call(m, r, 0x00067EE4u, Kk_05FB48) < 0) return -1;          /* 0x067EDE jsr $5fb48.l */
    r->d[0] = 0x0004006Au;                                          /* 0x067EE4 move.l #$4006a, d0 */
    r->d[1] = 0x00000000u;                                          /* 0x067EEA moveq #$0, d1 */
    if (call(m, r, 0x00067EF2u, Kk_05FB48) < 0) return -1;          /* 0x067EEC jsr $5fb48.l */
    r->d[0] = 0x0005006Du;                                          /* 0x067EF2 move.l #$5006d, d0 */
    r->d[1] = 0x00000000u;                                          /* 0x067EF8 moveq #$0, d1 */
    if (call(m, r, 0x00067F00u, Kk_05FB48) < 0) return -1;          /* 0x067EFA jsr $5fb48.l */
    r->d[0] = 0x03A0001Fu;                                          /* 0x067F00 move.l #$3a0001f, d0 */
    r->d[1] = 0x04FF0010u;                                          /* 0x067F06 move.l #$4ff0010, d1 */
    r->a[0] = 0x00066F84u;                                          /* 0x067F0C lea.l $66f84.l, a0 */
    if (call(m, r, 0x00067F18u, Kk_0028AA) < 0) return -1;          /* 0x067F12 jsr $28aa.l */
    push_long(m, r, 0x00067F1Eu); goto L_0028A2;                    /* 0x067F18 jsr $28a2.l */
L_067F1E:
    r->a[0] = 0x0006556Eu;                                          /* 0x067F1E lea.l $6556e.l, a0 */
    r->d[0] = set_word(r->d[0], 0x0000u);                           /* 0x067F24 move.w #$0, d0 */
    if (call(m, r, 0x00067F2Eu, Kk_065640) < 0) return -1;          /* 0x067F28 jsr $65640.l */
    wr32(m, a5 - 0x7ED4u, 0xFF700000u);                             /* 0x067F2E move.l #$ff700000, -$7ed4(a5) */
    wr32(m, a5 - 0x7EE4u, 0x00000000u);                             /* 0x067F36 move.l #$0, -$7ee4(a5) */
    wr32(m, a5 + 0x6A48u, 0x00000000u);                             /* 0x067F3E move.l #$0, $6a48(a5) */
    wr32(m, a5 + 0x6A4Cu, 0x00000000u);                             /* 0x067F46 move.l #$0, $6a4c(a5) */
    if (spawn(m, r, 0x00068256u, 0x002Bu, 0x00067F5Cu) < 0) return -1; /* 0x067F4E..0x067F5C move.l #$68256, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
    return yield(m, r, 0x0004u, 0x00067F66u);                       /* 0x067F5E..0x067F62 move.w #$4, -(a7) ; jsr $a86.w */
L_067F66:
    r->a[7] += 2u;                                                  /* 0x067F66 addq.l #$2, a7 */
    if (spawn(m, r, 0x000688AEu, 0x002Bu, 0x00067F76u) < 0) return -1; /* 0x067F68..0x067F76 move.l #$688ae, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
    if (spawn(m, r, 0x000688F4u, 0x002Bu, 0x00067F86u) < 0) return -1; /* 0x067F78..0x067F86 move.l #$688f4, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
    if (spawn(m, r, 0x00064050u, 0x002Bu, 0x00067F96u) < 0) return -1; /* 0x067F88..0x067F96 move.l #$64050, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
L_067F98:
    return yield(m, r, 0x0001u, 0x00067FA0u);                       /* 0x067F98..0x067F9C move.w #$1, -(a7) ; jsr $a86.w */
L_067FA0:
    r->a[7] += 2u;                                                  /* 0x067FA0 addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x67C2u) & 0x20u) != 0u) goto L_067F98;        /* 0x067FA2..0x067FA8 btst.b #$5, $67c2(a5) ; bne.w $67f98 */
    r->d[0] = set_word(r->d[0], 0xFF75u);                           /* 0x067FAC move.w #$ff75, d0 */
    r->d[1] = set_word(r->d[1], 0x0003u);                           /* 0x067FB0 move.w #$3, d1 */
    if (call(m, r, 0x00067FBAu, Kk_05C6D8) < 0) return -1;          /* 0x067FB4 jsr $5c6d8.l */
    if (r->pc == 0x00000A86u) return 0;                             /* start call (D0.w < 0): it never waits, only step calls can */
L_067FBA:
    if (enter(m, r, 0x00067FBEu, 0x0006AB44u, Kk_06AB44) < 0) return -1; /* 0x067FBA jsr $6ab44(pc) */
    if (r->pc == 0x00000A86u) return 0;
L_067FBE:
    if (spawn(m, r, 0x000685DAu, 0x002Bu, 0x00067FCCu) < 0) return -1; /* 0x067FBE..0x067FCC move.l #$685da, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
    if (enter(m, r, 0x00067FD2u, 0x0006AABCu, Kk_06AABC) < 0) return -1; /* 0x067FCE jsr $6aabc(pc) */
    if (r->pc == 0x00000A86u) return 0;
L_067FD2:
    if (spawn(m, r, 0x00064074u, 0x002Bu, 0x00067FE0u) < 0) return -1; /* 0x067FD2..0x067FE0 move.l #$64074, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
L_067FE2:
    return yield(m, r, 0x0001u, 0x00067FEAu);                       /* 0x067FE2..0x067FE6 move.w #$1, -(a7) ; jsr $a86.w */
L_067FEA:
    r->a[7] += 2u;                                                  /* 0x067FEA addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x67C2u) & 0x20u) != 0u) goto L_067FE2;        /* 0x067FEC..0x067FF2 btst.b #$5, $67c2(a5) ; bne.b $67fe2 */
    push_word(m, r, 0x002Bu);                                       /* 0x067FF4 move.w #$2b, -(a7) */
    if (call(m, r, 0x00067FFCu, Kk_000B56) < 0) return -1;          /* 0x067FF8 jsr $b56.w */
    r->a[7] += 2u;                                                  /* 0x067FFC addq.l #$2, a7 */
    wr8(m, a5 + 0x6A51u, (uint8_t)(rd8(m, a5 + 0x6A51u) + 0x01u));  /* 0x067FFE addq.b #$1, $6a51(a5) */
    wr32(m, a5 - 0x7ED4u, 0x00F00000u);                             /* 0x068002 move.l #$f00000, -$7ed4(a5) */
    r->a[0] = 0x0006556Eu;                                          /* 0x06800A lea.l $6556e.l, a0 */
    r->d[0] = set_word(r->d[0], 0x0001u);                           /* 0x068010 move.w #$1, d0 */
    if (call(m, r, 0x0006801Au, Kk_065640) < 0) return -1;          /* 0x068014 jsr $65640.l */
    r->a[0] = 0x0006524Eu;                                          /* 0x06801A lea.l $6524e.l, a0 */
    r->d[0] = set_word(r->d[0], 0x0002u);                           /* 0x068020 move.w #$2, d0 */
    if (call(m, r, 0x0006802Au, Kk_065640) < 0) return -1;          /* 0x068024 jsr $65640.l */
    r->d[0] = set_word(r->d[0], 0x8003u);                           /* 0x06802A move.w #$8003, d0 */
    if (call(m, r, 0x00068034u, Kk_065640) < 0) return -1;          /* 0x06802E jsr $65640.l */
    r->d[0] = 0x0000006Bu;                                          /* 0x068034 moveq #$6b, d0 */
    if (call(m, r, 0x0006803Cu, Kk_05FB48) < 0) return -1;          /* 0x068036 jsr $5fb48.l */
    r->d[0] = 0x0001006Eu;                                          /* 0x06803C move.l #$1006e, d0 */
    if (call(m, r, 0x00068048u, Kk_05FB48) < 0) return -1;          /* 0x068042 jsr $5fb48.l */
    r->d[0] = 0x0002006Fu;                                          /* 0x068048 move.l #$2006f, d0 */
    r->pc = 0x0006804Eu; return Kk_06804A(m, r);
L_0028A0:
    r->a[7] += 2u;                                                  /* 0x0028A0 addq.l #$2, a7 */
L_0028A2:
    if (rd16(m, a5 - 0x048Eu) != 0u) return yield(m, r, 0x0001u, 0x000028A0u); /* 0x0028A2..0x0028A6 tst.w -$48e(a5) ; bne.b $2898: wait for the fades */
    goto RTS;                                                       /* 0x0028A8 rts */
RTS:
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;
    switch (r->pc) {                                                /* back to a caller inside this file */
    case 0x067CEEu: goto L_067CEE;
    case 0x067CF2u: goto L_067CF2;
    case 0x067D52u: goto L_067D52;
    case 0x067D60u: goto L_067D60;
    case 0x067F1Eu: goto L_067F1E;
    default: return 0;
    }
}
