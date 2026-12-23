/* ROM 0x062E0C: set up the scene and display text page 20. No known caller, tested by PC injection. */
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
static int sKk_048196(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    push_long(m, r, r->d[4]);
    push_long(m, r, r->d[3]);
    push_long(m, r, r->d[2]);
    r->d[4] = 0x00000003u;
    r->a[0] = 0x0062B000u;
    r->a[0] += (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x7EF8u);
L_0481A6:
    r->d[0] = set_word(r->d[0], (uint16_t)(((uint16_t)r->d[0] << 4) | ((uint16_t)r->d[0] >> 12)));
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[0]);
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] & 0x000Fu));
    if ((uint16_t)r->d[1] == 0u) goto L_0481D0;
    r->d[2] = set_word(r->d[2], rd16(m, r->a[0]));
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] & 0xFFF0u));
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] | (uint16_t)r->d[2]));
    r->d[3] = set_word(r->d[3], 0x00DFu);
L_0481BC:
    wr16(m, r->a[0], (uint16_t)r->d[1]);
    r->a[0] += 2u;
    if (dbra(&r->d[3])) goto L_0481BC;
    r->a[0] = r->a[0] + 0x0040u;
    if (dbra(&r->d[4])) goto L_0481A6;
    pop_long(m, r, &r->d[2]);
    pop_long(m, r, &r->d[3]);
    pop_long(m, r, &r->d[4]);
    r->a[7] += 4u; return 0;
L_0481D0:
    r->a[0] = r->a[0] + 0x0200u;
    if (dbra(&r->d[4])) goto L_0481A6;
    pop_long(m, r, &r->d[2]);
    pop_long(m, r, &r->d[3]);
    pop_long(m, r, &r->d[4]);
    r->a[7] += 4u; return 0;
}
static int yield_062E0C(const f3mem_t *m, f3regs_t *r, uint16_t frames, uint32_t resume)
{
    push_word(m, r, frames);
    push_long(m, r, resume);
    r->pc = 0x00000A86u;
    return 0;
}

int Kk_062E0C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    switch (r->pc) {
    case 0x062E0Cu: goto L_062E0C;
    case 0x062F68u: goto L_062F68;
    case 0x062FC4u: goto L_062FC4;
    case 0x062FFEu: goto L_062FFE;
    case 0x062F80u: goto L_062F80;
    case 0x062F8Au: goto L_062F8A;
    default: return -1;
    }

L_062E0C:
    r->d[0] = set_word(r->d[0], 0x1345u);                          /* 0x062E0C move.w #$1345,d0 */
    push_long(m, r, 0x00062E16u);                                  /* 0x062E10 jsr $48196.l */
    if (sKk_048196(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], 0x0003u);                          /* 0x062E16 move.w #$3,d0 */
    push_long(m, r, 0x00062E20u);                                  /* 0x062E1A jsr $5fd28.l */
    if (Kk_05FD28(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], 0x20E0u);                          /* 0x062E20 move.w #$20e0,d0 */
    push_long(m, r, 0x00062E2Au);                                  /* 0x062E24 jsr $4817c.l */
    if (Kk_04817C(m, r) < 0) return -1;
    r->a[0] = 0x00065406u;                                         /* 0x062E2A lea.l $65406.l,a0 */
    r->d[0] = set_word(r->d[0], 0x0004u);                          /* 0x062E30 move.w #$4,d0 */
    push_long(m, r, 0x00062E3Au);                                  /* 0x062E34 jsr $65640.l */
    if (Kk_065640(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], 0x8008u);                          /* 0x062E3A move.w #$8008,d0 */
    push_long(m, r, 0x00062E44u);                                  /* 0x062E3E jsr $65640.l */
    if (Kk_065640(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], 0x0000u);                          /* 0x062E44 move.w #$0,d0 */
    push_long(m, r, 0x00062E4Eu);                                  /* 0x062E48 jsr $65640.l */
    if (Kk_065640(m, r) < 0) return -1;
    r->d[0] = 0x80008006u;                                         /* 0x062E4E move.l #$80008006,d0 */
    push_long(m, r, 0x00062E5Au);                                  /* 0x062E54 jsr $5dbd6.l */
    if (Kk_05DBD6(m, r) < 0) return -1;
    r->d[0] = 0x80018007u;                                         /* 0x062E5A move.l #$80018007,d0 */
    push_long(m, r, 0x00062E66u);                                  /* 0x062E60 jsr $5dbd6.l */
    if (Kk_05DBD6(m, r) < 0) return -1;
    wr16(m, a5 + 0x677Eu, 0x0000u);                                /* 0x062E66 move.w #$0,$677e(a5) */
    wr16(m, a5 + 0x6782u, 0x0000u);                                /* 0x062E6C move.w #$0,$6782(a5) */
    r->d[0] = 0x1Du;                                               /* 0x062E72 moveq #$1d,d0 */
    r->d[4] = 0x00u;                                               /* 0x062E74 moveq #$0,d4 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0xFFu;                     /* 0x062E76 move.b #$ff,d1 */
    push_long(m, r, 0x00062E80u);                                  /* 0x062E7A jsr $5fb48.l */
    if (Kk_05FB48(m, r) < 0) return -1;
    r->d[0] = 0x8003001Eu;                                         /* 0x062E80 move.l #$8003001e,d0 */
    push_long(m, r, 0x00062E8Cu);                                  /* 0x062E86 jsr $5fb48.l */
    if (Kk_05FB48(m, r) < 0) return -1;
    r->d[0] = 0x8004001Fu;                                         /* 0x062E8C move.l #$8004001f,d0 */
    push_long(m, r, 0x00062E98u);                                  /* 0x062E92 jsr $5fb48.l */
    if (Kk_05FB48(m, r) < 0) return -1;
    r->d[0] = 0x80050020u;                                         /* 0x062E98 move.l #$80050020,d0 */
    push_long(m, r, 0x00062EA4u);                                  /* 0x062E9E jsr $5fb48.l */
    if (Kk_05FB48(m, r) < 0) return -1;
    r->d[0] = 0x80060021u;                                         /* 0x062EA4 move.l #$80060021,d0 */
    push_long(m, r, 0x00062EB0u);                                  /* 0x062EAA jsr $5fb48.l */
    if (Kk_05FB48(m, r) < 0) return -1;
    r->d[0] = 0x80070024u;                                         /* 0x062EB0 move.l #$80070024,d0 */
    push_long(m, r, 0x00062EBCu);                                  /* 0x062EB6 jsr $5fb48.l */
    if (Kk_05FB48(m, r) < 0) return -1;
    r->d[0] = 0x80080025u;                                         /* 0x062EBC move.l #$80080025,d0 */
    push_long(m, r, 0x00062EC8u);                                  /* 0x062EC2 jsr $5fb48.l */
    if (Kk_05FB48(m, r) < 0) return -1;
    r->d[0] = 0x80090026u;                                         /* 0x062EC8 move.l #$80090026,d0 */
    push_long(m, r, 0x00062ED4u);                                  /* 0x062ECE jsr $5fb48.l */
    if (Kk_05FB48(m, r) < 0) return -1;
    r->d[0] = 0x800A0027u;                                         /* 0x062ED4 move.l #$800a0027,d0 */
    push_long(m, r, 0x00062EE0u);                                  /* 0x062EDA jsr $5fb48.l */
    if (Kk_05FB48(m, r) < 0) return -1;
    r->d[0] = 0x800B002Au;                                         /* 0x062EE0 move.l #$800b002a,d0 */
    push_long(m, r, 0x00062EECu);                                  /* 0x062EE6 jsr $5fb48.l */
    if (Kk_05FB48(m, r) < 0) return -1;
    r->d[0] = 0x800C002Bu;                                         /* 0x062EEC move.l #$800c002b,d0 */
    push_long(m, r, 0x00062EF8u);                                  /* 0x062EF2 jsr $5fb48.l */
    if (Kk_05FB48(m, r) < 0) return -1;
    r->d[0] = 0x800D002Cu;                                         /* 0x062EF8 move.l #$800d002c,d0 */
    push_long(m, r, 0x00062F04u);                                  /* 0x062EFE jsr $5fb48.l */
    if (Kk_05FB48(m, r) < 0) return -1;
    r->d[0] = 0x800E002Du;                                         /* 0x062F04 move.l #$800e002d,d0 */
    push_long(m, r, 0x00062F10u);                                  /* 0x062F0A jsr $5fb48.l */
    if (Kk_05FB48(m, r) < 0) return -1;
    r->d[0] = 0x80020000u;                                         /* 0x062F10 move.l #$80020000,d0 */
    push_long(m, r, 0x00062F1Cu);                                  /* 0x062F16 jsr $5de70.l */
    if (Kk_05DE70(m, r) < 0) return -1;
    r->d[0] = 0x80030001u;                                         /* 0x062F1C move.l #$80030001,d0 */
    push_long(m, r, 0x00062F28u);                                  /* 0x062F22 jsr $5de70.l */
    if (Kk_05DE70(m, r) < 0) return -1;
    r->d[0] = 0x80050002u;                                         /* 0x062F28 move.l #$80050002,d0 */
    push_long(m, r, 0x00062F34u);                                  /* 0x062F2E jsr $5de70.l */
    if (Kk_05DE70(m, r) < 0) return -1;
    r->d[0] = 0x80060003u;                                         /* 0x062F34 move.l #$80060003,d0 */
    push_long(m, r, 0x00062F40u);                                  /* 0x062F3A jsr $5de70.l */
    if (Kk_05DE70(m, r) < 0) return -1;
L_062F40:
    wr16(m, a5 + 0x677Eu, 0x0000u);                                /* 0x062F40 move.w #$0,$677e(a5) */
    wr16(m, a5 + 0x6782u, 0x0000u);                                /* 0x062F46 move.w #$0,$6782(a5) */
    r->d[0] = 0x1Du;                                               /* 0x062F4C moveq #$1d,d0 */
    r->d[4] = 0x00u;                                               /* 0x062F4E moveq #$0,d4 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0xFFu;                     /* 0x062F50 move.b #$ff,d1 */
    push_long(m, r, 0x00062F5Au);                                  /* 0x062F54 jsr $5fb8a.l */
    if (Kk_05FB8A(m, r) < 0) return -1;
    push_long(m, r, 0x00062F60u);                                  /* 0x062F5A jsr $63838.l */
    if (Kk_063838(m, r) < 0) return -1;
    return yield_062E0C(m, r, 0x0001u, 0x00062F68u);               /* 0x062F60..0x062F64 move.w #$1,-(a7) ; jsr $a86 */
L_062F68:
    r->a[7] += 2u;                                                 /* 0x062F68 addq.l #$2,a7 */
    if ((rd8(m, a5 + 0x67C2u) & 0x40u) != 0u) goto L_062F40;       /* 0x062F6A btst.b #$6,$67c2(a5) ; 0x062F70 bne.b $62f40 */
    r->d[0] = set_word(r->d[0], 0xFF20u);                          /* 0x062F72 move.w #$ff20,d0 */
    r->d[1] = set_word(r->d[1], 0x0003u);                          /* 0x062F76 move.w #$3,d1 */
    push_long(m, r, 0x00062F80u);                                  /* 0x062F7A jsr $5c6d8.l */
    if (Kk_05C6D8(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;                            /* the text is full: 0x056E24 yields */
L_062F80:
    r->d[0] = set_word(r->d[0], 0x0020u);                          /* 0x062F80 move.w #$20,d0 */
    push_long(m, r, 0x00062F8Au);                                  /* 0x062F84 jsr $5c6d8.l */
    if (Kk_05C6D8(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;                            /* the text is full: 0x056E24 yields */
L_062F8A:
    if ((int16_t)r->d[0] < 0) goto L_062FCA;                       /* 0x062F8A tst.w d0 ; 0x062F8C bmi.w $62fca */
    r->d[0] = 0x00018007u;                                         /* 0x062F90 move.l #$18007,d0 */
    push_long(m, r, 0x00062F9Cu);                                  /* 0x062F96 jsr $5dbd6.l */
    if (Kk_05DBD6(m, r) < 0) return -1;
    wr16(m, a5 + 0x677Eu, 0x0000u);                                /* 0x062F9C move.w #$0,$677e(a5) */
    wr16(m, a5 + 0x6782u, 0x0000u);                                /* 0x062FA2 move.w #$0,$6782(a5) */
    r->d[0] = 0x1Du;                                               /* 0x062FA8 moveq #$1d,d0 */
    r->d[4] = 0x00u;                                               /* 0x062FAA moveq #$0,d4 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0xFFu;                     /* 0x062FAC move.b #$ff,d1 */
    push_long(m, r, 0x00062FB6u);                                  /* 0x062FB0 jsr $5fb8a.l */
    if (Kk_05FB8A(m, r) < 0) return -1;
    push_long(m, r, 0x00062FBCu);                                  /* 0x062FB6 jsr $63838.l */
    if (Kk_063838(m, r) < 0) return -1;
    return yield_062E0C(m, r, 0x0001u, 0x00062FC4u);               /* 0x062FBC..0x062FC0 move.w #$1,-(a7) ; jsr $a86 */
L_062FC4:
    r->a[7] += 2u;                                                 /* 0x062FC4 addq.l #$2,a7 */
    goto L_062F80;                                                 /* 0x062FC6 bra.w $62f80 */
L_062FCA:
    r->d[0] = set_word(r->d[0], 0x0040u);                          /* 0x062FCA move.w #$40,d0 */
L_062FCE:
    push_long(m, r, r->d[0]);                                      /* 0x062FCE movem.l d0,-(a7) */
    wr16(m, a5 + 0x677Eu, 0x0000u);                                /* 0x062FD2 move.w #$0,$677e(a5) */
    wr16(m, a5 + 0x6782u, 0x0000u);                                /* 0x062FD8 move.w #$0,$6782(a5) */
    r->d[0] = 0x1Du;                                               /* 0x062FDE moveq #$1d,d0 */
    r->d[4] = 0x00u;                                               /* 0x062FE0 moveq #$0,d4 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0xFFu;                     /* 0x062FE2 move.b #$ff,d1 */
    push_long(m, r, 0x00062FECu);                                  /* 0x062FE6 jsr $5fb8a.l */
    if (Kk_05FB8A(m, r) < 0) return -1;
    push_long(m, r, 0x00062FF2u);                                  /* 0x062FEC jsr $63838.l */
    if (Kk_063838(m, r) < 0) return -1;
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x062FF2 movem.l (a7)+,d0 */
    r->a[7] += 4u;
    return yield_062E0C(m, r, 0x0001u, 0x00062FFEu);               /* 0x062FF6..0x062FFA move.w #$1,-(a7) ; jsr $a86 */
L_062FFE:
    r->a[7] += 2u;                                                 /* 0x062FFE addq.l #$2,a7 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));         /* 0x063000 dbra d0,$62fce */
    if ((uint16_t)r->d[0] != 0xFFFFu) goto L_062FCE;
    push_long(m, r, 0x00064104u);                                  /* 0x063004 move.l #$64104,-(a7) */
    push_word(m, r, 0x002Bu);                                      /* 0x06300A move.w #$2b,-(a7) */
    push_long(m, r, 0x00063012u);                                  /* 0x06300E jsr $c56.w */
    if (Kk_000C56(m, r) < 0) return -1;
    r->a[7] += 6u;                                                 /* 0x063012 addq.l #$6,a7 */
    r->pc = 0x00063014u;
    return 0;
}
