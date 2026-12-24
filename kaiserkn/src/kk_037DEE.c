/* ROM 0x037DEE: AI decision step: roll Kk_001FFA; if (D0 & 3) == 0 jump back to 0x037DE6, else approach to distance 0x3E via 0x02AC2E/0x02ABB0 (yielding via 0x000A86) or pick attack/action via Kk_02A96A/Kk_02A902/0x02AA3C. */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_037DEE(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x037E06u: goto L_037E06;
    case 0x037E32u: goto L_037E32;
    case 0x037E52u: goto L_037E52;
    case 0x037E5Cu: goto L_037E5C;
    case 0x037E72u: goto L_037E72;
    default: goto L_037DEE;
    }

L_037DEE:
    push_long(m, r, 0x037DF2u);                                        /* 0x037DEE jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));             /* 0x037DF2 andi.w #$3, d0 */
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x037DE6u);           /* 0x037DF6 beq.b $37de6 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] << 4));   /* 0x037DF8 lsl.w #$4, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x037DFA swap d0 */
    r->d[0] = set_word(r->d[0], 0x3Eu);                                /* 0x037DFC move.w #$3e, d0 */
    push_long(m, r, 0x037E06u);                                        /* 0x037E00 jsr $2ac2e.l */
    if ((r->pc = 0x02AC2Eu, Kk_02AC2E(m, r)) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_037E06:
    if ((r->sr & 4u) != 0u) goto L_037E60;                             /* 0x037E06 beq.b $37e60 */
    if ((int8_t)rd8(m, r->a[5] + 0x1398u) > 0) goto L_037E36;          /* 0x037E08 tst.b $1398(a5); 0x037E0C bgt.b $37e36 */
    if (rd16(m, r->a[5] + 0x13A6u) == 1u) goto L_037E36;               /* 0x037E0E cmpi.w #$1, $13a6(a5); 0x037E14 beq.b $37e36 */
    if ((int16_t)rd16(m, r->a[2] + 0x60u) > 0x22) goto L_037E36;       /* 0x037E16 cmpi.w #$22, $60(a2); 0x037E1C bgt.b $37e36 */
    push_long(m, r, 0x037E22u);                                        /* 0x037E1E jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0xFu));           /* 0x037E22 andi.w #$f, d0 */
    if ((uint16_t)r->d[0] != 0u) goto L_037E36;                        /* 0x037E26 bne.b $37e36 */
    r->d[0] = set_word(r->d[0], 0x42u);                                /* 0x037E28 move.w #$42, d0 */
    push_long(m, r, 0x037E32u);                                        /* 0x037E2C jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_037E32:
    return leave(r, 0x037B98u);                                        /* 0x037E32 bra.w $37b98 */
L_037E36:
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0xFBu;                         /* 0x037E36 move.b #$fb, d0 */
    if ((rd8(m, r->a[2] + 0xCu) & 0x1u) != 0u) {                       /* 0x037E3A btst.b #$0, $c(a2); 0x037E40 beq.b $37e46 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0xF7u;                     /* 0x037E42 move.b #$f7, d0 */
    }
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x037E46 swap d0 */
    r->d[0] = set_word(r->d[0], 9u);                                   /* 0x037E48 move.w #$9, d0 */
    push_long(m, r, 0x037E52u);                                        /* 0x037E4C jsr $2a902.l */
    r->pc = 0x02A902u;
    if (Kk_02A902(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_037E52:
    r->d[0] = set_word(r->d[0], 6u);                                   /* 0x037E52 move.w #$6, d0 */
    push_long(m, r, 0x037E5Cu);                                        /* 0x037E56 jsr $2aa3c.l */
    return leave(r, 0x02AA3Cu);
L_037E5C:
    return leave(r, 0x037B98u);                                        /* 0x037E5C bra.w $37b98 */
L_037E60:
    push_long(m, r, 0x037E64u);                                        /* 0x037E60 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    if ((int16_t)r->d[0] < 0) return leave(r, 0x037B98u);              /* 0x037E64 bmi.w $37b98 */
    r->d[0] = set_word(r->d[0], 0x3Du);                                /* 0x037E68 move.w #$3d, d0 */
    push_long(m, r, 0x037E72u);                                        /* 0x037E6C jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_037E72:
    return leave(r, 0x037B98u);                                        /* 0x037E72 bra.w $37b98 */
}
