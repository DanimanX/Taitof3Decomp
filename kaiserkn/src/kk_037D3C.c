/* ROM 0x037D3C: AI attack/retreat decision loop using PRNG (0x001FFA) and range check Kk_02AC2E, exiting to 0x037B98 when range check succeeds and PRNG & 3 == 0. */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_037D3C(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x037D6Cu: goto L_037D6C;
    case 0x037D96u: goto L_037D96;
    case 0x037DAAu: goto L_037DAA;
    case 0x037DC4u: goto L_037DC4;
    case 0x037DD2u: goto L_037DD2;
    default: goto L_037D3C;
    }

L_037D3C:
    if (rd16(m, r->a[3] + 0x1Au) != 0u) return leave(r, 0x037D20u);    /* 0x037D3C tst.w $1a(a3); 0x037D40 bne.b $37d20 */
    push_long(m, r, 0x037D46u);                                        /* 0x037D42 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));             /* 0x037D46 andi.w #$3, d0 */
    if ((uint16_t)r->d[0] == 0u) goto L_037DAE;                        /* 0x037D4A beq.b $37dae */
    push_long(m, r, 0x037D50u);                                        /* 0x037D4C jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 7u));             /* 0x037D50 andi.w #$7, d0 */
    if ((uint16_t)r->d[0] == 0u) goto L_037D3C;                        /* 0x037D54 beq.b $37d3c */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] << 3));   /* 0x037D56 lsl.w #$3, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x037D58 swap d0 */
    push_long(m, r, 0x037D5Eu);                                        /* 0x037D5A jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 7u));             /* 0x037D5E andi.w #$7, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x6Fu));          /* 0x037D62 addi.w #$6f, d0 */
    push_long(m, r, 0x037D6Cu);                                        /* 0x037D66 jsr $2ac2e.l */
    if ((r->pc = 0x02AC2Eu, Kk_02AC2E(m, r)) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_037D6C:
    if ((r->sr & 4u) != 0u) return leave(r, 0x037B98u);                /* 0x037D6C beq.w $37b98 */
L_037D70:
    push_long(m, r, 0x037D74u);                                        /* 0x037D70 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));             /* 0x037D74 andi.w #$3, d0 */
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x037B98u);           /* 0x037D78 beq.w $37b98 */
    if ((uint16_t)r->d[0] == 3u) goto L_037DA0;                        /* 0x037D7C cmpi.w #$3, d0; 0x037D80 beq.b $37da0 */
    push_long(m, r, 0x037D86u);                                        /* 0x037D82 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 7u));             /* 0x037D86 andi.w #$7, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + r->d[0]));        /* 0x037D8A add.w d0, d0 */
    r->d[0] = set_word(r->d[0], rd16(m, 0x037DD6u + (uint32_t)(int16_t)r->d[0])); /* 0x037D8C move.w $37dd6(pc, d0.w), d0 */
    push_long(m, r, 0x037D96u);                                        /* 0x037D90 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_037D96:
    push_long(m, r, 0x037D9Au);                                        /* 0x037D96 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    if ((int16_t)r->d[0] < 0) goto L_037D70;                           /* 0x037D9A bmi.b $37d70 */
    return leave(r, 0x037B98u);                                        /* 0x037D9C bra.w $37b98 */
L_037DA0:
    r->d[0] = set_word(r->d[0], 0x3Du);                                /* 0x037DA0 move.w #$3d, d0 */
    push_long(m, r, 0x037DAAu);                                        /* 0x037DA4 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_037DAA:
    return leave(r, 0x037B98u);                                        /* 0x037DAA bra.w $37b98 */
L_037DAE:
    push_long(m, r, 0x037DB2u);                                        /* 0x037DAE jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 7u));             /* 0x037DB2 andi.w #$7, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] << 3));   /* 0x037DB6 lsl.w #$3, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x037DB8 swap d0 */
    r->d[0] = set_word(r->d[0], 0x80u);                                /* 0x037DBA move.w #$80, d0 */
    push_long(m, r, 0x037DC4u);                                        /* 0x037DBE jsr $2ac2e.l */
    if ((r->pc = 0x02AC2Eu, Kk_02AC2E(m, r)) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_037DC4:
    if ((r->sr & 4u) != 0u) return leave(r, 0x037B98u);                /* 0x037DC4 beq.w $37b98 */
    r->d[0] = set_word(r->d[0], 0xFu);                                 /* 0x037DC8 move.w #$f, d0 */
    push_long(m, r, 0x037DD2u);                                        /* 0x037DCC jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_037DD2:
    return leave(r, 0x037B98u);                                        /* 0x037DD2 bra.w $37b98 */
}
