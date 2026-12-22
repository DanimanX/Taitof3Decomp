/* ROM 0x064D44: scene between rounds for the fighter D5 (A5+0x32B4 or 0x34B4): palettes (0x064E96), tiles, scene task 0x2A, waits for the
 * A5+0x67C2 flags and ends the tasks 0x2A and 0x2B. The local routines 0x064E60, 0x064E96 and 0x064EDC yield inside. */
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

/* ROM 0x002CCE: queue a fill of D0 + 1 words of D1 at A1 (handler 0x002DE2) */
static int sKk_002CCE(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    push_long(m, r, r->d[1]);                                       /* 0x002CCE move.l d1, -(a7) */
    push_long(m, r, 0x00002CD2u);                                   /* 0x002CD0 bsr.b $2c92 */
    pop_long(m, r, &r->d[1]);                                       /* 0x002C92 move.l (a7)+, d1 */
    push_long(m, r, r->a[1]);                                       /* 0x002C94 movem.l a0-a1, -(a7) */
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[1]);                                       /* 0x002C98 move.l d1, -(a7) */
    r->a[0] = a5 - 0x028Cu;                                         /* 0x002C9A lea.l -$28c(a5), a0 */
    r->d[1] = 0x0000000Fu;                                          /* 0x002C9E moveq #$f, d1 */
    while (rd32(m, r->a[0]) != 0u) {                                /* 0x002CA0..0x002CA2 tst.l (a0) ; beq.b $2cac */
        r->a[0] += 0x12u;                                           /* 0x002CA4 lea.l $12(a0), a0 */
        if (!dbra(&r->d[1])) {                                      /* 0x002CA8 dbra d1, $2ca0 */
            r->a[7] += 4u;                                          /* 0x002CAC rts, then 0x002CD2 bne.b $2cfa */
            pop_long(m, r, &r->a[0]);                               /* 0x002CFA movem.l (a7)+, a0-a1 */
            pop_long(m, r, &r->a[1]);
            pop_long(m, r, &r->d[1]);                               /* 0x002CFE movem.l (a7)+, d1 */
            r->a[7] += 4u;                                          /* 0x002D02 rts */
            return 0;
        }
    }
    r->a[7] += 4u;                                                  /* 0x002CAC rts */
    r->a[1] = 0x00002DE2u;                                          /* 0x002CD4 lea.l $2de2(pc), a1 */
    return Kk_002CD8(m, r);
}

int Kk_064D44(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x064D6Cu: goto L_064D6C;
    case 0x064D74u: goto L_064D74;
    case 0x064D80u: goto L_064D80;
    case 0x064DAAu: goto L_064DAA;
    case 0x064DC0u: goto L_064DC0;
    case 0x064DCEu: goto L_064DCE;
    case 0x064DDCu: goto L_064DDC;
    case 0x064DECu: goto L_064DEC;
    case 0x064E02u: goto L_064E02;
    case 0x064E1Eu: goto L_064E1E;
    case 0x064E2Cu: goto L_064E2C;
    case 0x064E4Au: goto L_064E4A;
    case 0x064E68u: goto L_064E68;
    case 0x064EA6u: goto L_064EA6;
    case 0x064EAEu: goto L_064EAE;
    case 0x064EC2u: goto L_064EC2;
    case 0x064ED6u: goto L_064ED6;
    case 0x064EEAu: goto L_064EEA;
    default: goto L_064D44;
    }

L_064D44:
    r->d[7] = set_byte(r->d[7], 0u);                                /* 0x064D44 clr.b d7 */
    r->d[5] = set_word(r->d[5], 0u);                                /* 0x064D46 clr.w d5 */
    r->d[5] = set_byte(r->d[5], rd8(m, a5 + 0x32B4u));              /* 0x064D48 move.b $32b4(a5), d5 */
    if ((int8_t)rd8(m, a5 + 0x32B5u) >= 0) goto L_064D68;           /* 0x064D4C..0x064D50 tst.b $32b5(a5) ; bpl.w $64d68 */
    r->d[7] = set_byte(r->d[7], 0xFFu);                             /* 0x064D54 move.b #$ff, d7 */
    r->d[5] = set_byte(r->d[5], rd8(m, a5 + 0x34B4u));              /* 0x064D58 move.b $34b4(a5), d5 */
    if ((int8_t)rd8(m, a5 + 0x34B5u) < 0) goto L_064E36;            /* 0x064D5C..0x064D64 tst.b $34b5(a5) ; bpl.w $64d68 ; bra.w $64e36 */
L_064D68:
    push_long(m, r, 0x00064D6Cu); goto L_064E96;                    /* 0x064D68 jsr $64e96(pc) */
L_064D6C:
    return yield(m, r, 0x0001u, 0x00064D74u);                       /* 0x064D6C..0x064D70 move.w #$1, -(a7) ; jsr $a86.w */
L_064D74:
    r->a[7] += 2u;                                                  /* 0x064D74 addq.l #$2, a7 */
    wr8(m, a5 + 0x67C2u, 0u);                                       /* 0x064D76 clr.b $67c2(a5) */
    push_long(m, r, 0x00064D80u); goto L_064E74;                    /* 0x064D7A jsr $64e74.l */
L_064D80:
    wr32(m, a5 + 0x677Eu, 0u);                                      /* 0x064D80 clr.l $677e(a5) */
    wr32(m, a5 + 0x6782u, 0u);                                      /* 0x064D84 clr.l $6782(a5) */
    r->a[1] = 0x00626270u;                                          /* 0x064D88 lea.l $626270.l, a1 */
    r->a[1] += (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x7EF8u);   /* 0x064D8E adda.w -$7ef8(a5), a1 */
    r->d[0] = 0x00000088u;                                          /* 0x064D92 move.l #$88, d0 */
    r->d[1] = set_word(r->d[1], 0x0FF0u);                           /* 0x064D98 move.w #$ff0, d1 */
    if (call(m, r, 0x00064DA2u, sKk_002CCE) < 0) return -1;         /* 0x064D9C jsr $2cce.l */
    return yield(m, r, 0x0001u, 0x00064DAAu);                       /* 0x064DA2..0x064DA6 move.w #$1, -(a7) ; jsr $a86.w */
L_064DAA:
    r->a[7] += 2u;                                                  /* 0x064DAA addq.l #$2, a7 */
    r->a[1] = 0x00000000u;                                          /* 0x064DAC movea.l #$0, a1 */
    r->a[0] = 0x00064F80u;                                          /* 0x064DB2 lea.l $64f80(pc), a0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[5]);                 /* 0x064DB6 move.w d5, d0 */
    r->d[1] = set_word(r->d[1], 0x003Au);                           /* 0x064DB8 move.w #$3a, d1 */
    if (enter(m, r, 0x00064DC0u, 0x00064F20u, Kk_064F20) < 0) return -1; /* 0x064DBC jsr $64f20(pc) */
    if (r->pc == 0x00000A86u) return 0;
L_064DC0:
    r->a[0] = 0x00064FB0u;                                          /* 0x064DC0 lea.l $64fb0(pc), a0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[5]);                 /* 0x064DC4 move.w d5, d0 */
    r->d[1] = set_word(r->d[1], 0x01C0u);                           /* 0x064DC6 move.w #$1c0, d1 */
    if (enter(m, r, 0x00064DCEu, 0x00064F20u, Kk_064F20) < 0) return -1; /* 0x064DCA jsr $64f20(pc) */
    if (r->pc == 0x00000A86u) return 0;
L_064DCE:
    r->a[0] = 0x00064FE0u;                                          /* 0x064DCE lea.l $64fe0(pc), a0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[5]);                 /* 0x064DD2 move.w d5, d0 */
    r->d[1] = set_word(r->d[1], 0x0118u);                           /* 0x064DD4 move.w #$118, d1 */
    if (enter(m, r, 0x00064DDCu, 0x00064F20u, Kk_064F20) < 0) return -1; /* 0x064DD8 jsr $64f20(pc) */
    if (r->pc == 0x00000A86u) return 0;
L_064DDC:
    if (call(m, r, 0x00064DE0u, Kk_064F06) < 0) return -1;          /* 0x064DDC jsr $64f06(pc) */
    wr16(m, a5 + 0x6732u, 0x0028u);                                 /* 0x064DE0 move.w #$28, $6732(a5) */
    if (enter(m, r, 0x00064DECu, 0x0005C570u, Kk_05C570) < 0) return -1; /* 0x064DE6 jsr $5c570.l */
    if (r->pc == 0x00000A86u) return 0;
L_064DEC:
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[5]);                 /* 0x064DEC move.w d5, d0 */
    push_long(m, r, r->d[0]);                                       /* 0x064DEE move.l d0, -(a7) */
    push_word(m, r, 0x002Au);                                       /* 0x064DF0 move.w #$2a, -(a7) */
    if (call(m, r, 0x00064DF8u, Kk_000C4C) < 0) return -1;          /* 0x064DF4 jsr $c4c.w */
    r->a[7] += 6u;                                                  /* 0x064DF8 addq.l #$6, a7 */
    return yield(m, r, 0x0001u, 0x00064E02u);                       /* 0x064DFA..0x064DFE move.w #$1, -(a7) ; jsr $a86.w */
L_064E02:
    r->a[7] += 2u;                                                  /* 0x064E02 addq.l #$2, a7 */
    wr8(m, a5 + 0x67C2u, (uint8_t)(rd8(m, a5 + 0x67C2u) | 0x40u));  /* 0x064E04 bset.b #$6, $67c2(a5) */
    if (spawn(m, r, 0x00064050u, 0x002Bu, 0x00064E18u) < 0) return -1; /* 0x064E0A..0x064E18 move.l #$64050, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
    push_long(m, r, 0x00064E1Eu); goto L_064E60;                    /* 0x064E1A jsr $64e60(pc) */
L_064E1E:
    wr8(m, a5 + 0x67C2u, (uint8_t)(rd8(m, a5 + 0x67C2u) & ~0x40u)); /* 0x064E1E bclr.b #$6, $67c2(a5) */
L_064E24:
    return yield(m, r, 0x0001u, 0x00064E2Cu);                       /* 0x064E24..0x064E28 move.w #$1, -(a7) ; jsr $a86.w */
L_064E2C:
    r->a[7] += 2u;                                                  /* 0x064E2C addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x67C2u) & 0x04u) == 0u) goto L_064E24;        /* 0x064E2E..0x064E34 btst.b #$2, $67c2(a5) ; beq.b $64e24 */
L_064E36:
    if (spawn(m, r, 0x00064074u, 0x002Bu, 0x00064E44u) < 0) return -1; /* 0x064E36..0x064E44 move.l #$64074, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
    push_long(m, r, 0x00064E4Au); goto L_064E60;                    /* 0x064E46 jsr $64e60(pc) */
L_064E4A:
    push_word(m, r, 0x002Au);                                       /* 0x064E4A move.w #$2a, -(a7) */
    if (call(m, r, 0x00064E52u, Kk_000B56) < 0) return -1;          /* 0x064E4E jsr $b56.w */
    r->a[7] += 2u;                                                  /* 0x064E52 addq.l #$2, a7 */
    push_word(m, r, 0x002Bu);                                       /* 0x064E54 move.w #$2b, -(a7) */
    if (call(m, r, 0x00064E5Cu, Kk_000B56) < 0) return -1;          /* 0x064E58 jsr $b56.w */
    r->a[7] += 2u;                                                  /* 0x064E5C addq.l #$2, a7 */
    goto RTS;                                                       /* 0x064E5E rts */
L_064E60:
    return yield(m, r, 0x0001u, 0x00064E68u);                       /* 0x064E60..0x064E64 move.w #$1, -(a7) ; jsr $a86.w */
L_064E68:
    r->a[7] += 2u;                                                  /* 0x064E68 addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x67C2u) & 0x20u) != 0u) goto L_064E60;        /* 0x064E6A..0x064E70 btst.b #$5, $67c2(a5) ; bne.b $64e60 */
    goto RTS;                                                       /* 0x064E72 rts */
L_064E74:
    wr32(m, a5 - 0x7EE4u, 0u);                                      /* 0x064E74 clr.l -$7ee4(a5) */
    wr32(m, a5 - 0x7EECu, 0u);                                      /* 0x064E78 clr.l -$7eec(a5) */
    wr32(m, a5 - 0x7ED4u, 0u);                                      /* 0x064E7C clr.l -$7ed4(a5) */
    wr32(m, a5 - 0x7EDCu, 0u);                                      /* 0x064E80 clr.l -$7edc(a5) */
    wr32(m, a5 - 0x7EC4u, 0u);                                      /* 0x064E84 clr.l -$7ec4(a5) */
    wr32(m, a5 - 0x7ECCu, 0u);                                      /* 0x064E88 clr.l -$7ecc(a5) */
    wr32(m, a5 - 0x7EB4u, 0u);                                      /* 0x064E8C clr.l -$7eb4(a5) */
    wr32(m, a5 - 0x7EBCu, 0u);                                      /* 0x064E90 clr.l -$7ebc(a5) */
    goto RTS;                                                       /* 0x064E94 rts */
L_064E96:
    r->a[0] = 0x00064C44u;                                          /* 0x064E96 lea.l $64c44(pc), a0 */
    r->d[0] = set_word(r->d[0], 0x0038u);                           /* 0x064E9A move.w #$38, d0 */
    r->d[1] = set_word(r->d[1], 0x0007u);                           /* 0x064E9E move.w #$7, d1 */
L_064EA2:
    push_long(m, r, 0x00064EA6u); goto L_064EEE;                    /* 0x064EA2 jsr $64eee(pc) */
L_064EA6:
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0002u)); /* 0x064EA6 addq.w #$2, d0 */
    push_long(m, r, 0x00064EAEu); goto L_064EDC;                    /* 0x064EA8 jsr $64edc.l */
L_064EAE:
    if (dbra(&r->d[1])) goto L_064EA2;                              /* 0x064EAE dbra d1, $64ea2 */
    r->d[0] = set_word(r->d[0], 0x01C0u);                           /* 0x064EB2 move.w #$1c0, d0 */
    r->d[1] = set_word(r->d[1], 0x0007u);                           /* 0x064EB6 move.w #$7, d1 */
L_064EBA:
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0002u)); /* 0x064EBA addq.w #$2, d0 */
    push_long(m, r, 0x00064EC2u); goto L_064EDC;                    /* 0x064EBC jsr $64edc.l */
L_064EC2:
    if (dbra(&r->d[1])) goto L_064EBA;                              /* 0x064EC2 dbra d1, $64eba */
    r->d[0] = set_word(r->d[0], 0x0028u);                           /* 0x064EC6 move.w #$28, d0 */
    r->d[1] = set_word(r->d[1], 0x0007u);                           /* 0x064ECA move.w #$7, d1 */
L_064ECE:
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0002u)); /* 0x064ECE addq.w #$2, d0 */
    push_long(m, r, 0x00064ED6u); goto L_064EDC;                    /* 0x064ED0 jsr $64edc.l */
L_064ED6:
    if (dbra(&r->d[1])) goto L_064ECE;                              /* 0x064ED6 dbra d1, $64ece */
    goto RTS;                                                       /* 0x064EDA rts */
L_064EDC:
    if ((uint16_t)r->d[1] != 0x0004u) goto L_064EEC;                /* 0x064EDC..0x064EE0 cmpi.w #$4, d1 ; bne.b $64eec */
    return yield(m, r, 0x0001u, 0x00064EEAu);                       /* 0x064EE2..0x064EE6 move.w #$1, -(a7) ; jsr $a86.w */
L_064EEA:
    r->a[7] += 2u;                                                  /* 0x064EEA addq.l #$2, a7 */
L_064EEC:
    goto RTS;                                                       /* 0x064EEC rts */
L_064EEE:
    push_long(m, r, r->a[0]);                                       /* 0x064EEE movem.l d0-d1/a0, -(a7) */
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);
    r->d[0] = set_word(r->d[0], (uint16_t)(((uint16_t)r->d[0] << 4) | ((uint16_t)r->d[0] >> 12))); /* 0x064EF2 rol.w #$4, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                    /* 0x064EF4 swap d0 */
    r->d[0] = set_word(r->d[0], 0x001Fu);                           /* 0x064EF6 move.w #$1f, d0 */
    if (call(m, r, 0x00064F00u, Kk_0027FA) < 0) return -1;          /* 0x064EFA jsr $27fa.l */
    pop_long(m, r, &r->d[0]);                                       /* 0x064F00 movem.l (a7)+, d0-d1/a0 */
    pop_long(m, r, &r->d[1]);
    pop_long(m, r, &r->a[0]);
    goto RTS;                                                       /* 0x064F04 rts */
RTS:
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;
    switch (r->pc) {                                                /* back to a caller inside this routine */
    case 0x064D6Cu: goto L_064D6C;
    case 0x064D80u: goto L_064D80;
    case 0x064E1Eu: goto L_064E1E;
    case 0x064E4Au: goto L_064E4A;
    case 0x064EA6u: goto L_064EA6;
    case 0x064EAEu: goto L_064EAE;
    case 0x064EC2u: goto L_064EC2;
    case 0x064ED6u: goto L_064ED6;
    default: return 0;
    }
}
