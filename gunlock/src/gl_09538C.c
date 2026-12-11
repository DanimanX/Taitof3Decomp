/* ROM 0x09538C: Load stage-indexed parameters and clear 12 0x1E-byte sub-slots. */
#include "gl_auto.h"

int Gl_09538C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = r->d[0];
    uint32_t d1 = r->d[1];
    uint32_t d2 = r->d[2];
    uint32_t a0;
    uint32_t a3;
    uint32_t a4 = r->a[4];

    /* 0x09538C move.w -$5cf0(a5), d0 */
    d0 = set_word(d0, rd16(m, r->a[5] - 0x5CF0u));
    /* 0x095390 lsl.w #$5, d0 */
    d0 = set_word(d0, d0 << 5u);
    /* 0x095392 lea.l $95406(pc, d0.w), a0 */
    a0 = 0x095406u + (int32_t)(int16_t)d0;
    /* 0x095396 move.b $41(a4), d0 */
    d0 = (d0 & 0xFFFFFF00u) | rd8(m, a4 + 0x41u);
    /* 0x09539A andi.w #$1, d0 */
    d0 = set_word(d0, d0 & 1u);
    /* 0x09539E move.w $8(a0, d0.w * 2), $38(a4) */
    wr16(m, a4 + 0x38u, rd16(m, a0 + 8u + (int32_t)(int16_t)d0 * 2));
    /* 0x0953A4 move.w $c(a0, d0.w * 2), $78(a4) */
    wr16(m, a4 + 0x78u, rd16(m, a0 + 0xCu + (int32_t)(int16_t)d0 * 2));
    /* 0x0953AA move.w $4(a0, d0.w * 2), $7e(a4) */
    wr16(m, a4 + 0x7Eu, rd16(m, a0 + 4u + (int32_t)(int16_t)d0 * 2));
    /* 0x0953B0 move.b $42(a4), d0 */
    d0 = (d0 & 0xFFFFFF00u) | rd8(m, a4 + 0x42u);
    /* 0x0953B4 andi.w #$1, d0 */
    d0 = set_word(d0, d0 & 1u);
    /* 0x0953B8 move.w (a0, d0.w * 2), $84(a4) */
    wr16(m, a4 + 0x84u, rd16(m, a0 + (int32_t)(int16_t)d0 * 2));
    /* 0x0953BE move.w $10(a0, d0.w * 4), $80(a4) */
    wr16(m, a4 + 0x80u, rd16(m, a0 + 0x10u + (int32_t)(int16_t)d0 * 4));
    /* 0x0953C4 move.w $12(a0, d0.w * 4), $82(a4) */
    wr16(m, a4 + 0x82u, rd16(m, a0 + 0x12u + (int32_t)(int16_t)d0 * 4));
    /* 0x0953CA move.l $95606(pc, d0.w * 4), $74(a4) */
    wr32(m, a4 + 0x74u, rd32(m, 0x095606u + (int32_t)(int16_t)d0 * 4));

    /* 0x0953D2 lea.l $a0(a4), a3 */
    a3 = a4 + 0xA0u;
    /* 0x0953D6 move.w $38(a4), d0 */
    d0 = set_word(d0, rd16(m, a4 + 0x38u));
    /* 0x0953DA lsr.w #$8, d0 */
    d0 = set_word(d0, (uint16_t)d0 >> 8u);
    /* 0x0953DC lsr.w #$1, d0 */
    d0 = set_word(d0, (uint16_t)d0 >> 1u);
    /* 0x0953DE move.w #$8f, d1 */
    d1 = set_word(d1, 0x8Fu);
    /* 0x0953E2 move.w #$b, d2 */
    d2 = set_word(d2, 0xBu);
loc_0953E6:
    /* 0x0953E6 clr.w (a3) */
    wr16(m, a3, 0u);
    /* 0x0953E8 move.b d0, $2(a3) */
    wr8(m, a3 + 2u, (uint8_t)d0);
    /* 0x0953EC move.b d0, $3(a3) */
    wr8(m, a3 + 3u, (uint8_t)d0);
    /* 0x0953F0 move.w d1, $18(a3) */
    wr16(m, a3 + 0x18u, (uint16_t)d1);
    /* 0x0953F4 clr.w $1a(a3) */
    wr16(m, a3 + 0x1Au, 0u);
    /* 0x0953F8 clr.w $1c(a3) */
    wr16(m, a3 + 0x1Cu, 0u);
    /* 0x0953FC lea.l $1e(a3), a3 */
    a3 += 0x1Eu;
    /* 0x095400 dbra d2, $953e6 */
    d2 = set_word(d2, d2 - 1u);
    if ((uint16_t)d2 != 0xFFFFu)
        goto loc_0953E6;

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->a[0] = a0;
    r->a[3] = a3;
    /* 0x095404 rts */
    r->a[7] += 4u;
    return 0;
}
