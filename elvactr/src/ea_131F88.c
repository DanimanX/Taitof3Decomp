/* ROM 0x131F88: while the A5+0x34E8 countdown has run out, step the A5+0x34EC
 * index into the 0x132082 steering table and convert the pair it yields into
 * the two scaled velocity words at A5-0x7EFA / A5-0x7EF6 (unsigned when
 * A5-0x7EC2 is clear, signed the other way round). */
#include "ea_auto.h"

enum { ZERO = 4u, NEGATIVE = 8u, OVERFLOW = 2u };

static uint32_t logic_cc(unsigned cc, uint32_t result, unsigned bits)
{
    const uint32_t sign = 1u << (bits - 1u);
    result &= UINT32_MAX >> (32u - bits);
    return (result == 0u ? ZERO : 0u) | (result & sign ? NEGATIVE : 0u) | (cc & 1u);
}

static uint32_t alu(unsigned *cc, uint32_t lhs, uint32_t rhs,
                    unsigned bits, int subtract, int set_extend)
{
    const uint32_t mask = UINT32_MAX >> (32u - bits);
    const uint32_t sign = 1u << (bits - 1u);
    lhs &= mask;
    rhs &= mask;
    const uint32_t result = (subtract ? lhs - rhs : lhs + rhs) & mask;
    const int carry = subtract ? lhs < rhs : rhs > mask - lhs;
    const uint32_t overflow = (lhs ^ result) & (subtract ? lhs ^ rhs : ~(lhs ^ rhs));
    *cc = logic_cc(*cc, result, bits) | (carry ? 1u : 0u)
          | (overflow & sign ? OVERFLOW : 0u);
    if (set_extend)
        *cc = (*cc & ~1u) | (carry ? 1u : 0u);
    return result;
}

int Ea_131F88(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0];
    uint32_t d1 = r->d[1];
    unsigned cc = 0;

    /* 131F88 move.w $34e8(a5),d0 ; 131F8C subq.w #1,d0 ; 131F8E bgt.w $131ffc */
    d0 = set_word(d0, rd16(m, a5 + 0x34E8u));
    d0 = set_word(d0, alu(&cc, d0, 1u, 16u, 1, 0));
    /* bgt: Z clear and N == V (subq.w #1 overflows at 0x8000 only) */
    if (!(cc & ZERO) && ((cc & NEGATIVE) != 0u) == ((cc & OVERFLOW) != 0u))
        goto out;

    /* 131F92 move.w $34ec(a5),d0 ; 131F96 addq.w #1,d0 ;
     * 131F98 move.w (0xe8,pc,d0.w*2),d0 -- PC = the extension word 0x131F9A,
     * so the table base is 0x131F9A + 0xE8 = 0x132082. */
    d0 = set_word(d0, rd16(m, a5 + 0x34ECu));
    d0 = set_word(d0, alu(&cc, d0, 1u, 16u, 0, 0));
    d0 = set_word(d0, rd16(m, 0x132082u + (uint32_t)(int32_t)(int16_t)d0 * 2u));

    /* 131FA0 tst.w -$7ec2(a5) ; 131FA4 bne.b $131fce */
    if (rd16(m, a5 - 0x7EC2u) == 0u) {
        /* 131FA6 move.w d0,d1 ; 131FA8 lsr.w #8,d0 ; 131FAA andi.w #$ff,d1 ;
         * 131FAE subq.w #1,d1 ; 131FB0 eori.w #$7f,d1 */
        d1 = set_word(d1, (uint16_t)d0);
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 >> 8));
        d1 = set_word(d1, (uint16_t)((uint16_t)d1 & 0x00FFu));
        d1 = set_word(d1, alu(&cc, d1, 1u, 16u, 1, 0));
        d1 = set_word(d1, (uint16_t)((uint16_t)d1 ^ 0x007Fu));
        /* 131FB4 mulu.w #$bd,d0 ; 131FB8 mulu.w #$35,d1 ;
         * 131FBC/131FC2 addi.l, 131FC8 lsr.l #8 ; 131FCA lsr.l #7 */
        d0 = (uint32_t)(uint16_t)d0 * 0x00BDu;
        d1 = (uint32_t)(uint16_t)d1 * 0x0035u;
        d0 += 0x00000080u;
        d1 += 0x00000040u;
        d0 >>= 8;
        d1 >>= 7;
    } else {
        /* 131FCE..131FF2: the same pair, signed, with -0x98/-0xB4 factors */
        d1 = set_word(d1, (uint16_t)d0);
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 >> 8));
        d1 = set_word(d1, (uint16_t)((uint16_t)d1 & 0x00FFu));
        d1 = set_word(d1, alu(&cc, d1, 1u, 16u, 1, 0));
        d1 = set_word(d1, (uint16_t)((uint16_t)d1 ^ 0x007Fu));
        d0 = (uint32_t)((int32_t)(int16_t)d0 * -152);  /* muls.w #$ff68 */
        d1 = (uint32_t)((int32_t)(int16_t)d1 * -180);  /* muls.w #$ff4c */
        d0 -= 0x00000080u;
        d1 -= 0x00000040u;
        d0 >>= 8;
        d1 >>= 7;
    }

    /* 131FF4 move.w d0,-$7efa(a5) ; 131FF8 move.w d1,-$7ef6(a5) */
    wr16(m, a5 - 0x7EFAu, (uint16_t)d0);
    wr16(m, a5 - 0x7EF6u, (uint16_t)d1);

out:
    r->d[0] = set_word(r->d[0], (uint16_t)d0);
    r->d[1] = set_word(r->d[1], (uint16_t)d1);
    r->a[7] += 4u;                                   /* 131FFC rts */
    return 0;
}
