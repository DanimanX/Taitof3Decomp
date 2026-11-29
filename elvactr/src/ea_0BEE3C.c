/* ROM 0x0BEE3C: clamp an object's 12-bit angle field to a per-type limit.
 * D0 = the long at A4+0x52 swapped and rotated left 4 (the angle in the high
 * bits); D1 = the word at A4+0x4E picks a bounds entry in the ROM table.
 * cmp2.w checks D0.w against [lo,hi] = the two words at the entry; inside the
 * bounds the rotated value is returned untouched, otherwise it is clamped to
 * hi when it is above it, or to 0 when it is below lo.
 *
 *   0BEE3C  move.l $52(a4),d0
 *   0BEE40  move.w $4e(a4),d1
 *   0BEE44  swap d0 ; 0BEE46 rol.l #4,d0
 *   0BEE48  cmp2.w (0xBEE30,D1.w*4),d0   ; full-format ext 0x14E4
 *   0BEE4E  bcc.b 0BEE5E                  ; in bounds: return as is
 *   0BEE50  cmp.w  (0xBEE32,D1.w*4),d0    ; brief ext: base = ext word + 2
 *   0BEE54  bgt.b 0BEE5A
 *   0BEE56  moveq #0,d0 ; 0BEE58 bra 0BEE5E
 *   0BEE5A  move.w (0xBEE32,D1.w*4),d0
 *   0BEE5E  rts
 *
 * The cmp2 bounds are the words at 0xBEE30+4*D1 (0x0000) and +2 (the limit);
 * the cmp/move.w operand is the limit word, i.e. the same 0xBEE32+4*D1. The
 * table is {0x38,0x28,0x30} at 0xBEE32, stride 4. */
#include "ea_auto.h"

int Ea_0BEE3C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0, d1;
    uint32_t t;
    int16_t lo, hi, v;

    d0 = rd32(m, a4 + 0x0052u);                    /* 0x0BEE3C */
    d1 = rd16(m, a4 + 0x004Eu);                    /* 0x0BEE40 move.w (zero-extends) */

    d0 = (d0 << 16) | (d0 >> 16);                  /* 0x0BEE44 swap d0 */
    d0 = (d0 << 4) | (d0 >> 28);                   /* 0x0BEE46 rol.l #4 */

    /* 0x0BEE48 cmp2.w: bounds [lo,hi] at 0xBEE30 + D1.w*4 (sign-extended index) */
    t = 0x000BEE30u + (uint32_t)((int32_t)(int16_t)d1 * 4);
    lo = (int16_t)rd16(m, t);
    hi = (int16_t)rd16(m, t + 2u);
    v = (int16_t)(uint16_t)d0;

    if (!(lo <= v && v <= hi)) {                   /* cmp2 sets C when out of bounds */
        if (v > hi)                                /* 0x0BEE50 cmp.w / 0x0BEE54 bgt */
            d0 = (uint16_t)hi;                     /* 0x0BEE5A move.w (zero-extends) */
        else
            d0 = 0u;                               /* 0x0BEE56 moveq #0 */
    }

    r->d[0] = d0;
    r->d[1] = d1;                                  /* left in D1 by 0x0BEE40 */
    r->a[7] += 4u;                                 /* 0x0BEE5E rts */
    return 0;
}
