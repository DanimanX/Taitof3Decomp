/* ROM 0x09D838: per-frame body of the round-intro / message task.
 *
 *   09D838  addq.l #2,a7 ; jsr $A894 (is a player at the stage edge?)
 *   09D840  taken -> 0x9D86A: d7 += 1, then while d7 < 0x1D4 run the
 *           0x9D8AA (d7 < 0x15C only), 0x9D95E and 0x9D9D0 sub-ticks and
 *           yield through 0x9D830 (push 1, $A010)
 *           not taken -> 0x9D842: A5+0x21C ? (A5-0x326B == 2 -> the 0xFFFF
 *           stamp at A5+0x20C8 and 0x045B5C) then 0x9D88A (pea 0x9DAA6,
 *           0x017578, 0x0064FA and the $A010 yield)
 *
 * The capture closes on the 0x9D834 yield: only the d7-increment path is
 * captured, so the 0x9D842 branch and the 0x9D88A tail return -1. */
#include "bb_auto.h"

/* ROM 0x00A894: true (d0 != 0) when a player is standing on the stage-exit
 * edge: byte A5-0x3280 == 2 and (A5-0x791C & 0x30), or byte A5-0x327F == 2
 * and (A5-0x7908 & 0x30). Returns 1 when the ROM's Z flag is clear. */
static int sub_00A894(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp = r->a[7];
    uint16_t d0 = 0u, d1;

    wr32(m, sp - 8u, r->d[0]);                 /* 0x00A894 movem.l d0-d1,-(a7) */
    wr32(m, sp - 4u, r->d[1]);
    if (rd8(m, a5 - 0x3280u) == 2u) {          /* 0x00A89A cmpi.b #2 */
        d1 = rd8(m, a5 - 0x791Cu);             /* 0x00A8A2 */
        if ((d1 & 0x30u) != 0u)                /* 0x00A8A6 andi.b #$30 ; beq */
            d0 = 0x00FFu;                      /* 0x00A8AC st.b d0 */
    }
    if (rd8(m, a5 - 0x327Fu) == 2u) {          /* 0x00A8AE */
        d1 = rd8(m, a5 - 0x7908u);             /* 0x00A8B6 */
        if ((d1 & 0x30u) != 0u)                /* 0x00A8BA */
            d0 = 0x00FFu;                      /* 0x00A8C0 */
    }
    r->d[0] = rd32(m, sp - 8u);                /* 0x00A8C2 tst.b d0 ; movem.l (a7)+ */
    r->d[1] = rd32(m, sp - 4u);
    r->a[7] = sp + 4u;                          /* 0x00A8C8 rts */
    return d0 != 0u ? 1 : 0;
}

int Bb_09D838(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint16_t d7;

    r->a[7] += 2u;                             /* 0x09D838 addq.l #$2,a7 */
    push_long(m, r, 0x0009D840u);              /* 0x09D83A jsr $a894.l */
    if (sub_00A894(m, r) != 0) {               /* 0x09D840 beq */
        if (rd8(m, a5 + 0x21Cu) != 0u) {       /* 0x09D842 tst.b $21c(a5) */
            if (rd8(m, a5 - 0x326Bu) != 2u)    /* 0x09D84C cmpi.b #2 ; bne */
                return -1;                     /* 0x09D868 -> 0x9D88A: no capture */
        }
        wr16(m, a5 + 0x20C8u, 0xFFFFu);        /* 0x09D858 move.w #$ffff */
        push_long(m, r, 0x0009D868u);          /* 0x09D862 jsr $45b5c.l */
        if (Bb_045B5C(m, r) < 0)
            return -1;
        return -1;                             /* 0x09D868 bra 0x9D88A: no capture */
    }

    r->d[7] += 1u;                             /* 0x09D86A addq.l #$1,d7 */
    d7 = (uint16_t)r->d[7];
    if ((int16_t)d7 >= (int16_t)0x01D4)        /* 0x09D86C cmpi.w #$1d4,d7 ; bpl */
        return -1;                             /* 0x09D870 -> 0x9D88A: no capture */
    if ((int16_t)d7 < (int16_t)0x015Cu) {      /* 0x09D872 cmpi.w #$15c,d7 ; bpl */
        push_long(m, r, 0x0009D87Cu);          /* 0x09D878 bsr $9d8aa */
        if (Bb_09D8AA(m, r) < 0)
            return -1;
    }
    push_long(m, r, 0x0009D880u);              /* 0x09D87C bsr $9d95e */
    if (Bb_09D95E(m, r) < 0)
        return -1;
    push_long(m, r, 0x0009D884u);              /* 0x09D880 bsr $9d9d0 */
    if (Bb_09D9D0(m, r) < 0)
        return -1;
    /* 0x09D884 bsr $9DAA4: a bare rts (no effect). */
    push_word(m, r, 1u);                       /* 0x09D830 move.w #$1,-(a7) */
    /* 0x09D834 dc.w $a010: frame yield, the capture closes here. */
    return 0;
}
