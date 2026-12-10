/* ROM 0x08E604: Queue the five segments of the boss upper appendage */
#include "gl_auto.h"




int Gl_08E604(const f3mem_t *m, f3regs_t *r)
{
    int negative = 0;

    /* 0x08E604 move.l (a7)+, $178(a4) */
    wr32(m, r->a[4] + 0x178u, rd32(m, r->a[7]));
    r->a[7] += 4u;
    /* 0x08E608 tst.w $1b8(a4) */
    negative = (int16_t)(rd16(m, r->a[4] + 0x1b8u)) < 0;
    /* 0x08E60C bmi.w $8e6f2 */
    if (negative) goto L_08E6F2;
    /* 0x08E610 lea.l $c42b8.l, a0 */
    r->a[0] = 0x0C42B8u;
    /* 0x08E616 movem.l (a7), d0-d5 */
    for (unsigned i = 0; i < 6u; ++i)
        r->d[i] = rd32(m, r->a[7] + 4u * i);
    /* 0x08E61A move.w $1ee(a4), d6 */
    r->d[6] = set_word(r->d[6], rd16(m, r->a[4] + 0x1eeu));
    /* 0x08E61E subi.w #$50, d6 */
    r->d[6] = set_word(r->d[6], (uint16_t)r->d[6] - 0x50u);
    /* 0x08E622 muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x08E624 asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x08E626 add.w d6, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[1] + (uint16_t)r->d[6]);
    /* 0x08E628 addq.w #$2, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)r->d[2] + 0x2u);
    /* 0x08E62A move.w #$88, d3 */
    r->d[3] = set_word(r->d[3], 0x88u);
    /* 0x08E62E tst.w $1cc(a4) */
    negative = (int16_t)(rd16(m, r->a[4] + 0x1ccu)) < 0;
    /* 0x08E632 bmi.b $8e63e */
    if (negative) goto L_08E63E;
    /* 0x08E634 subq.w #$1, $1cc(a4) */
    negative = (int16_t)(rd16(m, r->a[4] + 0x1ccu) - 0x1u) < 0;
    wr16(m, r->a[4] + 0x1ccu, rd16(m, r->a[4] + 0x1ccu) - 0x1u);
    /* 0x08E638 bmi.b $8e63e */
    if (negative) goto L_08E63E;
    /* 0x08E63A move.w #$a0, d3 */
    r->d[3] = set_word(r->d[3], 0xa0u);
L_08E63E:
    /* 0x08E63E move.w d3, d7 */
    r->d[7] = set_word(r->d[7], (uint16_t)r->d[3]);
    /* 0x08E640 moveq #$0, d5 */
    r->d[5] = 0x0u;
    /* 0x08E642 jsr $2ecce.l */
    push_long(m, r, 0x08E648u);
    if (Gl_02ECCE(m, r) < 0)
        return -1;
    /* 0x08E648 lea.l $c42b8.l, a0 */
    r->a[0] = 0x0C42B8u;
    /* 0x08E64E movem.l (a7), d0-d5 */
    for (unsigned i = 0; i < 6u; ++i)
        r->d[i] = rd32(m, r->a[7] + 4u * i);
    /* 0x08E652 move.w $1ee(a4), d6 */
    r->d[6] = set_word(r->d[6], rd16(m, r->a[4] + 0x1eeu));
    /* 0x08E656 subi.w #$50, d6 */
    r->d[6] = set_word(r->d[6], (uint16_t)r->d[6] - 0x50u);
    /* 0x08E65A muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x08E65C asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x08E65E add.w d6, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[1] + (uint16_t)r->d[6]);
    /* 0x08E660 subi.w #$10, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[1] - 0x10u);
    /* 0x08E664 addq.w #$2, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)r->d[2] + 0x2u);
    /* 0x08E666 move.w d7, d3 */
    r->d[3] = set_word(r->d[3], (uint16_t)r->d[7]);
    /* 0x08E668 moveq #$1, d5 */
    r->d[5] = 0x1u;
    /* 0x08E66A jsr $2ecce.l */
    push_long(m, r, 0x08E670u);
    if (Gl_02ECCE(m, r) < 0)
        return -1;
    /* 0x08E670 lea.l $c42b8.l, a0 */
    r->a[0] = 0x0C42B8u;
    /* 0x08E676 movem.l (a7), d0-d5 */
    for (unsigned i = 0; i < 6u; ++i)
        r->d[i] = rd32(m, r->a[7] + 4u * i);
    /* 0x08E67A move.w $1ee(a4), d6 */
    r->d[6] = set_word(r->d[6], rd16(m, r->a[4] + 0x1eeu));
    /* 0x08E67E move.w d6, d3 */
    r->d[3] = set_word(r->d[3], (uint16_t)r->d[6]);
    /* 0x08E680 asr.w #$2, d3 */
    r->d[3] = set_word(r->d[3], (int16_t)(uint16_t)r->d[3] >> 0x2u);
    /* 0x08E682 sub.w d3, d6 */
    r->d[6] = set_word(r->d[6], (uint16_t)r->d[6] - (uint16_t)r->d[3]);
    /* 0x08E684 subi.w #$50, d6 */
    r->d[6] = set_word(r->d[6], (uint16_t)r->d[6] - 0x50u);
    /* 0x08E688 muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x08E68A asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x08E68C add.w d6, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[1] + (uint16_t)r->d[6]);
    /* 0x08E68E subi.w #$10, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[1] - 0x10u);
    /* 0x08E692 addq.w #$2, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)r->d[2] + 0x2u);
    /* 0x08E694 move.w d7, d3 */
    r->d[3] = set_word(r->d[3], (uint16_t)r->d[7]);
    /* 0x08E696 moveq #$1, d5 */
    r->d[5] = 0x1u;
    /* 0x08E698 jsr $2ecce.l */
    push_long(m, r, 0x08E69Eu);
    if (Gl_02ECCE(m, r) < 0)
        return -1;
    /* 0x08E69E lea.l $c42b8.l, a0 */
    r->a[0] = 0x0C42B8u;
    /* 0x08E6A4 movem.l (a7), d0-d5 */
    for (unsigned i = 0; i < 6u; ++i)
        r->d[i] = rd32(m, r->a[7] + 4u * i);
    /* 0x08E6A8 move.w $1ee(a4), d6 */
    r->d[6] = set_word(r->d[6], rd16(m, r->a[4] + 0x1eeu));
    /* 0x08E6AC asr.w #$1, d6 */
    r->d[6] = set_word(r->d[6], (int16_t)(uint16_t)r->d[6] >> 0x1u);
    /* 0x08E6AE subi.w #$50, d6 */
    r->d[6] = set_word(r->d[6], (uint16_t)r->d[6] - 0x50u);
    /* 0x08E6B2 muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x08E6B4 asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x08E6B6 add.w d6, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[1] + (uint16_t)r->d[6]);
    /* 0x08E6B8 subi.w #$10, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[1] - 0x10u);
    /* 0x08E6BC addq.w #$2, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)r->d[2] + 0x2u);
    /* 0x08E6BE move.w d7, d3 */
    r->d[3] = set_word(r->d[3], (uint16_t)r->d[7]);
    /* 0x08E6C0 moveq #$1, d5 */
    r->d[5] = 0x1u;
    /* 0x08E6C2 jsr $2ecce.l */
    push_long(m, r, 0x08E6C8u);
    if (Gl_02ECCE(m, r) < 0)
        return -1;
    /* 0x08E6C8 lea.l $c42b8.l, a0 */
    r->a[0] = 0x0C42B8u;
    /* 0x08E6CE movem.l (a7), d0-d5 */
    for (unsigned i = 0; i < 6u; ++i)
        r->d[i] = rd32(m, r->a[7] + 4u * i);
    /* 0x08E6D2 move.w $1ee(a4), d6 */
    r->d[6] = set_word(r->d[6], rd16(m, r->a[4] + 0x1eeu));
    /* 0x08E6D6 asr.w #$2, d6 */
    r->d[6] = set_word(r->d[6], (int16_t)(uint16_t)r->d[6] >> 0x2u);
    /* 0x08E6D8 subi.w #$50, d6 */
    r->d[6] = set_word(r->d[6], (uint16_t)r->d[6] - 0x50u);
    /* 0x08E6DC muls.w d5, d6 */
    r->d[6] = (uint32_t)(int16_t)(uint16_t)r->d[6] * (uint32_t)(int16_t)(uint16_t)r->d[5];
    /* 0x08E6DE asr.l #$8, d6 */
    r->d[6] = (int32_t)r->d[6] >> 0x8u;
    /* 0x08E6E0 add.w d6, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[1] + (uint16_t)r->d[6]);
    /* 0x08E6E2 subi.w #$10, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[1] - 0x10u);
    /* 0x08E6E6 addq.w #$2, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)r->d[2] + 0x2u);
    /* 0x08E6E8 move.w d7, d3 */
    r->d[3] = set_word(r->d[3], (uint16_t)r->d[7]);
    /* 0x08E6EA moveq #$1, d5 */
    r->d[5] = 0x1u;
    /* 0x08E6EC jsr $2ecce.l */
    push_long(m, r, 0x08E6F2u);
    if (Gl_02ECCE(m, r) < 0)
        return -1;
L_08E6F2:
    /* 0x08E6F2 movea.l $178(a4), a0 */
    r->a[0] = rd32(m, r->a[4] + 0x178u);
    /* 0x08E6F6 jmp (a0) */
    return 0;
}
