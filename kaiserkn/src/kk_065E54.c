/* ROM 0x065E54: task: 16 falling letters (table 0x065F9C): they bounce and get smaller until all left the screen.
 * ROM 0x065F46: draw the letter A0. */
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

/* ROM 0x000CFE: free the current task slot and leave to the scheduler. */
static int sKk_000CFE(const f3mem_t *m, f3regs_t *r)
{
    r->a[6] = rd32(m, 0x0040E162u);                                 /* 0x000CFE movea.l $40e162.l, a6 */
    wr16(m, r->a[6] - 2u, 0u);                                      /* 0x000D04 clr.w -$2(a6) */
    r->pc = 0x00000A92u;                                            /* 0x000D08 bra.w $a92 */
    return 0;
}

int Kk_065E54(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x065E54u: goto L_065E54;
    case 0x065F28u: goto L_065F28;
    case 0x065F40u: goto L_065F40;
    case 0x065F46u: goto L_065F46;
    default: return -1;
    }

L_065E54:
    r->d[0] = set_word(r->d[0], 0x000Fu);                           /* 0x065E54 move.w #$f, d0 */
    r->a[0] = a5 + 0x68C8u;                                         /* 0x065E58 lea.l $68c8(a5), a0 */
    r->a[1] = 0x00065F9Cu;                                          /* 0x065E5C lea.l $65f9c(pc), a1 */
    r->a[2] = r->a[0];                                              /* 0x065E60 movea.l a0, a2 */
L_065E62:
    wr32(m, r->a[0], rd32(m, r->a[1]));                             /* 0x065E62 move.l (a1), (a0) */
    wr32(m, r->a[0] + 0x0004u, rd32(m, r->a[1] + 0x0004u));         /* 0x065E64 move.l $4(a1), $4(a0) */
    wr16(m, r->a[0] + 0x0008u, rd16(m, r->a[1] + 0x0008u));         /* 0x065E6A move.w $8(a1), $8(a0) */
    wr16(m, r->a[0] + 0x000Au, 0x0000u);                            /* 0x065E70 move.w #$0, $a(a0) */
    wr16(m, r->a[0] + 0x000Cu, rd16(m, r->a[1] + 0x000Au));         /* 0x065E76 move.w $a(a1), $c(a0) */
    wr16(m, r->a[0] + 0x000Eu, 0x0000u);                            /* 0x065E7C move.w #$0, $e(a0) */
    wr16(m, r->a[0] + 0x0010u, rd16(m, r->a[1] + 0x000Cu));         /* 0x065E82 move.w $c(a1), $10(a0) */
    wr16(m, r->a[0] + 0x0016u, rd16(m, r->a[1] + 0x000Eu));         /* 0x065E88 move.w $e(a1), $16(a0) */
    wr8(m, r->a[0] + 0x0014u, 0u);                                  /* 0x065E8E clr.b $14(a0) */
    r->a[0] += 24u;                                                 /* 0x065E92 adda.w #$18, a0 */
    r->a[1] += 16u;                                                 /* 0x065E96 adda.w #$10, a1 */
    if (dbra(&r->d[0])) goto L_065E62;                              /* 0x065E9A dbra d0, $65e62 */
L_065E9E:
    r->a[0] = a5 + 0x68C8u;                                         /* 0x065E9E lea.l $68c8(a5), a0 */
    if (rd16(m, r->a[0] + 0x000Cu) != 0x0068u) goto L_065EB0;       /* 0x065EA2..0x065EA8 cmpi.w #$68, $c(a0) ; bne.b $65eb0 */
    wr8(m, a5 + 0x6317u, (uint8_t)(rd8(m, a5 + 0x6317u) | 0x02u));  /* 0x065EAA bset.b #$1, $6317(a5) */
L_065EB0:
    r->a[0] = r->a[2];                                              /* 0x065EB0 movea.l a2, a0 */
    r->d[1] = set_word(r->d[1], 0x000Fu);                           /* 0x065EB2 move.w #$f, d1 */
    r->d[2] = set_word(r->d[2], 0x0010u);                           /* 0x065EB6 move.w #$10, d2 */
L_065EBA:
    if ((int16_t)rd16(m, r->a[0] + 0x000Cu) > (int16_t)0xFFF0u) goto L_065ECA; /* 0x065EBA..0x065EC0 cmpi.w #$fff0, $c(a0) ; bgt.w $65eca */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] - 0x0001u)); goto L_065F12; /* 0x065EC4 subq.w #$1, d2 ; 0x065EC6 bra.w $65f12 */
L_065ECA:
    r->d[0] = rd32(m, r->a[0] + 0x0004u);                           /* 0x065ECA move.l $4(a0), d0 */
    wr32(m, r->a[0] + 0x0008u, rd32(m, r->a[0] + 0x0008u) + r->d[0]); /* 0x065ECE add.l d0, $8(a0) */
    r->d[0] = rd32(m, r->a[0]);                                     /* 0x065ED2 move.l (a0), d0 */
    if ((int8_t)rd8(m, r->a[0] + 0x0014u) >= 0) goto L_065EEA;      /* 0x065ED4..0x065ED8 tst.b $14(a0) ; bpl.b $65eea */
    r->d[0] = r->d[0] + 0x0000C000u;                                /* 0x065EDA addi.l #$c000, d0 */
    wr32(m, r->a[0], r->d[0]);                                      /* 0x065EE0 move.l d0, (a0) */
    wr32(m, r->a[0] + 0x000Cu, rd32(m, r->a[0] + 0x000Cu) - r->d[0]); goto L_065EFE; /* 0x065EE2 sub.l d0, $c(a0) ; 0x065EE6 bra.w $65efe */
L_065EEA:
    r->d[0] = r->d[0] - 0x0000C000u;                                /* 0x065EEA subi.l #$c000, d0 */
    wr32(m, r->a[0] + 0x000Cu, rd32(m, r->a[0] + 0x000Cu) + r->d[0]); /* 0x065EF0 add.l d0, $c(a0) */
    wr32(m, r->a[0], r->d[0]);                                      /* 0x065EF4 move.l d0, (a0) */
    if ((int32_t)r->d[0] < 0) goto L_065F2E;                        /* 0x065EF6..0x065EF8 tst.l d0 ; bmi.l $65f2e */
L_065EFE:
    if (rd16(m, r->a[0] + 0x0010u) == 0u) goto L_065F0E;            /* 0x065EFE..0x065F02 tst.w $10(a0) ; beq.w $65f0e */
    wr32(m, r->a[0] + 0x0010u, rd32(m, r->a[0] + 0x0010u) - 0x00040000u); /* 0x065F06 subi.l #$40000, $10(a0) */
L_065F0E:
    push_long(m, r, 0x00065F12u); goto L_065F46;                    /* 0x065F0E jsr $65f46(pc) */
L_065F12:
    r->a[0] += 24u;                                                 /* 0x065F12 adda.w #$18, a0 */
    if (dbra(&r->d[1])) goto L_065EBA;                              /* 0x065F16 dbra d1, $65eba */
    if ((uint16_t)r->d[2] == 0u) goto L_065F38;                     /* 0x065F1A..0x065F1C tst.w d2 ; beq.w $65f38 */
    return yield(m, r, 0x0001u, 0x00065F28u);                       /* 0x065F20..0x065F24 move.w #$1, -(a7) ; jsr $a86.w */
L_065F28:
    r->a[7] += 2u; goto L_065E9E;                                   /* 0x065F28 addq.l #$2, a7 ; 0x065F2A bra.w $65e9e */
L_065F2E:
    wr8(m, r->a[0] + 0x0014u, 0xFFu); goto L_065EBA;                /* 0x065F2E move.b #$ff, $14(a0) ; 0x065F34 bra.w $65eba */
L_065F38:
    return yield(m, r, 0x0001u, 0x00065F40u);                       /* 0x065F38..0x065F3C move.w #$1, -(a7) ; jsr $a86.w */
L_065F40:
    r->a[7] += 2u;                                                  /* 0x065F40 addq.l #$2, a7 */
    return call(m, r, 0x00065F46u, sKk_000CFE);                     /* 0x065F42 jsr $cfe.w */
L_065F46:
    push_long(m, r, r->a[2]);                                       /* 0x065F46 movem.l d0-d2/a0-a2, -(a7) */
    push_long(m, r, r->a[1]);
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);
    r->d[0] = set_word(r->d[0], 0x1453u);                           /* 0x065F4A move.w #$1453, d0 */
    r->d[5] = set_word(r->d[5], 0x00C0u);                           /* 0x065F4E move.w #$c0, d5 */
    if ((int8_t)rd8(m, a5 + 0x631Bu) <= (int8_t)0x03u) goto L_065F64; /* 0x065F52..0x065F58 cmpi.b #$3, $631b(a5) ; ble.w $65f64 */
    r->d[0] = set_word(r->d[0], 0x1456u);                           /* 0x065F5C move.w #$1456, d0 */
    r->d[5] = set_word(r->d[5], 0x00C0u);                           /* 0x065F60 move.w #$c0, d5 */
L_065F64:
    r->d[2] = set_word(r->d[2], rd16(m, r->a[0] + 0x0016u));        /* 0x065F64 move.w $16(a0), d2 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[0] + 0x0016u));        /* 0x065F68 move.w $16(a0), d3 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] & 0x00FFu)); /* 0x065F6C andi.w #$ff, d2 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[2])); /* 0x065F70 add.w d2, d0 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] & 0xFF00u)); /* 0x065F72 andi.w #$ff00, d3 */
    r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[5] + (uint16_t)r->d[3])); /* 0x065F76 add.w d3, d5 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[0] + 0x0008u));        /* 0x065F78 move.w $8(a0), d2 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[0] + 0x000Cu));        /* 0x065F7C move.w $c(a0), d3 */
    r->d[4] = set_byte(r->d[4], rd8(m, r->a[0] + 0x0011u));         /* 0x065F80 move.b $11(a0), d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)(((uint16_t)r->d[4] << 8) | ((uint16_t)r->d[4] >> 8))); /* 0x065F84 rol.w #$8, d4 */
    r->d[4] = set_byte(r->d[4], rd8(m, r->a[0] + 0x0011u));         /* 0x065F86 move.b $11(a0), d4 */
    r->d[4] = (r->d[4] << 16) | (r->d[4] >> 16);                    /* 0x065F8A swap d4 */
    r->d[4] = set_word(r->d[4], 0x0008u);                           /* 0x065F8C move.w #$8, d4 */
    if (call(m, r, 0x00065F96u, Kk_003E3C) < 0) return -1;          /* 0x065F90 jsr $3e3c.l */
    pop_long(m, r, &r->d[0]);                                       /* 0x065F96 movem.l (a7)+, d0-d2/a0-a2 */
    pop_long(m, r, &r->d[1]);
    pop_long(m, r, &r->d[2]);
    pop_long(m, r, &r->a[0]);
    pop_long(m, r, &r->a[1]);
    pop_long(m, r, &r->a[2]);
    goto RTS;                                                       /* 0x065F9A rts */
RTS:
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;
    switch (r->pc) {                                                /* back to a caller inside this file */
    case 0x065F12u: goto L_065F12;
    default: return 0;
    }
}
