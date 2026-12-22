/* ROM 0x00C90C: load the constants of character A2+0xE8 (0x2A bytes each at 0x08B058); lower the damage value on later rounds. */
#include "kk_auto.h"

static inline uint32_t set_byte(uint32_t reg, uint8_t b) { return (reg & 0xFFFFFF00u) | b; }

int Kk_00C90C(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = 0u;                                                    /* 0x00C90C moveq #$0, d0 */
    r->d[0] = set_byte(r->d[0], (uint8_t)(rd8(m, r->a[2] + 0xE8u))); /* 0x00C90E move.b $e8(a2), d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)r->d[0] * (uint32_t)(int32_t)(int16_t)0x2Au; /* 0x00C912 muls.w #$2a, d0 */
    r->a[0] = 0x08B058u;                                             /* 0x00C916 lea.l $8b058.l, a0 */
    r->a[0] += r->d[0];                                              /* 0x00C91C adda.w d0, a0 */
    wr8(m, r->a[2] + 0x1Du, rd8(m, r->a[0]));                        /* 0x00C91E move.b (a0), $1d(a2) */
    wr8(m, r->a[2] + 0xBDu, rd8(m, r->a[0]));                        /* 0x00C922 move.b (a0), $bd(a2) */
    wr8(m, r->a[2] + 0x21u, rd8(m, r->a[0] + 1u));                   /* 0x00C926 move.b $1(a0), $21(a2) */
    wr8(m, r->a[2] + 0x23u, rd8(m, r->a[0] + 2u));                   /* 0x00C92C move.b $2(a0), $23(a2) */
    wr8(m, r->a[2] + 0x57u, rd8(m, r->a[0] + 3u));                   /* 0x00C932 move.b $3(a0), $57(a2) */
    wr32(m, r->a[2] + 0x44u, rd32(m, r->a[0] + 6u));                 /* 0x00C938 move.l $6(a0), $44(a2) */
    wr32(m, r->a[2] + 0x48u, rd32(m, r->a[0] + 0xAu));               /* 0x00C93E move.l $a(a0), $48(a2) */
    wr32(m, r->a[2] + 0x4Cu, rd32(m, r->a[0] + 0xEu));               /* 0x00C944 move.l $e(a0), $4c(a2) */
    wr32(m, r->a[2] + 0x50u, rd32(m, r->a[0] + 0x12u));              /* 0x00C94A move.l $12(a0), $50(a2) */
    wr16(m, r->a[2] + 0x94u, rd16(m, r->a[0] + 0x16u));              /* 0x00C950 move.w $16(a0), $94(a2) */
    wr16(m, r->a[2] + 0x8Eu, rd16(m, r->a[0] + 0x18u));              /* 0x00C956 move.w $18(a0), $8e(a2) */
    wr16(m, r->a[2] + 0x92u, rd16(m, r->a[0] + 0x1Au));              /* 0x00C95C move.w $1a(a0), $92(a2) */
    wr32(m, r->a[2] + 0x24u, rd32(m, r->a[0] + 0x1Cu));              /* 0x00C962 move.l $1c(a0), $24(a2) */
    wr32(m, r->a[2] + 0x28u, rd32(m, r->a[0] + 0x20u));              /* 0x00C968 move.l $20(a0), $28(a2) */
    wr16(m, r->a[2] + 0x16u, rd16(m, r->a[0] + 0x24u));              /* 0x00C96E move.w $24(a0), $16(a2) */
    wr32(m, r->a[2] + 0x78u, rd32(m, r->a[0] + 0x26u));              /* 0x00C974 move.l $26(a0), $78(a2) */
    r->a[1] = rd32(m, r->a[0] + 0x26u);                              /* 0x00C97A movea.l $26(a0), a1 */
    wr32(m, r->a[2] + 0x78u, r->a[1]);                               /* 0x00C97E move.l a1, $78(a2) */
    if ((int16_t)rd16(m, r->a[5] + 0x13BCu) < 2) goto L_00C9A4;      /* 0x00C982 cmpi.w #$2, $13bc(a5) ; 0x00C988 blt.b $c9a4 */
    if (rd8(m, r->a[2] + 0xE9u) == 0u) goto L_00C9A4;                /* 0x00C98A tst.b $e9(a2) ; 0x00C98E beq.b $c9a4 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x8Eu));           /* 0x00C990 move.w $8e(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((int16_t)r->d[0] >> 4));  /* 0x00C994 asr.w #$4, d0 */
    if (rd16(m, r->a[5] + 0x13BCu) == 3u) goto L_00C9A0;             /* 0x00C996 cmpi.w #$3, $13bc(a5) ; 0x00C99C beq.b $c9a0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((int16_t)r->d[0] >> 1));  /* 0x00C99E asr.w #$1, d0 */
L_00C9A0:
    wr16(m, r->a[2] + 0x8Eu, rd16(m, r->a[2] + 0x8Eu) - (uint16_t)r->d[0]); /* 0x00C9A0 sub.w d0, $8e(a2) */
L_00C9A4:
    r->pc = rd32(m, r->a[7]);                                        /* 0x00C9A4 rts */
    r->a[7] += 4u;
    return 0;
}
