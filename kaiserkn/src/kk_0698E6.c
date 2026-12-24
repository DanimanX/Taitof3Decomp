/* ROM 0x0698E6, 0x0698F0, 0x0698FA, 0x069904, 0x06990E, 0x069918: debris tasks (animation number, then the common part 0x069922).
 * ROM 0x069BA6: ending scene script (scene 2 of the table 0x066FDE), texts 0x6E to 0x73. The other entries are tasks of this scene and of
 * 0x06956C. ROM 0x0699B2, 0x069ABA: draw one animation.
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

int Kk_0698E6(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x069DECu: goto L_069DEC;
    case 0x069D4Eu: goto L_069D4E;
    case 0x069D04u: goto L_069D04;
    case 0x069CCEu: goto L_069CCE;
    case 0x069C68u: goto L_069C68;
    case 0x069C06u: goto L_069C06;
    case 0x069F3Au: goto L_069F3A;
    case 0x069AC8u: goto L_069AC8;
    case 0x0028A0u: goto L_0028A0;
    case 0x0698E6u: goto L_0698E6;
    case 0x0698F0u: goto L_0698F0;
    case 0x0698FAu: goto L_0698FA;
    case 0x069904u: goto L_069904;
    case 0x06990Eu: goto L_06990E;
    case 0x069918u: goto L_069918;
    case 0x069922u: goto L_069922;
    case 0x069960u: goto L_069960;
    case 0x06997Au: goto L_06997A;
    case 0x069998u: goto L_069998;
    case 0x0699B2u: goto L_0699B2;
    case 0x0699DAu: goto L_0699DA;
    case 0x069A04u: goto L_069A04;
    case 0x069A30u: goto L_069A30;
    case 0x069A36u: goto L_069A36;
    case 0x069A5Cu: goto L_069A5C;
    case 0x069A62u: goto L_069A62;
    case 0x069A8Au: goto L_069A8A;
    case 0x069AB4u: goto L_069AB4;
    case 0x069ABAu: goto L_069ABA;
    case 0x069ADEu: goto L_069ADE;
    case 0x069AF0u: goto L_069AF0;
    case 0x069B0Au: goto L_069B0A;
    case 0x069B10u: goto L_069B10;
    case 0x069B74u: goto L_069B74;
    case 0x069BA0u: goto L_069BA0;
    case 0x069BA6u: goto L_069BA6;
    case 0x069BAAu: goto L_069BAA;
    case 0x069C0Au: goto L_069C0A;
    case 0x069C14u: goto L_069C14;
    case 0x069C6Cu: goto L_069C6C;
    case 0x069C74u: goto L_069C74;
    case 0x069C82u: goto L_069C82;
    case 0x069CD2u: goto L_069CD2;
    case 0x069CD6u: goto L_069CD6;
    case 0x069CF4u: goto L_069CF4;
    case 0x069D08u: goto L_069D08;
    case 0x069D0Cu: goto L_069D0C;
    case 0x069D14u: goto L_069D14;
    case 0x069D20u: goto L_069D20;
    case 0x069D28u: goto L_069D28;
    case 0x069D52u: goto L_069D52;
    case 0x069D5Au: goto L_069D5A;
    case 0x069D90u: goto L_069D90;
    case 0x069D94u: goto L_069D94;
    case 0x069D9Cu: goto L_069D9C;
    case 0x069DB6u: goto L_069DB6;
    case 0x069DC6u: goto L_069DC6;
    case 0x069DF0u: goto L_069DF0;
    case 0x069DF8u: goto L_069DF8;
    case 0x069E06u: goto L_069E06;
    case 0x069E48u: goto L_069E48;
    case 0x069E58u: goto L_069E58;
    case 0x069E8Cu: goto L_069E8C;
    case 0x069E96u: goto L_069E96;
    case 0x069EA4u: goto L_069EA4;
    case 0x069F20u: goto L_069F20;
    case 0x069F44u: goto L_069F44;
    case 0x069F4Cu: goto L_069F4C;
    case 0x069F5Cu: goto L_069F5C;
    case 0x069F6Cu: goto L_069F6C;
    case 0x069F9Cu: goto L_069F9C;
    case 0x069FA2u: goto L_069FA2;
    case 0x069FD0u: goto L_069FD0;
    default: return -1;
    }

L_0698E6:
    r->d[0] = 0x00000107u; goto L_069922;                           /* 0x0698E6 move.l #$107, d0 ; 0x0698EC bra.w $69922 */
L_0698F0:
    r->d[0] = 0x00000208u; goto L_069922;                           /* 0x0698F0 move.l #$208, d0 ; 0x0698F6 bra.w $69922 */
L_0698FA:
    r->d[0] = 0x00000309u; goto L_069922;                           /* 0x0698FA move.l #$309, d0 ; 0x069900 bra.w $69922 */
L_069904:
    r->d[0] = 0x0000040Au; goto L_069922;                           /* 0x069904 move.l #$40a, d0 ; 0x06990A bra.w $69922 */
L_06990E:
    r->d[0] = 0x0000050Bu; goto L_069922;                           /* 0x06990E move.l #$50b, d0 ; 0x069914 bra.w $69922 */
L_069918:
    r->d[0] = 0x0000060Cu; goto L_069922;                           /* 0x069918 move.l #$60c, d0 ; 0x06991E bra.w $69922 */
L_069922:
    if (enter(m, r, 0x00069928u, 0x0006570Au, Kk_06570A) < 0) return -1; /* 0x069922 jsr $6570a.l */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] >> 8)); /* 0x069928 lsr.w #$8, d0 */
    push_long(m, r, r->d[0]);                                       /* 0x06992A movem.l d0, -(a7) */
    if (call(m, r, 0x00069934u, sKk_001FF4) < 0) return -1;         /* 0x06992E jsr $1ff4.l */
    pop_long(m, r, &r->d[2]);                                       /* 0x069934 movem.l (a7)+, d2 */
    if (((uint8_t)r->d[0] & 0x01u) != 0u) goto L_06997A;            /* 0x069938..0x06993E btst.b #$0, d0 ; beq.b $69942 ; bra.w $6997a */
    r->d[0] = 0x00000000u;                                          /* 0x069942 moveq #$0, d0 */
    r->d[1] = 0x00000000u;                                          /* 0x069944 moveq #$0, d1 */
    r->d[4] = 0x0000FFFFu;                                          /* 0x069946 move.l #$ffff, d4 */
L_06994C:
    r->d[0] = r->d[0] + rd32(m, a5 + 0x6A48u);                      /* 0x06994C add.l $6a48(a5), d0 */
    r->d[1] = r->d[1] + rd32(m, a5 + 0x6A4Cu);                      /* 0x069950 add.l $6a4c(a5), d1 */
    push_long(m, r, 0x00069958u); goto L_0699B2;                    /* 0x069954 jsr $699b2(pc) */
L_069958:
    return yield(m, r, 0x0001u, 0x00069960u);                       /* 0x069958..0x06995C move.w #$1, -(a7) ; jsr $a86.w */
L_069960:
    r->a[7] += 2u;                                                  /* 0x069960 addq.l #$2, a7 */
    if ((uint16_t)r->d[4] == 0u) goto L_06996C;                     /* 0x069962..0x069964 tst.w d4 ; beq.b $6996c */
    r->d[4] = r->d[4] - 0x00000505u;                                /* 0x069966 subi.l #$505, d4 */
L_06996C:
    if ((int32_t)r->d[1] < (int32_t)0x00800000u) goto L_06994C;     /* 0x06996C..0x069972 cmpi.l #$800000, d1 ; blt.w $6994c */
    return call(m, r, 0x0006997Au, sKk_000CFE);                     /* 0x069976 jsr $cfe.w */
L_06997A:
    r->d[0] = 0x00000000u;                                          /* 0x06997A moveq #$0, d0 */
    r->d[1] = 0x00000000u;                                          /* 0x06997C moveq #$0, d1 */
    r->d[4] = 0x0000FFFFu;                                          /* 0x06997E move.l #$ffff, d4 */
L_069984:
    r->d[0] = r->d[0] - rd32(m, a5 + 0x6A48u);                      /* 0x069984 sub.l $6a48(a5), d0 */
    r->d[1] = r->d[1] + rd32(m, a5 + 0x6A4Cu);                      /* 0x069988 add.l $6a4c(a5), d1 */
    push_long(m, r, 0x00069990u); goto L_0699B2;                    /* 0x06998C jsr $699b2(pc) */
L_069990:
    return yield(m, r, 0x0001u, 0x00069998u);                       /* 0x069990..0x069994 move.w #$1, -(a7) ; jsr $a86.w */
L_069998:
    r->a[7] += 2u;                                                  /* 0x069998 addq.l #$2, a7 */
    if ((uint16_t)r->d[4] == 0u) goto L_0699A4;                     /* 0x06999A..0x06999C tst.w d4 ; beq.b $699a4 */
    r->d[4] = r->d[4] - 0x00000505u;                                /* 0x06999E subi.l #$505, d4 */
L_0699A4:
    if ((int32_t)r->d[1] < (int32_t)0x00800000u) goto L_069984;     /* 0x0699A4..0x0699AA cmpi.l #$800000, d1 ; blt.w $69984 */
    return call(m, r, 0x000699B2u, sKk_000CFE);                     /* 0x0699AE jsr $cfe.w */
L_0699B2:
    push_long(m, r, r->d[4]);                                       /* 0x0699B2 movem.l d0-d4, -(a7) */
    push_long(m, r, r->d[3]);
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);
    r->d[4] = (r->d[4] << 16) | (r->d[4] >> 16);                    /* 0x0699B6 swap d4 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                    /* 0x0699B8 swap d0 */
    r->d[1] = (r->d[1] << 16) | (r->d[1] >> 16);                    /* 0x0699BA swap d1 */
    wr16(m, a5 + 0x677Eu, (uint16_t)r->d[0]);                       /* 0x0699BC move.w d0, $677e(a5) */
    wr16(m, a5 + 0x6782u, (uint16_t)r->d[1]);                       /* 0x0699C0 move.w d1, $6782(a5) */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[2]);                 /* 0x0699C4 move.w d2, d0 */
    if (call(m, r, 0x000699CCu, Kk_065752) < 0) return -1;          /* 0x0699C6 jsr $65752.l */
    pop_long(m, r, &r->d[0]);                                       /* 0x0699CC movem.l (a7)+, d0-d4 */
    pop_long(m, r, &r->d[1]);
    pop_long(m, r, &r->d[2]);
    pop_long(m, r, &r->d[3]);
    pop_long(m, r, &r->d[4]);
    wr16(m, a5 + 0x677Eu, 0u);                                      /* 0x0699D0 clr.w $677e(a5) */
    wr16(m, a5 + 0x6782u, 0u);                                      /* 0x0699D4 clr.w $6782(a5) */
    goto RTS;                                                       /* 0x0699D8 rts */
L_0699DA:
    r->d[1] = 0x00008000u;                                          /* 0x0699DA move.l #$8000, d1 */
    r->d[3] = 0x00000000u;                                          /* 0x0699E0 moveq #$0, d3 */
L_0699E2:
    r->d[2] = set_word(r->d[2], 0x0008u);                           /* 0x0699E2 move.w #$8, d2 */
L_0699E6:
    r->d[3] = r->d[3] - r->d[1];                                    /* 0x0699E6 sub.l d1, d3 */
    wr32(m, a5 + 0x6782u, r->d[3]);                                 /* 0x0699E8 move.l d3, $6782(a5) */
    r->d[0] = set_word(r->d[0], 0x0000u);                           /* 0x0699EC move.w #$0, d0 */
    if (call(m, r, 0x000699F6u, Kk_065752) < 0) return -1;          /* 0x0699F0 jsr $65752.l */
    wr16(m, a5 + 0x6782u, 0x0000u);                                 /* 0x0699F6 move.w #$0, $6782(a5) */
    return yield(m, r, 0x0001u, 0x00069A04u);                       /* 0x0699FC..0x069A00 move.w #$1, -(a7) ; jsr $a86.w */
L_069A04:
    r->a[7] += 2u;                                                  /* 0x069A04 addq.l #$2, a7 */
    if (dbra(&r->d[2])) goto L_0699E6;                              /* 0x069A06 dbra d2, $699e6 */
    r->d[1] = (uint32_t)(0u - r->d[1]);                             /* 0x069A0A neg.l d1 */
    if ((rd8(m, a5 + 0x67C2u) & 0x08u) == 0u) goto L_0699E2;        /* 0x069A0C..0x069A12 btst.b #$3, $67c2(a5) ; beq.b $699e2 */
L_069A14:
    wr32(m, a5 + 0x6782u, r->d[3]);                                 /* 0x069A14 move.l d3, $6782(a5) */
    r->d[0] = set_word(r->d[0], 0x0000u);                           /* 0x069A18 move.w #$0, d0 */
    if (call(m, r, 0x00069A22u, Kk_065752) < 0) return -1;          /* 0x069A1C jsr $65752.l */
    wr16(m, a5 + 0x6782u, 0x0000u);                                 /* 0x069A22 move.w #$0, $6782(a5) */
    return yield(m, r, 0x0001u, 0x00069A30u);                       /* 0x069A28..0x069A2C move.w #$1, -(a7) ; jsr $a86.w */
L_069A30:
    r->a[7] += 2u; goto L_069A14;                                   /* 0x069A30 addq.l #$2, a7 ; 0x069A32 bra.w $69a14 */
L_069A36:
    r->d[0] = 0x80050000u;                                          /* 0x069A36 move.l #$80050000, d0 */
    if ((rd8(m, a5 + 0x67C2u) & 0x08u) == 0u) goto L_069A4A;        /* 0x069A3C..0x069A42 btst.b #$3, $67c2(a5) ; beq.b $69a4a */
    r->d[0] = 0x000A0000u;                                          /* 0x069A44 move.l #$a0000, d0 */
L_069A4A:
    r->d[4] = rd32(m, a5 + 0x6A48u);                                /* 0x069A4A move.l $6a48(a5), d4 */
    if (call(m, r, 0x00069A54u, Kk_065752) < 0) return -1;          /* 0x069A4E jsr $65752.l */
    return yield(m, r, 0x0001u, 0x00069A5Cu);                       /* 0x069A54..0x069A58 move.w #$1, -(a7) ; jsr $a86.w */
L_069A5C:
    r->a[7] += 2u; goto L_069A36;                                   /* 0x069A5C addq.l #$2, a7 ; 0x069A5E bra.w $69a36 */
L_069A62:
    r->d[7] = set_word(r->d[7], 0x0030u);                           /* 0x069A62 move.w #$30, d7 */
L_069A66:
    r->d[0] = 0x80010202u;                                          /* 0x069A66 move.l #$80010202, d0 */
    r->d[4] = rd32(m, a5 + 0x6A48u);                                /* 0x069A6C move.l $6a48(a5), d4 */
    wr16(m, a5 + 0x6782u, rd16(m, a5 + 0x6A4Cu));                   /* 0x069A70 move.w $6a4c(a5), $6782(a5) */
    if (call(m, r, 0x00069A7Cu, Kk_065752) < 0) return -1;          /* 0x069A76 jsr $65752.l */
    wr16(m, a5 + 0x6782u, 0x0000u);                                 /* 0x069A7C move.w #$0, $6782(a5) */
    return yield(m, r, 0x0001u, 0x00069A8Au);                       /* 0x069A82..0x069A86 move.w #$1, -(a7) ; jsr $a86.w */
L_069A8A:
    r->a[7] += 2u;                                                  /* 0x069A8A addq.l #$2, a7 */
    if (dbra(&r->d[7])) goto L_069A66;                              /* 0x069A8C dbra d7, $69a66 */
L_069A90:
    r->d[0] = 0x000A0202u;                                          /* 0x069A90 move.l #$a0202, d0 */
    r->d[4] = rd32(m, a5 + 0x6A48u);                                /* 0x069A96 move.l $6a48(a5), d4 */
    wr16(m, a5 + 0x6782u, rd16(m, a5 + 0x6A4Cu));                   /* 0x069A9A move.w $6a4c(a5), $6782(a5) */
    if (call(m, r, 0x00069AA6u, Kk_065752) < 0) return -1;          /* 0x069AA0 jsr $65752.l */
    wr16(m, a5 + 0x6782u, 0x0000u);                                 /* 0x069AA6 move.w #$0, $6782(a5) */
    return yield(m, r, 0x0001u, 0x00069AB4u);                       /* 0x069AAC..0x069AB0 move.w #$1, -(a7) ; jsr $a86.w */
L_069AB4:
    r->a[7] += 2u; goto L_069A90;                                   /* 0x069AB4 addq.l #$2, a7 ; 0x069AB6 bra.w $69a90 */
L_069ABA:
    r->d[0] = 0x80030101u;                                          /* 0x069ABA move.l #$80030101, d0 */
    if (call(m, r, 0x00069AC6u, Kk_065752) < 0) return -1;          /* 0x069AC0 jsr $65752.l */
    goto RTS;                                                       /* 0x069AC6 rts */
L_069AC8:
    wr32(m, a5 + 0x6A4Cu, rd32(m, a5 + 0x6A4Cu) + 0x00004800u);     /* 0x069AC8 addi.l #$4800, $6a4c(a5) */
    wr16(m, a5 + 0x6A48u, (uint16_t)(rd16(m, a5 + 0x6A48u) + 0x0101u)); /* 0x069AD0 addi.w #$101, $6a48(a5) */
    return yield(m, r, 0x0002u, 0x00069ADEu);                       /* 0x069AD6..0x069ADA move.w #$2, -(a7) ; jsr $a86.w */
L_069ADE:
    r->a[7] += 2u;                                                  /* 0x069ADE addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x67C2u) & 0x08u) == 0u) goto L_069AC8;        /* 0x069AE0..0x069AE6 btst.b #$3, $67c2(a5) ; beq.b $69ac8 */
    return yield(m, r, 0x0050u, 0x00069AF0u);                       /* 0x069AE8..0x069AEC move.w #$50, -(a7) ; jsr $a86.w */
L_069AF0:
    r->a[7] += 2u;                                                  /* 0x069AF0 addq.l #$2, a7 */
    if (spawn(m, r, 0x00069B10u, 0x002Bu, 0x00069B00u) < 0) return -1; /* 0x069AF2..0x069B00 move.l #$69b10, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
    return yield(m, r, 0x0001u, 0x00069B0Au);                       /* 0x069B02..0x069B06 move.w #$1, -(a7) ; jsr $a86.w */
L_069B0A:
    r->a[7] += 2u;                                                  /* 0x069B0A addq.l #$2, a7 */
    return call(m, r, 0x00069B10u, sKk_000CFE);                     /* 0x069B0C jsr $cfe.w */
L_069B10:
    r->d[0] = 0xFF120000u;                                          /* 0x069B10 move.l #$ff120000, d0 */
    if (call(m, r, 0x00069B1Cu, Kk_05DE70) < 0) return -1;          /* 0x069B16 jsr $5de70.l */
    r->d[4] = rd32(m, a5 + 0x6A48u);                                /* 0x069B1C move.l $6a48(a5), d4 */
L_069B20:
    push_long(m, r, r->d[4]);                                       /* 0x069B20 movem.l d4, -(a7) */
    r->d[0] = 0x00120000u;                                          /* 0x069B24 move.l #$120000, d0 */
    if (call(m, r, 0x00069B30u, Kk_05DE70) < 0) return -1;          /* 0x069B2A jsr $5de70.l */
    wr16(m, a5 + 0x677Eu, (uint16_t)r->d[1]);                       /* 0x069B30 move.w d1, $677e(a5) */
    r->d[1] = (r->d[1] << 16) | (r->d[1] >> 16);                    /* 0x069B34 swap d1 */
    wr16(m, a5 + 0x6782u, (uint16_t)r->d[1]);                       /* 0x069B36 move.w d1, $6782(a5) */
    r->d[1] = (r->d[1] << 16) | (r->d[1] >> 16);                    /* 0x069B3A swap d1 */
    pop_long(m, r, &r->d[4]);                                       /* 0x069B3C movem.l (a7)+, d4 */
    if (r->d[4] == 0x00000000u) goto L_069B7A;                      /* 0x069B40..0x069B46 cmpi.l #$0, d4 ; beq.b $69b7a */
    r->d[4] = r->d[4] - 0x01010000u;                                /* 0x069B48 subi.l #$1010000, d4 */
    if (r->d[4] == 0x00000000u) goto L_069B7A;                      /* 0x069B4E..0x069B54 cmpi.l #$0, d4 ; beq.b $69b7a */
    r->d[4] = r->d[4] - 0x01010000u;                                /* 0x069B56 subi.l #$1010000, d4 */
    push_long(m, r, 0x00069B60u); goto L_069ABA;                    /* 0x069B5C jsr $69aba(pc) */
L_069B60:
    wr16(m, a5 + 0x677Eu, 0x0000u);                                 /* 0x069B60 move.w #$0, $677e(a5) */
    wr16(m, a5 + 0x6782u, 0x0000u);                                 /* 0x069B66 move.w #$0, $6782(a5) */
    return yield(m, r, 0x0001u, 0x00069B74u);                       /* 0x069B6C..0x069B70 move.w #$1, -(a7) ; jsr $a86.w */
L_069B74:
    r->a[7] += 2u; goto L_069B20;                                   /* 0x069B74 addq.l #$2, a7 ; 0x069B76 bra.w $69b20 */
L_069B7A:
    wr16(m, a5 + 0x677Eu, (uint16_t)r->d[1]);                       /* 0x069B7A move.w d1, $677e(a5) */
    r->d[1] = (r->d[1] << 16) | (r->d[1] >> 16);                    /* 0x069B7E swap d1 */
    wr16(m, a5 + 0x6782u, (uint16_t)r->d[1]);                       /* 0x069B80 move.w d1, $6782(a5) */
    r->d[1] = (r->d[1] << 16) | (r->d[1] >> 16);                    /* 0x069B84 swap d1 */
    r->d[4] = 0x00000000u;                                          /* 0x069B86 moveq #$0, d4 */
    push_long(m, r, 0x00069B8Cu); goto L_069ABA;                    /* 0x069B88 jsr $69aba(pc) */
L_069B8C:
    wr16(m, a5 + 0x677Eu, 0x0000u);                                 /* 0x069B8C move.w #$0, $677e(a5) */
    wr16(m, a5 + 0x6782u, 0x0000u);                                 /* 0x069B92 move.w #$0, $6782(a5) */
    return yield(m, r, 0x0001u, 0x00069BA0u);                       /* 0x069B98..0x069B9C move.w #$1, -(a7) ; jsr $a86.w */
L_069BA0:
    r->a[7] += 2u; goto L_069B7A;                                   /* 0x069BA0 addq.l #$2, a7 ; 0x069BA2 bra.w $69b7a */
L_069BA6:
    if (enter(m, r, 0x00069BAAu, 0x0006AB30u, Kk_06AB12) < 0) return -1; /* 0x069BA6 jsr $6ab30(pc) */
    if (r->pc == 0x00000A86u) return 0;
L_069BAA:
    r->d[0] = set_word(r->d[0], 0x3467u);                           /* 0x069BAA move.w #$3467, d0 */
    if (call(m, r, 0x00069BB4u, sKk_048196) < 0) return -1;         /* 0x069BAE jsr $48196.l */
    r->d[0] = set_word(r->d[0], 0x21EFu);                           /* 0x069BB4 move.w #$21ef, d0 */
    if (call(m, r, 0x00069BBEu, Kk_04817C) < 0) return -1;          /* 0x069BB8 jsr $4817c.l */
    wr32(m, a5 + 0x6A48u, 0u);                                      /* 0x069BBE clr.l $6a48(a5) */
    wr32(m, a5 + 0x6A4Cu, 0u);                                      /* 0x069BC2 clr.l $6a4c(a5) */
    wr8(m, a5 + 0x6A62u, 0u);                                       /* 0x069BC6 clr.b $6a62(a5) */
    wr8(m, a5 + 0x6A51u, 0u);                                       /* 0x069BCA clr.b $6a51(a5) */
    wr32(m, a5 + 0x677Eu, 0x00000000u);                             /* 0x069BCE move.l #$0, $677e(a5) */
    wr32(m, a5 + 0x6782u, 0x00000000u);                             /* 0x069BD6 move.l #$0, $6782(a5) */
    if (spawn(m, r, 0x0006A196u, 0x002Bu, 0x00069BECu) < 0) return -1; /* 0x069BDE..0x069BEC move.l #$6a196, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
    r->d[0] = set_word(r->d[0], 0x0003u);                           /* 0x069BEE move.w #$3, d0 */
    if (call(m, r, 0x00069BF8u, Kk_05FD28) < 0) return -1;          /* 0x069BF2 jsr $5fd28.l */
    r->d[0] = set_word(r->d[0], 0xFF6Eu);                           /* 0x069BF8 move.w #$ff6e, d0 */
    r->d[1] = set_word(r->d[1], 0x0003u);                           /* 0x069BFC move.w #$3, d1 */
    if (call(m, r, 0x00069C06u, Kk_05C6D8) < 0) return -1;          /* 0x069C00 jsr $5c6d8.l */
    if (r->pc == 0x00000A86u) return 0;
L_069C06:
    if (enter(m, r, 0x00069C0Au, 0x0006AB44u, Kk_06AB44) < 0) return -1; /* 0x069C06 jsr $6ab44(pc) */
    if (r->pc == 0x00000A86u) return 0;
L_069C0A:
    wr16(m, a5 - 0x7EE4u, 0x0078u);                                 /* 0x069C0A move.w #$78, -$7ee4(a5) */
    if (enter(m, r, 0x00069C14u, 0x0006AABCu, Kk_06AABC) < 0) return -1; /* 0x069C10 jsr $6aabc(pc) */
    if (r->pc == 0x00000A86u) return 0;
L_069C14:
    if (call(m, r, 0x00069C1Au, sKk_0024D6) < 0) return -1;         /* 0x069C14 jsr $24d6.l */
    r->a[0] = 0x000654B0u;                                          /* 0x069C1A lea.l $654b0.l, a0 */
    r->d[0] = set_word(r->d[0], 0x8001u);                           /* 0x069C20 move.w #$8001, d0 */
    if (call(m, r, 0x00069C2Au, Kk_065640) < 0) return -1;          /* 0x069C24 jsr $65640.l */
    r->d[0] = 0x00000003u;                                          /* 0x069C2A moveq #$3, d0 */
    if (enter(m, r, 0x00069C32u, 0x0006570Au, Kk_06570A) < 0) return -1; /* 0x069C2C jsr $6570a.l */
    r->d[0] = 0x00000104u;                                          /* 0x069C32 move.l #$104, d0 */
    if (enter(m, r, 0x00069C3Eu, 0x0006570Au, Kk_06570A) < 0) return -1; /* 0x069C38 jsr $6570a.l */
    r->d[0] = 0x00000205u;                                          /* 0x069C3E move.l #$205, d0 */
    if (enter(m, r, 0x00069C4Au, 0x0006570Au, Kk_06570A) < 0) return -1; /* 0x069C44 jsr $6570a.l */
    if (spawn(m, r, 0x0006A972u, 0x0064u, 0x00069C58u) < 0) return -1; /* 0x069C4A..0x069C58 move.l #$6a972, -(a7) ; move.w #$64, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
    r->d[0] = set_word(r->d[0], 0xFF6Fu);                           /* 0x069C5A move.w #$ff6f, d0 */
    r->d[1] = set_word(r->d[1], 0x0003u);                           /* 0x069C5E move.w #$3, d1 */
    if (call(m, r, 0x00069C68u, Kk_05C6D8) < 0) return -1;          /* 0x069C62 jsr $5c6d8.l */
    if (r->pc == 0x00000A86u) return 0;
L_069C68:
    if (enter(m, r, 0x00069C6Cu, 0x0006AB44u, Kk_06AB44) < 0) return -1; /* 0x069C68 jsr $6ab44(pc) */
    if (r->pc == 0x00000A86u) return 0;
L_069C6C:
    return yield(m, r, 0x0001u, 0x00069C74u);                       /* 0x069C6C..0x069C70 move.w #$1, -(a7) ; jsr $a86.w */
L_069C74:
    r->a[7] += 2u;                                                  /* 0x069C74 addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x67C2u) & 0x40u) != 0u) goto L_069C6C;        /* 0x069C76..0x069C7C btst.b #$6, $67c2(a5) ; bne.b $69c6c */
    if (enter(m, r, 0x00069C82u, 0x0006AABCu, Kk_06AABC) < 0) return -1; /* 0x069C7E jsr $6aabc(pc) */
    if (r->pc == 0x00000A86u) return 0;
L_069C82:
    wr32(m, a5 + 0x6A48u, 0u);                                      /* 0x069C82 clr.l $6a48(a5) */
    wr32(m, a5 + 0x6A4Cu, 0u);                                      /* 0x069C86 clr.l $6a4c(a5) */
    if (spawn(m, r, 0x00069FA2u, 0x002Bu, 0x00069C98u) < 0) return -1; /* 0x069C8A..0x069C98 move.l #$69fa2, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
    if (spawn(m, r, 0x00069FE4u, 0x002Bu, 0x00069CA8u) < 0) return -1; /* 0x069C9A..0x069CA8 move.l #$69fe4, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
    wr8(m, a5 + 0x67C2u, (uint8_t)(rd8(m, a5 + 0x67C2u) | 0x10u));  /* 0x069CAA bset.b #$4, $67c2(a5) */
    if (spawn(m, r, 0x0006A06Cu, 0x002Bu, 0x00069CBEu) < 0) return -1; /* 0x069CB0..0x069CBE move.l #$6a06c, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
    r->d[0] = set_word(r->d[0], 0xFF70u);                           /* 0x069CC0 move.w #$ff70, d0 */
    r->d[1] = set_word(r->d[1], 0x0003u);                           /* 0x069CC4 move.w #$3, d1 */
    if (call(m, r, 0x00069CCEu, Kk_05C6D8) < 0) return -1;          /* 0x069CC8 jsr $5c6d8.l */
    if (r->pc == 0x00000A86u) return 0;
L_069CCE:
    if (enter(m, r, 0x00069CD2u, 0x0006AB44u, Kk_06AB44) < 0) return -1; /* 0x069CCE jsr $6ab44(pc) */
    if (r->pc == 0x00000A86u) return 0;
L_069CD2:
    if (enter(m, r, 0x00069CD6u, 0x0006AABCu, Kk_06AABC) < 0) return -1; /* 0x069CD2 jsr $6aabc(pc) */
    if (r->pc == 0x00000A86u) return 0;
L_069CD6:
    wr8(m, a5 + 0x67C2u, (uint8_t)(rd8(m, a5 + 0x67C2u) & ~0x10u)); /* 0x069CD6 bclr.b #$4, $67c2(a5) */
    if (spawn(m, r, 0x0006A086u, 0x002Bu, 0x00069CEAu) < 0) return -1; /* 0x069CDC..0x069CEA move.l #$6a086, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
    return yield(m, r, 0x0020u, 0x00069CF4u);                       /* 0x069CEC..0x069CF0 move.w #$20, -(a7) ; jsr $a86.w */
L_069CF4:
    r->a[7] += 2u;                                                  /* 0x069CF4 addq.l #$2, a7 */
    r->d[0] = set_word(r->d[0], 0xFF71u);                           /* 0x069CF6 move.w #$ff71, d0 */
    r->d[1] = set_word(r->d[1], 0x0003u);                           /* 0x069CFA move.w #$3, d1 */
    if (call(m, r, 0x00069D04u, Kk_05C6D8) < 0) return -1;          /* 0x069CFE jsr $5c6d8.l */
    if (r->pc == 0x00000A86u) return 0;
L_069D04:
    if (enter(m, r, 0x00069D08u, 0x0006AB44u, Kk_06AB44) < 0) return -1; /* 0x069D04 jsr $6ab44(pc) */
    if (r->pc == 0x00000A86u) return 0;
L_069D08:
    if (enter(m, r, 0x00069D0Cu, 0x0006AABCu, Kk_06AABC) < 0) return -1; /* 0x069D08 jsr $6aabc(pc) */
    if (r->pc == 0x00000A86u) return 0;
L_069D0C:
    return yield(m, r, 0x0020u, 0x00069D14u);                       /* 0x069D0C..0x069D10 move.w #$20, -(a7) ; jsr $a86.w */
L_069D14:
    r->a[7] += 2u;                                                  /* 0x069D14 addq.l #$2, a7 */
    if (rd16(m, 0x001FFFFEu) != 0x0001u) goto L_069D5C;             /* 0x069D16..0x069D1E cmpi.w #$1, $1ffffe.l ; bne.b $69d5c */
L_069D20:
    return yield(m, r, 0x0010u, 0x00069D28u);                       /* 0x069D20..0x069D24 move.w #$10, -(a7) ; jsr $a86.w */
L_069D28:
    r->a[7] += 2u;                                                  /* 0x069D28 addq.l #$2, a7 */
    wr8(m, a5 + 0x67C2u, (uint8_t)(rd8(m, a5 + 0x67C2u) | 0x10u));  /* 0x069D2A bset.b #$4, $67c2(a5) */
    if (spawn(m, r, 0x0006A06Cu, 0x002Bu, 0x00069D3Eu) < 0) return -1; /* 0x069D30..0x069D3E move.l #$6a06c, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
    r->d[0] = set_word(r->d[0], 0xFF72u);                           /* 0x069D40 move.w #$ff72, d0 */
    r->d[1] = set_word(r->d[1], 0x0003u);                           /* 0x069D44 move.w #$3, d1 */
    if (call(m, r, 0x00069D4Eu, Kk_05C6D8) < 0) return -1;          /* 0x069D48 jsr $5c6d8.l */
    if (r->pc == 0x00000A86u) return 0;
L_069D4E:
    if (enter(m, r, 0x00069D52u, 0x0006AB72u, Kk_06AB44) < 0) return -1; /* 0x069D4E jsr $6ab72(pc) */
    if (r->pc == 0x00000A86u) return 0;
L_069D52:
    return yield(m, r, 0x0060u, 0x00069D5Au);                       /* 0x069D52..0x069D56 move.w #$60, -(a7) ; jsr $a86.w */
L_069D5A:
    r->a[7] += 2u;                                                  /* 0x069D5A addq.l #$2, a7 */
L_069D5C:
    if (spawn(m, r, 0x0006A00Cu, 0x002Bu, 0x00069D6Au) < 0) return -1; /* 0x069D5C..0x069D6A move.l #$6a00c, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
    if (spawn(m, r, 0x0006A08Cu, 0x002Bu, 0x00069D7Au) < 0) return -1; /* 0x069D6C..0x069D7A move.l #$6a08c, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
    if (spawn(m, r, 0x0006A072u, 0x002Bu, 0x00069D8Au) < 0) return -1; /* 0x069D7C..0x069D8A move.l #$6a072, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
    if (enter(m, r, 0x00069D90u, 0x0006AB44u, Kk_06AB44) < 0) return -1; /* 0x069D8C jsr $6ab44(pc) */
    if (r->pc == 0x00000A86u) return 0;
L_069D90:
    if (enter(m, r, 0x00069D94u, 0x0006AABCu, Kk_06AABC) < 0) return -1; /* 0x069D90 jsr $6aabc(pc) */
    if (r->pc == 0x00000A86u) return 0;
L_069D94:
    return yield(m, r, 0x0010u, 0x00069D9Cu);                       /* 0x069D94..0x069D98 move.w #$10, -(a7) ; jsr $a86.w */
L_069D9C:
    r->a[7] += 2u;                                                  /* 0x069D9C addq.l #$2, a7 */
    if (spawn(m, r, 0x00069F44u, 0x002Bu, 0x00069DACu) < 0) return -1; /* 0x069D9E..0x069DAC move.l #$69f44, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
    return yield(m, r, 0x009Fu, 0x00069DB6u);                       /* 0x069DAE..0x069DB2 move.w #$9f, -(a7) ; jsr $a86.w */
L_069DB6:
    r->a[7] += 2u;                                                  /* 0x069DB6 addq.l #$2, a7 */
    wr8(m, a5 + 0x67C2u, (uint8_t)(rd8(m, a5 + 0x67C2u) | 0x08u));  /* 0x069DB8 bset.b #$3, $67c2(a5) */
    return yield(m, r, 0x0001u, 0x00069DC6u);                       /* 0x069DBE..0x069DC2 move.w #$1, -(a7) ; jsr $a86.w */
L_069DC6:
    r->a[7] += 2u;                                                  /* 0x069DC6 addq.l #$2, a7 */
    wr8(m, a5 + 0x67C2u, (uint8_t)(rd8(m, a5 + 0x67C2u) & ~0x10u)); /* 0x069DC8 bclr.b #$4, $67c2(a5) */
    if (spawn(m, r, 0x0006A0D6u, 0x002Bu, 0x00069DDCu) < 0) return -1; /* 0x069DCE..0x069DDC move.l #$6a0d6, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
    r->d[0] = set_word(r->d[0], 0xFF73u);                           /* 0x069DDE move.w #$ff73, d0 */
    r->d[1] = set_word(r->d[1], 0x0003u);                           /* 0x069DE2 move.w #$3, d1 */
    if (call(m, r, 0x00069DECu, Kk_05C6D8) < 0) return -1;          /* 0x069DE6 jsr $5c6d8.l */
    if (r->pc == 0x00000A86u) return 0;
L_069DEC:
    if (enter(m, r, 0x00069DF0u, 0x0006AB44u, Kk_06AB44) < 0) return -1; /* 0x069DEC jsr $6ab44(pc) */
    if (r->pc == 0x00000A86u) return 0;
L_069DF0:
    return yield(m, r, 0x0001u, 0x00069DF8u);                       /* 0x069DF0..0x069DF4 move.w #$1, -(a7) ; jsr $a86.w */
L_069DF8:
    r->a[7] += 2u;                                                  /* 0x069DF8 addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x67C2u) & 0x08u) == 0u) goto L_069DF0; else { r->pc = 0x0006AB12u; return Kk_06AB12(m, r); } /* 0x069DFA..0x069E02 btst.b #$3, $67c2(a5) ; beq.b $69df0 ; bra.w $6ab12 */
L_069E06:
    r->d[4] = 0x00010080u;                                          /* 0x069E06 move.l #$10080, d4 */
    r->d[0] = set_word(r->d[0], 0x0800u);                           /* 0x069E0C move.w #$800, d0 */
    r->d[1] = set_word(r->d[1], 0x0004u);                           /* 0x069E10 move.w #$4, d1 */
    r->d[3] = set_word(r->d[3], 0x0005u);                           /* 0x069E14 move.w #$5, d3 */
L_069E18:
    r->d[2] = set_word(r->d[2], 0x0010u);                           /* 0x069E18 move.w #$10, d2 */
L_069E1C:
    push_long(m, r, r->d[3]);                                       /* 0x069E1C movem.l d0-d3, -(a7) */
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);
    r->d[2] = set_word(r->d[2], 0x0098u);                           /* 0x069E20 move.w #$98, d2 */
    r->d[3] = set_word(r->d[3], 0x0088u);                           /* 0x069E24 move.w #$88, d3 */
    if (call(m, r, 0x00069E2Eu, sKk_0481EE) < 0) return -1;         /* 0x069E28 jsr $481ee.l */
    if (call(m, r, 0x00069E34u, Kk_048246) < 0) return -1;          /* 0x069E2E jsr $48246.l */
    wr32(m, a5 - 0x7ED4u, r->d[2]);                                 /* 0x069E34 move.l d2, -$7ed4(a5) */
    wr32(m, a5 - 0x7EDCu, r->d[3]);                                 /* 0x069E38 move.l d3, -$7edc(a5) */
    pop_long(m, r, &r->d[0]);                                       /* 0x069E3C movem.l (a7)+, d0-d3 */
    pop_long(m, r, &r->d[1]);
    pop_long(m, r, &r->d[2]);
    pop_long(m, r, &r->d[3]);
    return yield(m, r, 0x0001u, 0x00069E48u);                       /* 0x069E40..0x069E44 move.w #$1, -(a7) ; jsr $a86.w */
L_069E48:
    r->a[7] += 2u;                                                  /* 0x069E48 addq.l #$2, a7 */
    if ((uint16_t)r->d[3] != 0x0000u) goto L_069E5A;                /* 0x069E4A..0x069E4E cmpi.w #$0, d3 ; bne.b $69e5a */
    return yield(m, r, 0x0002u, 0x00069E58u);                       /* 0x069E50..0x069E54 move.w #$2, -(a7) ; jsr $a86.w */
L_069E58:
    r->a[7] += 2u;                                                  /* 0x069E58 addq.l #$2, a7 */
L_069E5A:
    r->d[4] = set_word(r->d[4], (uint16_t)((uint16_t)r->d[4] + (uint16_t)r->d[0])); /* 0x069E5A add.w d0, d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)((uint16_t)r->d[4] - (uint16_t)r->d[1])); /* 0x069E5C sub.w d1, d4 */
    if (dbra(&r->d[2])) goto L_069E1C;                              /* 0x069E5E dbra d2, $69e1c */
    r->d[0] = set_word(r->d[0], (uint16_t)(0u - (uint16_t)r->d[0])); /* 0x069E62 neg.w d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)(0u - (uint16_t)r->d[1])); /* 0x069E64 neg.w d1 */
    if ((uint16_t)r->d[3] != 0x0001u) goto L_069E8E;                /* 0x069E66..0x069E6A cmpi.w #$1, d3 ; bne.b $69e8e */
    push_long(m, r, r->d[3]);                                       /* 0x069E6C movem.l d0-d3, -(a7) */
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);
    if (spawn(m, r, 0x00069E96u, 0x0064u, 0x00069E7Eu) < 0) return -1; /* 0x069E70..0x069E7E move.l #$69e96, -(a7) ; move.w #$64, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
    pop_long(m, r, &r->d[0]);                                       /* 0x069E80 movem.l (a7)+, d0-d3 */
    pop_long(m, r, &r->d[1]);
    pop_long(m, r, &r->d[2]);
    pop_long(m, r, &r->d[3]);
    return yield(m, r, 0x0001u, 0x00069E8Cu);                       /* 0x069E84..0x069E88 move.w #$1, -(a7) ; jsr $a86.w */
L_069E8C:
    r->a[7] += 2u;                                                  /* 0x069E8C addq.l #$2, a7 */
L_069E8E:
    if (dbra(&r->d[3])) goto L_069E18;                              /* 0x069E8E dbra d3, $69e18 */
    return call(m, r, 0x00069E96u, sKk_000CFE);                     /* 0x069E92 jsr $cfe.w */
L_069E96:
    wr8(m, a5 + 0x67C2u, (uint8_t)(rd8(m, a5 + 0x67C2u) | 0x40u));  /* 0x069E96 bset.b #$6, $67c2(a5) */
    return yield(m, r, 0x0001u, 0x00069EA4u);                       /* 0x069E9C..0x069EA0 move.w #$1, -(a7) ; jsr $a86.w */
L_069EA4:
    r->a[7] += 2u;                                                  /* 0x069EA4 addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x67C2u) & 0x80u) != 0u) goto L_069F3A;        /* 0x069EA6..0x069EAC btst.b #$7, $67c2(a5) ; bne.w $69f3a */
    r->d[0] = set_word(r->d[0], 0x0030u);                           /* 0x069EB0 move.w #$30, d0 */
L_069EB4:
    push_long(m, r, r->d[0]);                                       /* 0x069EB4 movem.l d0, -(a7) */
    r->d[0] = 0x03A0001Fu;                                          /* 0x069EB8 move.l #$3a0001f, d0 */
    r->d[1] = 0x10040010u;                                          /* 0x069EBE move.l #$10040010, d1 */
    r->a[0] = 0x00066E04u;                                          /* 0x069EC4 lea.l $66e04.l, a0 */
    if (call(m, r, 0x00069ED0u, Kk_0028AA) < 0) return -1;          /* 0x069ECA jsr $28aa.l */
    r->d[0] = 0x03C0001Fu;                                          /* 0x069ED0 move.l #$3c0001f, d0 */
    r->d[1] = 0x10040010u;                                          /* 0x069ED6 move.l #$10040010, d1 */
    r->a[0] = 0x00066E44u;                                          /* 0x069EDC lea.l $66e44.l, a0 */
    if (call(m, r, 0x00069EE8u, Kk_0028AA) < 0) return -1;          /* 0x069EE2 jsr $28aa.l */
    r->d[0] = 0x1C20001Fu;                                          /* 0x069EE8 move.l #$1c20001f, d0 */
    r->d[1] = 0x10040010u;                                          /* 0x069EEE move.l #$10040010, d1 */
    r->a[0] = 0x00066DC4u;                                          /* 0x069EF4 lea.l $66dc4.l, a0 */
    if (call(m, r, 0x00069F00u, Kk_0028AA) < 0) return -1;          /* 0x069EFA jsr $28aa.l */
    r->d[0] = 0x1C40001Fu;                                          /* 0x069F00 move.l #$1c40001f, d0 */
    r->d[1] = 0x10040010u;                                          /* 0x069F06 move.l #$10040010, d1 */
    r->a[0] = 0x00066E84u;                                          /* 0x069F0C lea.l $66e84.l, a0 */
    if (call(m, r, 0x00069F18u, Kk_0028AA) < 0) return -1;          /* 0x069F12 jsr $28aa.l */
    return yield(m, r, 0x0001u, 0x00069F20u);                       /* 0x069F18..0x069F1C move.w #$1, -(a7) ; jsr $a86.w */
L_069F20:
    r->a[7] += 2u;                                                  /* 0x069F20 addq.l #$2, a7 */
    pop_long(m, r, &r->d[0]);                                       /* 0x069F22 movem.l (a7)+, d0 */
    if ((rd8(m, a5 + 0x67C2u) & 0x80u) != 0u) goto L_069F34;        /* 0x069F26..0x069F2C btst.b #$7, $67c2(a5) ; bne.w $69f34 */
    if (dbra(&r->d[0])) goto L_069EB4;                              /* 0x069F30 dbra d0, $69eb4 */
L_069F34:
    push_long(m, r, 0x00069F3Au); goto L_0028A2;                    /* 0x069F34 jsr $28a2.l */
L_069F3A:
    wr8(m, a5 + 0x67C2u, (uint8_t)(rd8(m, a5 + 0x67C2u) & ~0x40u)); /* 0x069F3A bclr.b #$6, $67c2(a5) */
    return call(m, r, 0x00069F44u, sKk_000CFE);                     /* 0x069F40 jsr $cfe.w */
L_069F44:
    return yield(m, r, 0x0130u, 0x00069F4Cu);                       /* 0x069F44..0x069F48 move.w #$130, -(a7) ; jsr $a86.w */
L_069F4C:
    r->a[7] += 2u;                                                  /* 0x069F4C addq.l #$2, a7 */
    wr8(m, a5 + 0x67C2u, (uint8_t)(rd8(m, a5 + 0x67C2u) | 0x08u));  /* 0x069F4E bset.b #$3, $67c2(a5) */
    return yield(m, r, 0x0008u, 0x00069F5Cu);                       /* 0x069F54..0x069F58 move.w #$8, -(a7) ; jsr $a86.w */
L_069F5C:
    r->a[7] += 2u;                                                  /* 0x069F5C addq.l #$2, a7 */
    wr8(m, a5 + 0x67C2u, (uint8_t)(rd8(m, a5 + 0x67C2u) & ~0x10u)); /* 0x069F5E bclr.b #$4, $67c2(a5) */
    return yield(m, r, 0x0001u, 0x00069F6Cu);                       /* 0x069F64..0x069F68 move.w #$1, -(a7) ; jsr $a86.w */
L_069F6C:
    r->a[7] += 2u;                                                  /* 0x069F6C addq.l #$2, a7 */
    r->a[0] = 0x000654B0u;                                          /* 0x069F6E lea.l $654b0.l, a0 */
    r->d[0] = set_word(r->d[0], 0x8002u);                           /* 0x069F74 move.w #$8002, d0 */
    if (call(m, r, 0x00069F7Eu, Kk_065640) < 0) return -1;          /* 0x069F78 jsr $65640.l */
    if (spawn(m, r, 0x00069E06u, 0x002Bu, 0x00069F8Cu) < 0) return -1; /* 0x069F7E..0x069F8C move.l #$69e06, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
    wr8(m, a5 + 0x67C2u, (uint8_t)(rd8(m, a5 + 0x67C2u) & ~0x10u)); /* 0x069F8E bclr.b #$4, $67c2(a5) */
    return yield(m, r, 0x0001u, 0x00069F9Cu);                       /* 0x069F94..0x069F98 move.w #$1, -(a7) ; jsr $a86.w */
L_069F9C:
    r->a[7] += 2u;                                                  /* 0x069F9C addq.l #$2, a7 */
    return call(m, r, 0x00069FA2u, sKk_000CFE);                     /* 0x069F9E jsr $cfe.w */
L_069FA2:
    wr16(m, a5 + 0x677Eu, rd16(m, a5 + 0x6A4Cu));                   /* 0x069FA2 move.w $6a4c(a5), $677e(a5) */
    r->d[0] = 0x00000000u;                                          /* 0x069FA8 moveq #$0, d0 */
    r->d[4] = set_word(r->d[4], 0x000Fu);                           /* 0x069FAA move.w #$f, d4 */
    if (call(m, r, 0x00069FB4u, Kk_065752) < 0) return -1;          /* 0x069FAE jsr $65752.l */
    wr16(m, a5 + 0x677Eu, rd16(m, a5 + 0x6A48u));                   /* 0x069FB4 move.w $6a48(a5), $677e(a5) */
    r->d[0] = 0x00000001u;                                          /* 0x069FBA moveq #$1, d0 */
    if (call(m, r, 0x00069FC2u, Kk_065752) < 0) return -1;          /* 0x069FBC jsr $65752.l */
    wr16(m, a5 + 0x677Eu, 0x0000u);                                 /* 0x069FC2 move.w #$0, $677e(a5) */
    return yield(m, r, 0x0001u, 0x00069FD0u);                       /* 0x069FC8..0x069FCC move.w #$1, -(a7) ; jsr $a86.w */
L_069FD0:
    r->a[7] += 2u; goto L_069FA2;                                   /* 0x069FD0 addq.l #$2, a7 ; 0x069FD2 bra.w $69fa2 */
L_0028A0:
    r->a[7] += 2u;                                                  /* 0x0028A0 addq.l #$2, a7 */
L_0028A2:
    if (rd16(m, a5 - 0x048Eu) != 0u) return yield(m, r, 0x0001u, 0x000028A0u); /* 0x0028A2..0x0028A6 tst.w -$48e(a5) ; bne.b $2898: wait for the fades */
    goto RTS;                                                       /* 0x0028A8 rts */
RTS:
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;
    switch (r->pc) {                                                /* back to a caller inside this file */
    case 0x069958u: goto L_069958;
    case 0x069990u: goto L_069990;
    case 0x069B60u: goto L_069B60;
    case 0x069B8Cu: goto L_069B8C;
    case 0x069F3Au: goto L_069F3A;
    default: return 0;
    }
}
