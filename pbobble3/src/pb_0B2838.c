/* ROM 0x0B2838: play sound 0x15 once and advance slot at A0 along mode-dependent X/Y delta tables. */
#include "pb_auto.h"

int Pb_0B2838(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a1;
    uint32_t d0;
    uint8_t step;

    if ((rd8(m, a0 + 1u) & 0x01u) == 0u) {          /* 0x0B2838..0x0B283E btst.b #$0, $1(a0) ; bne.b $b2854 */
        push_word(m, r, 0x0015u);                   /* 0x0B2840 move.w #$15, -(a7) */
        push_long(m, r, 0x000B284Au);               /* 0x0B2844 jsr $3c72.l */
        if (Pb_003C72(m, r) < 0) {
            return -1;
        }
        r->a[7] += 2u;                              /* 0x0B284A lea.l $2(a7), a7 */
        wr8(m, a0 + 1u, (uint8_t)(rd8(m, a0 + 1u) | 0x01u)); /* 0x0B284E bset.b #$0, $1(a0) */
    }

    d0 = (uint16_t)(rd8(m, a0 + 6u) - 2u);          /* 0x0B2854..0x0B285A moveq #$0, d0 ; move.b $6(a0), d0 ; subi.w #$2, d0 */
    if (rd16(m, 0x0041F76Eu) == 1u) {               /* 0x0B285E..0x0B2866 cmpi.w #$1, $41f76e.l ; beq.b $b2872 */
        a1 = rd32(m, 0x000B2928u + (uint32_t)((int32_t)(int16_t)d0 * 4)); /* 0x0B2872 */
    } else {
        a1 = rd32(m, 0x000B28C4u + (uint32_t)((int32_t)(int16_t)d0 * 4)); /* 0x0B2868 */
    }

    d0 = (uint32_t)(uint16_t)(rd8(m, a0 + 7u) << 2); /* 0x0B287A..0x0B2880 moveq #$0, d0 ; move.b $7(a0), d0 ; lsl.w #$2, d0 */
    a1 += (uint32_t)(int32_t)(int16_t)d0;           /* 0x0B2882 adda.w d0, a1 */
    wr16(m, a0 + 12u, rd16(m, a1 + 0u));            /* 0x0B2884 move.w (a1), $c(a0) */
    d0 = rd16(m, a1 + 2u);                          /* 0x0B2888 move.w $2(a1), d0 */
    a1 = rd32(m, 0x000B298Cu + (uint32_t)((int32_t)(int16_t)d0 * 4)); /* 0x0B288C */

    d0 = (uint32_t)rd8(m, a0 + 3u);                 /* 0x0B2894..0x0B2896 moveq #$0, d0 ; move.b $3(a0), d0 */
    step = rd8(m, a1 + d0);                         /* 0x0B289A move.b (a1, d0.w), d0 */
    d0 = step;
    if (step == 0x40u) {                            /* 0x0B289E..0x0B28A2 cmpi.b #$40, d0 ; beq.b $b28b4 */
        wr8(m, a0 + 0u, 0u);                        /* 0x0B28B4 clr.b (a0) */
        wr8(m, a0 + 1u, 0u);                        /* 0x0B28B6 clr.b $1(a0) */
        wr8(m, a0 + 6u, 0u);                        /* 0x0B28BA clr.b $6(a0) */
        wr8(m, a0 + 7u, 0u);                        /* 0x0B28BE clr.b $7(a0) */
    } else {
        d0 = (uint16_t)(int16_t)(int8_t)step;       /* 0x0B28A4 ext.w d0 */
        wr16(m, a0 + 14u, (uint16_t)(rd16(m, a0 + 14u) + (uint16_t)d0)); /* 0x0B28A6 add.w d0, $e(a0) */
        wr8(m, a0 + 3u, (uint8_t)(rd8(m, a0 + 3u) + 1u)); /* 0x0B28AA addi.b #$1, $3(a0) */
    }

    r->d[0] = d0;
    r->a[1] = a1;
    r->a[7] += 4u;                                  /* 0x0B28C2 rts */
    return 0;
}
