/* ROM 0x086EEC: "game over"-style screen task: blanks three palettes, clears the layers one per frame, draws the picture and its
 * two captions, loads the palettes, starts the text task 0x08711C, waits 0x78 frames, fades out and sets A5+0x7615. */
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

/* ROM 0x000CFE: free the current task slot and leave to the scheduler. */
static int sKk_000CFE(const f3mem_t *m, f3regs_t *r)
{
    r->a[6] = rd32(m, 0x0040E162u);                                 /* 0x000CFE movea.l $40e162.l, a6 */
    wr16(m, r->a[6] - 2u, 0u);                                      /* 0x000D04 clr.w -$2(a6) */
    r->pc = 0x00000A92u;                                            /* 0x000D08 bra.w $a92 */
    return 0;
}

/* ROM 0x048114: write the bytes of the string at A1 as tiles (D0 high word = attribute) at A0, right to left. */
static int sKk_048114(const f3mem_t *m, f3regs_t *r)
{
    goto L_048114;
L_048112:
    if (call(m, r, 0x00048114u, Kk_04811C) < 0) return -1;          /* 0x048112 bsr.b $4811c */
L_048114:
    r->d[0] = set_word(r->d[0], 0u);                                /* 0x048114 clr.w d0 */
    r->d[0] = set_byte(r->d[0], rd8(m, r->a[1])); r->a[1] += 1u;    /* 0x048116 move.b (a1)+, d0 */
    if ((uint8_t)r->d[0] != 0u) goto L_048112;                      /* 0x048118 bne.b $48112 */
    r->a[7] += 4u; return 0;                                        /* 0x04811A rts */
}

int Kk_086EEC(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x086F16u: goto L_086F16;
    case 0x086F08u: goto L_086F08;
    case 0x086EFAu: goto L_086EFA;
    case 0x086EECu: goto L_086EEC;
    case 0x086F1Eu: goto L_086F1E;
    case 0x086F7Au: goto L_086F7A;
    case 0x086F94u: goto L_086F94;
    case 0x086FAEu: goto L_086FAE;
    case 0x086FC8u: goto L_086FC8;
    case 0x086FD6u: goto L_086FD6;
    case 0x086FECu: goto L_086FEC;
    case 0x086FFCu: goto L_086FFC;
    case 0x087034u: goto L_087034;
    case 0x08707Au: goto L_08707A;
    case 0x0870B0u: goto L_0870B0;
    case 0x087104u: goto L_087104;
    case 0x087112u: goto L_087112;
    case 0x08710Au: goto L_08710A;
    default: return -1;
    }

L_086EEC:
    r->d[0] = 0x0E00001Fu;                                          /* 0x086EEC move.l #$e00001f, d0 */
    r->a[0] = 0x00086A0Eu;                                          /* 0x086EF2 lea.l $86a0e(pc), a0 */
    if (call(m, r, 0x00086EFAu, Kk_087492) < 0) return -1;          /* 0x086EF6 jsr $87492(pc) */
    if (r->pc == 0x00000A86u) return 0;                             /* queue full: yielded inside the callee */
L_086EFA:
    r->d[0] = 0x0E40001Fu;                                          /* 0x086EFA move.l #$e40001f, d0 */
    r->a[0] = 0x00086A0Eu;                                          /* 0x086F00 lea.l $86a0e(pc), a0 */
    if (call(m, r, 0x00086F08u, Kk_087492) < 0) return -1;          /* 0x086F04 jsr $87492(pc) */
    if (r->pc == 0x00000A86u) return 0;                             /* queue full: yielded inside the callee */
L_086F08:
    r->d[0] = 0x0E20001Fu;                                          /* 0x086F08 move.l #$e20001f, d0 */
    r->a[0] = 0x00086A0Eu;                                          /* 0x086F0E lea.l $86a0e(pc), a0 */
    if (call(m, r, 0x00086F16u, Kk_087492) < 0) return -1;          /* 0x086F12 jsr $87492(pc) */
    if (r->pc == 0x00000A86u) return 0;                             /* queue full: yielded inside the callee */
L_086F16:
    return yield(m, r, 0x0001u, 0x00086F1Eu);                       /* 0x086F16..0x086F1A move.w #$1, -(a7) ; jsr $a86.w */
L_086F1E:
    r->a[7] += 2u;                                                  /* 0x086F1E addq.l #$2, a7 */
    push_word(m, r, 0xC4E0u);                                       /* 0x086F20 move.w #$c4e0, -(a7) */
    push_long(m, r, 0x00613750u);                                   /* 0x086F24 pea.l $613750.l */
    push_long(m, r, 0x0010A472u);                                   /* 0x086F2A pea.l $10a472.l */
    if (call(m, r, 0x00086F34u, Kk_003FBE) < 0) return -1;          /* 0x086F30 jsr $3fbe.w */
    r->a[7] += 10u;                                                 /* 0x086F34 adda.l #$a, a7 */
    if (call(m, r, 0x00086F40u, Kk_0055B2) < 0) return -1;          /* 0x086F3A jsr $55b2.l */
    r->d[0] = set_word(r->d[0], 0x003Fu);                           /* 0x086F40 move.w #$3f, d0 */
    r->a[0] = 0x0062A600u;                                          /* 0x086F44 lea.l $62a600.l, a0 */
    if (call(m, r, 0x00086F4Eu, Kk_087180) < 0) return -1;          /* 0x086F4A jsr $87180(pc) */
    r->d[0] = set_word(r->d[0], 0x0080u);                           /* 0x086F4E move.w #$80, d0 */
    r->a[0] = 0x00628600u;                                          /* 0x086F52 lea.l $628600.l, a0 */
    if (call(m, r, 0x00086F5Cu, Kk_087180) < 0) return -1;          /* 0x086F58 jsr $87180(pc) */
    r->d[0] = set_word(r->d[0], 0x700Eu);                           /* 0x086F5C move.w #$700e, d0 */
    r->a[0] = 0x0062B600u;                                          /* 0x086F60 lea.l $62b600.l, a0 */
    if (call(m, r, 0x00086F6Au, Kk_087180) < 0) return -1;          /* 0x086F66 jsr $87180(pc) */
    wr32(m, a5 - 0x7EB4u, 0u);                                      /* 0x086F6A clr.l -$7eb4(a5) */
    wr32(m, a5 - 0x7EBCu, 0u);                                      /* 0x086F6E clr.l -$7ebc(a5) */
    return yield(m, r, 0x0002u, 0x00086F7Au);                       /* 0x086F72..0x086F76 move.w #$2, -(a7) ; jsr $a86.w */
L_086F7A:
    r->a[7] += 2u;                                                  /* 0x086F7A addq.l #$2, a7 */
    r->a[0] = 0x00610000u;                                          /* 0x086F7C lea.l $610000.l, a0 */
    r->d[1] = 0x00001000u;                                          /* 0x086F82 move.l #$1000, d1 */
    if (call(m, r, 0x00086F8Cu, Kk_001FC4) < 0) return -1;          /* 0x086F88 jsr $1fc4.w */
    return yield(m, r, 0x0001u, 0x00086F94u);                       /* 0x086F8C..0x086F90 move.w #$1, -(a7) ; jsr $a86.w */
L_086F94:
    r->a[7] += 2u;                                                  /* 0x086F94 addq.l #$2, a7 */
    r->a[0] = 0x00611000u;                                          /* 0x086F96 lea.l $611000.l, a0 */
    r->d[1] = 0x00001000u;                                          /* 0x086F9C move.l #$1000, d1 */
    if (call(m, r, 0x00086FA6u, Kk_001FC4) < 0) return -1;          /* 0x086FA2 jsr $1fc4.w */
    return yield(m, r, 0x0001u, 0x00086FAEu);                       /* 0x086FA6..0x086FAA move.w #$1, -(a7) ; jsr $a86.w */
L_086FAE:
    r->a[7] += 2u;                                                  /* 0x086FAE addq.l #$2, a7 */
    r->a[0] = 0x00612000u;                                          /* 0x086FB0 lea.l $612000.l, a0 */
    r->d[1] = 0x00001000u;                                          /* 0x086FB6 move.l #$1000, d1 */
    if (call(m, r, 0x00086FC0u, Kk_001FC4) < 0) return -1;          /* 0x086FBC jsr $1fc4.w */
    return yield(m, r, 0x0001u, 0x00086FC8u);                       /* 0x086FC0..0x086FC4 move.w #$1, -(a7) ; jsr $a86.w */
L_086FC8:
    r->a[7] += 2u;                                                  /* 0x086FC8 addq.l #$2, a7 */
    if (call(m, r, 0x00086FCEu, Kk_0003D2) < 0) return -1;          /* 0x086FCA jsr $3d2.w */
    return yield(m, r, 0x0001u, 0x00086FD6u);                       /* 0x086FCE..0x086FD2 move.w #$1, -(a7) ; jsr $a86.w */
L_086FD6:
    r->a[7] += 2u;                                                  /* 0x086FD6 addq.l #$2, a7 */
    if (call(m, r, 0x00086FDCu, Kk_0025DA) < 0) return -1;          /* 0x086FD8 jsr $25da.w */
    if (call(m, r, 0x00086FE0u, Kk_0026BA) < 0) return -1;          /* 0x086FDC jsr $26ba.w */
    wr8(m, a5 - 0x7EA0u, 0x00u);                                    /* 0x086FE0 sf.b -$7ea0(a5) */
    return yield(m, r, 0x0001u, 0x00086FECu);                       /* 0x086FE4..0x086FE8 move.w #$1, -(a7) ; jsr $a86.w */
L_086FEC:
    r->a[7] += 2u;                                                  /* 0x086FEC addq.l #$2, a7 */
    if (call(m, r, 0x00086FF4u, Kk_00268E) < 0) return -1;          /* 0x086FEE jsr $268e.l */
    return yield(m, r, 0x0001u, 0x00086FFCu);                       /* 0x086FF4..0x086FF8 move.w #$1, -(a7) ; jsr $a86.w */
L_086FFC:
    r->a[7] += 2u;                                                  /* 0x086FFC addq.l #$2, a7 */
    push_word(m, r, 0x0009u);                                       /* 0x086FFE move.w #$9, -(a7) */
    if (call(m, r, 0x00087006u, Kk_000CD2) < 0) return -1;          /* 0x087002 jsr $cd2.w */
    r->a[7] += 2u;                                                  /* 0x087006 addq.l #$2, a7 */
    r->d[0] = 0x00F000F0u;                                          /* 0x087008 move.l #$f000f0, d0 */
    r->d[1] = set_word(r->d[1], 0x006Fu);                           /* 0x08700E move.w #$6f, d1 */
    r->a[0] = 0x00626200u;                                          /* 0x087012 lea.l $626200.l, a0 */
    r->a[0] += (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x7EF8u);   /* 0x087018 adda.w -$7ef8(a5), a0 */
L_08701C:
    wr32(m, r->a[0], r->d[0]);                                      /* 0x08701C move.l d0, (a0)+ */
    r->a[0] += 4u;
    if (dbra(&r->d[1])) goto L_08701C;                              /* 0x08701E dbra d1, $8701c */
    push_word(m, r, 0x0016u);                                       /* 0x087022 move.w #$16, -(a7) */
    if (call(m, r, 0x0008702Au, Kk_000C4C) < 0) return -1;          /* 0x087026 jsr $c4c.w */
    r->a[7] += 2u;                                                  /* 0x08702A addq.l #$2, a7 */
    return yield(m, r, 0x0001u, 0x00087034u);                       /* 0x08702C..0x087030 move.w #$1, -(a7) ; jsr $a86.w */
L_087034:
    r->a[7] += 2u;                                                  /* 0x087034 addq.l #$2, a7 */
    wr16(m, a5 + 0x40E4u, 0x7008u);                                 /* 0x087036 move.w #$7008, $40e4(a5) */
    wr16(m, a5 + 0x40E6u, 0x7004u);                                 /* 0x08703C move.w #$7004, $40e6(a5) */
    wr16(m, a5 + 0x40E8u, 0x7006u);                                 /* 0x087042 move.w #$7006, $40e8(a5) */
    wr16(m, a5 + 0x40EAu, 0x7002u);                                 /* 0x087048 move.w #$7002, $40ea(a5) */
    r->d[6] = 0x00F80000u;                                          /* 0x08704E move.l #$f80000, d6 */
    if (call(m, r, 0x00087058u, Kk_087156) < 0) return -1;          /* 0x087054 jsr $87156(pc) */
    push_word(m, r, 0xC4E2u);                                       /* 0x087058 move.w #$c4e2, -(a7) */
    push_long(m, r, 0x006105B4u);                                   /* 0x08705C pea.l $6105b4.l */
    push_long(m, r, 0x0010AA44u);                                   /* 0x087062 pea.l $10aa44.l */
    if (call(m, r, 0x0008706Cu, Kk_003FBE) < 0) return -1;          /* 0x087068 jsr $3fbe.w */
    r->a[7] += 10u;                                                 /* 0x08706C adda.l #$a, a7 */
    return yield(m, r, 0x0001u, 0x0008707Au);                       /* 0x087072..0x087076 move.w #$1, -(a7) ; jsr $a86.w */
L_08707A:
    r->a[7] += 2u;                                                  /* 0x08707A addq.l #$2, a7 */
    r->a[1] = 0x00087148u;                                          /* 0x08707C lea.l $87148(pc), a1 */
    r->a[0] = 0x00610448u;                                          /* 0x087080 lea.l $610448.l, a0 */
    r->d[0] = set_word(r->d[0], 0xC4E4u);                           /* 0x087086 move.w #$c4e4, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                    /* 0x08708A swap d0 */
    if (call(m, r, 0x00087092u, sKk_048114) < 0) return -1;         /* 0x08708C jsr $48114.l */
    r->a[1] = 0x00087150u;                                          /* 0x087092 lea.l $87150(pc), a1 */
    r->a[0] = 0x0061041Cu;                                          /* 0x087096 lea.l $61041c.l, a0 */
    r->d[0] = set_word(r->d[0], 0xC4E4u);                           /* 0x08709C move.w #$c4e4, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                    /* 0x0870A0 swap d0 */
    if (call(m, r, 0x000870A8u, sKk_048114) < 0) return -1;         /* 0x0870A2 jsr $48114.l */
    return yield(m, r, 0x0001u, 0x000870B0u);                       /* 0x0870A8..0x0870AC move.w #$1, -(a7) ; jsr $a86.w */
L_0870B0:
    r->a[7] += 2u;                                                  /* 0x0870B0 addq.l #$2, a7 */
    r->d[0] = 0x0E20001Fu;                                          /* 0x0870B2 move.l #$e20001f, d0 */
    r->d[1] = 0x10100010u;                                          /* 0x0870B8 move.l #$10100010, d1 */
    r->a[0] = 0x000A3B80u;                                          /* 0x0870BE lea.l $a3b80.l, a0 */
    if (call(m, r, 0x000870C8u, Kk_0028AA) < 0) return -1;          /* 0x0870C4 jsr $28aa.w */
    r->d[0] = 0x0E40001Fu;                                          /* 0x0870C8 move.l #$e40001f, d0 */
    r->d[1] = 0x10100010u;                                          /* 0x0870CE move.l #$10100010, d1 */
    r->a[0] = 0x00086A4Eu;                                          /* 0x0870D4 lea.l $86a4e(pc), a0 */
    if (call(m, r, 0x000870DCu, Kk_0028AA) < 0) return -1;          /* 0x0870D8 jsr $28aa.w */
    r->d[0] = 0x8E00001Fu;                                          /* 0x0870DC move.l #$8e00001f, d0 */
    r->d[1] = 0x10100010u;                                          /* 0x0870E2 move.l #$10100010, d1 */
    if (call(m, r, 0x000870ECu, Kk_0028AA) < 0) return -1;          /* 0x0870E8 jsr $28aa.w */
    if (spawn(m, r, 0x0008711Cu, 0x000Au, 0x000870FAu) < 0) return -1; /* 0x0870EC..0x0870FA move.l #$8711c, -(a7) ; move.w #$a, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
    return yield(m, r, 0x0078u, 0x00087104u);                       /* 0x0870FC..0x087100 move.w #$78, -(a7) ; jsr $a86.w */
L_087104:
    r->a[7] += 2u;                                                  /* 0x087104 addq.l #$2, a7 */
    r->pc = 0x0008746Eu;
    return call(m, r, 0x0008710Au, Kk_08746E);                      /* 0x087106 jsr $8746e(pc): yields inside, comes back at 0x08710A */
L_08710A:
    return yield(m, r, 0x0001u, 0x00087112u);                       /* 0x08710A..0x08710E move.w #$1, -(a7) ; jsr $a86.w */
L_087112:
    r->a[7] += 2u;                                                  /* 0x087112 addq.l #$2, a7 */
    wr8(m, a5 + 0x7615u, 0xFFu);                                    /* 0x087114 st.b $7615(a5) */
    return call(m, r, 0x0008711Cu, sKk_000CFE);                     /* 0x087118 jsr $cfe.w */
}
