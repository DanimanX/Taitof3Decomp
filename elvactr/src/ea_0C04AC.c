/* ROM 0x0C04AC: average the two signed coordinate bytes of the current
 * elevator record, mirror the 16-bit "span" word, and store the resulting
 * rectangle (x0,y0,x1,y1) at A4+0x8E..0x94; when the A4+0x6A flag is set the
 * X pair is reflected inside the span (x = span - x).
 *
 *   0C04AC  A0 = long at A4+0x9C (pointer) + 0x1C            lea.l ([$9c,a4],$1c),a0
 *   0C04B4  D0.b = byte (A0)+ ; D1.b = byte (A0)+ ; D2.w = word (A0)+
 *   0C04BA  ext.w D0 ; ext.w D1 ; ext.w D2                   (low BYTE sign-extended to word,
 *                                                           so the high byte of D2's word
 *                                                           load is discarded)
 *   0C04C0  D0 = (D0 + D1) ; asr.w #1,D0                     (signed average)
 *   0C04C4  tst.w A4+0x6A ; beq 0C04DE
 *   0C04CA  A0 = long at (long at A4+0x9C)              movea.l ([$9c,a4]),a0
 *   0C04D0  D1 = ((word at A0+2) + 1) << 4 - 1 ; D0 = -D0 + D1
 *   0C04DE  A4+0x8E = D0.w ; A4+0x90 = D2.w ; A4+0x92 = D0.w ; A4+0x94 = D2.w
 *   0C04EE  rts
 *
 * Only D0, D1, D2 and A0 are clobbered; every other register survives. */
#include "ea_auto.h"

int Ea_0C04AC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2];
    uint32_t a0;
    uint32_t rec;

    /* 0x0C04AC lea.l ([$9c,a4],$1c),a0 : memory-indirect pointer + outer disp */
    rec = rd32(m, a4 + 0x009Cu);
    a0 = rec + 0x001Cu;

    /* 0x0C04B4..0x0C04B8 read the record header: two bytes + one word */
    d0 = (d0 & 0xFFFFFF00u) | rd8(m, a0);              /* move.b (a0)+,d0 */
    a0 += 1u;
    d1 = (d1 & 0xFFFFFF00u) | rd8(m, a0);              /* move.b (a0)+,d1 */
    a0 += 1u;
    d2 = (d2 & 0xFFFF0000u) | rd16(m, a0);             /* move.w (a0)+,d2 */
    a0 += 2u;

    /* 0x0C04BA..0x0C04BE ext.w : sign-extend the low BYTE of each register into its
     * low word; for D2 this also drops the high byte of the word just loaded. */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)(int16_t)(int8_t)(d0 & 0xFFu);
    d1 = (d1 & 0xFFFF0000u) | (uint16_t)(int16_t)(int8_t)(d1 & 0xFFu);
    d2 = (d2 & 0xFFFF0000u) | (uint16_t)(int16_t)(int8_t)(d2 & 0xFFu);

    /* 0x0C04C0 add.w d1,d0 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 + (uint16_t)d1);

    /* 0x0C04C2 asr.w #1,d0 : arithmetic shift of the signed 16-bit value */
    d0 = (d0 & 0xFFFF0000u) |
         (uint16_t)(int16_t)((int32_t)(int16_t)(uint16_t)d0 >> 1);

    /* 0x0C04C4 tst.w $6a(a4) ; 0x0C04C8 beq 0C04DE */
    if (rd16(m, a4 + 0x006Au) != 0u) {
        /* 0x0C04CA movea.l ([$9c,a4]),a0 : memory indirect - A0 is the long
         * STORED AT the (long A4+0x9C) pointer, i.e. a double load. */
        a0 = rd32(m, rd32(m, a4 + 0x009Cu));

        /* 0x0C04D0 move.w $2(a0),d1 */
        d1 = (d1 & 0xFFFF0000u) | rd16(m, a0 + 2u);
        /* 0x0C04D4 addq.w #1,d1 */
        d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)d1 + 1u);
        /* 0x0C04D6 lsl.w #4,d1 */
        d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)d1 << 4);
        /* 0x0C04D8 subq.w #1,d1 */
        d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)d1 - 1u);
        /* 0x0C04DA neg.w d0 */
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)(0u - (uint16_t)d0);
        /* 0x0C04DC add.w d1,d0 */
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 + (uint16_t)d1);
    }

    /* 0x0C04DE..0x0C04EA store the rectangle, write order as in ROM */
    wr16(m, a4 + 0x008Eu, (uint16_t)d0);
    wr16(m, a4 + 0x0090u, (uint16_t)d2);
    wr16(m, a4 + 0x0092u, (uint16_t)d0);
    wr16(m, a4 + 0x0094u, (uint16_t)d2);

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->a[0] = a0;

    /* 0x0C04EE rts */
    r->a[7] = r->a[7] + 4u;
    return 0;
}
