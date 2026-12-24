/* ROM 0x00798C: input ring matcher with the pattern A0, or A1 when the opponent is to the right: motion, then a charge at its end. D0 = 0 found, else -1 (or the count left). */
#include "kk_auto.h"

static inline uint32_t set_byte(uint32_t reg, uint8_t b) { return (reg & 0xFFFFFF00u) | b; }

int Kk_00798C(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc == 0x0079A8u) goto L_0079A8;
    r->d[0] = rd32(m, rd32(m, r->a[2] + 0x6Cu) + 4u);                /* 0x00798C move.l ([$6c, a2], $4), d0 */
    if ((int32_t)r->d[0] > (int32_t)rd32(m, r->a[2] + 4u)) goto L_0079A8; /* 0x007994 cmp.l $4(a2), d0 ; 0x007998 bgt.b $79a8 */
    r->a[1] = r->a[0];                                               /* 0x00799A movea.l a0, a1 */
    goto L_0079A8;                                                   /* 0x00799C bra.b $79a8 */
L_0079A8:
    r->d[0] = set_word(r->d[0], 9u);                                 /* 0x0079A8 move.w #$9, d0 */
    r->a[0] = rd32(m, r->a[2] + 0x70u);                              /* 0x0079AC movea.l $70(a2), a0 */
L_0079B0:
    r->d[1] = set_byte(r->d[1], (uint8_t)(rd8(m, r->a[0])));         /* 0x0079B0 move.b (a0), d1 */
    r->d[1] = set_byte(r->d[1], (uint8_t)~r->d[1]);                  /* 0x0079B2 not.b d1 */
    r->d[1] = set_byte(r->d[1], (uint8_t)(r->d[1] & 0xFu));          /* 0x0079B4 andi.b #$f, d1 */
    if ((uint8_t)r->d[1] == rd8(m, r->a[1])) goto L_0079C4;          /* 0x0079B8 cmp.b (a1), d1 ; 0x0079BA beq.b $79c4 */
    r->a[0] += 1u;                                                   /* 0x0079BC addq.w #$1, a0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));           /* 0x0079BE dbra d0, $79b0 */
    if ((uint16_t)r->d[0] != 0xFFFFu) goto L_0079B0;
    r->pc = rd32(m, r->a[7]);                                        /* 0x0079C2 rts */
    r->a[7] += 4u;
    return 0;
L_0079C4:
    r->a[0] += 1u;                                                   /* 0x0079C4 addq.w #$1, a0 */
    r->a[1] += 1u;                                                   /* 0x0079C6 addq.w #$1, a1 */
    r->d[0] = 9u;                                                    /* 0x0079C8 moveq #$9, d0 */
L_0079CA:
    r->d[1] = set_byte(r->d[1], (uint8_t)(rd8(m, r->a[0])));         /* 0x0079CA move.b (a0), d1 */
    r->d[1] = set_byte(r->d[1], (uint8_t)~r->d[1]);                  /* 0x0079CC not.b d1 */
    r->d[1] = set_byte(r->d[1], (uint8_t)(r->d[1] & 0xFu));          /* 0x0079CE andi.b #$f, d1 */
    if ((uint8_t)r->d[1] == rd8(m, r->a[1])) goto L_0079DE;          /* 0x0079D2 cmp.b (a1), d1 ; 0x0079D4 beq.b $79de */
    r->a[0] += 1u;                                                   /* 0x0079D6 addq.w #$1, a0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));           /* 0x0079D8 dbra d0, $79ca */
    if ((uint16_t)r->d[0] != 0xFFFFu) goto L_0079CA;
    r->pc = rd32(m, r->a[7]);                                        /* 0x0079DC rts */
    r->a[7] += 4u;
    return 0;
L_0079DE:
    r->a[0] += 1u;                                                   /* 0x0079DE addq.w #$1, a0 */
    r->a[1] += 1u;                                                   /* 0x0079E0 addq.w #$1, a1 */
    r->d[0] = 9u;                                                    /* 0x0079E2 moveq #$9, d0 */
    if ((int8_t)rd8(m, r->a[1]) >= 0) goto L_0079CA;                 /* 0x0079E4 tst.b (a1) ; 0x0079E6 bpl.b $79ca */
    r->a[0] += 10u;                                                  /* 0x0079E8 adda.w #$a, a0 */
    r->a[1] += 1u;                                                   /* 0x0079EC addq.w #$1, a1 */
    r->d[0] = 0u;                                                    /* 0x0079EE moveq #$0, d0 */
    r->d[0] = set_byte(r->d[0], (uint8_t)(rd8(m, r->a[1])));         /* 0x0079F0 move.b (a1)+, d0 */
    r->a[1] += 1u;
    r->d[2] = set_byte(r->d[2], (uint8_t)(rd8(m, r->a[1])));         /* 0x0079F2 move.b (a1), d2 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 0xBu));         /* 0x0079F4 subi.w #$b, d0 */
L_0079F8:
    r->d[1] = set_byte(r->d[1], (uint8_t)(rd8(m, r->a[0])));         /* 0x0079F8 move.b (a0), d1 */
    r->d[1] = set_byte(r->d[1], (uint8_t)~r->d[1]);                  /* 0x0079FA not.b d1 */
    r->d[1] = set_byte(r->d[1], (uint8_t)(r->d[1] & 0xFu));          /* 0x0079FC andi.b #$f, d1 */
    if (((r->d[1] >> (r->d[2] & 31u)) & 1u) == 0u) goto L_007A0E;    /* 0x007A00 btst.l d2, d1 ; 0x007A02 beq.b $7a0e */
    r->a[0] += 1u;                                                   /* 0x007A04 addq.w #$1, a0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));           /* 0x007A06 dbra d0, $79f8 */
    if ((uint16_t)r->d[0] != 0xFFFFu) goto L_0079F8;
    r->d[0] = 0u;                                                    /* 0x007A0A moveq #$0, d0 */
    r->pc = rd32(m, r->a[7]);                                        /* 0x007A0C rts */
    r->a[7] += 4u;
    return 0;
L_007A0E:
    r->d[0] = 0xFFFFFFFFu;                                           /* 0x007A0E moveq #$ff, d0 */
    r->pc = rd32(m, r->a[7]);                                        /* 0x007A10 rts */
    r->a[7] += 4u;
    return 0;
}
