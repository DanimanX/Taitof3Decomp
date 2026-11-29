/* ROM 0x0A4AD4: once per 0x4B0 ticks, nudge the scrolling accumulator long at
 * A5-0x610E by 0x2000 while its high word scaled by 8 stays inside the signed
 * bounds pair picked by the mode byte A5-0x7F30 (4 pointers at 0x0A4B12 ->
 * {1,0xA0} {0x20,0xC0} {0x40,0xE0} {0x60,0x100}); when it leaves them the high
 * word is reset to upper>>3. */
#include "ea_auto.h"

/* cmp2.w (a0),Dn: carry set when Dn is outside the signed {lo,hi} pair. */
static int outside_bounds(const f3mem_t *m, uint32_t a0, uint16_t v)
{
    int16_t lo = (int16_t)rd16(m, a0), hi = (int16_t)rd16(m, a0 + 2u);

    return (int16_t)v < lo || (int16_t)v > hi;
}

int Ea_0A4AD4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0], d1 = r->d[1];
    uint32_t a0 = r->a[0];
    uint32_t sp = r->a[7];

    /* 0x0A4AD4 subq.w #1,-$60f4(a5) ; bgt 0x0A4B10 */
    {
        uint16_t t = (uint16_t)(rd16(m, a5 - 0x60F4u) - 1u);

        wr16(m, a5 - 0x60F4u, t);
        if ((int16_t)t > 0) {
            r->a[7] = sp + 4u;                         /* 0x0A4B10 rts */
            return 0;
        }
    }

    wr16(m, a5 - 0x60F4u, 0x04B0u);                    /* 0x0A4ADA move.w #$4b0 */

    d0 = (d0 & 0xFFFF0000u) | rd16(m, a5 - 0x610Eu);   /* 0x0A4AE0 move.w -$610e(a5),d0 */
    d0 = (d0 & 0xFFFF0000u) | ((d0 << 3) & 0xFFFFu);   /* 0x0A4AE4 lsl.w #3,d0 */
    d1 = (d1 & 0xFFFFFF00u) | rd8(m, a5 - 0x7F30u);    /* 0x0A4AE6 move.b -$7f30(a5),d1 */
    d1 = (d1 & 0xFFFF0000u) | ((d1 & 0xFFFFu) |
         (((d1 & 0x80u) ? 0xFF00u : 0u)));             /* 0x0A4AEA ext.w d1 */
    /* 0x0A4AEC movea.l $a4b12(pc,d1.w),a0: word index, scale 4 */
    a0 = rd32(m, 0x0A4B12u + (uint32_t)((int32_t)(int16_t)(uint16_t)d1 * 4)); /* 0x0A4AF0/2 nop */

    /* 0x0A4AF4 cmp2.w (a0),d0 ; 0x0A4AF8 bcc 0x0A4B08 */
    if (outside_bounds(m, a0, (uint16_t)d0)) {
        d0 = (d0 & 0xFFFF0000u) | rd16(m, a0 + 2u);    /* 0x0A4AFC move.w $2(a0),d0 */
        d0 = (d0 & 0xFFFF0000u) | ((d0 >> 3) & 0xFFFFu); /* 0x0A4B00 lsr.w #3,d0 */
        wr16(m, a5 - 0x610Eu, (uint16_t)d0);           /* 0x0A4B02 move.w d0,-$610e(a5) */
    } else {
        /* 0x0A4B08 addi.l #$2000,-$610e(a5) */
        wr32(m, a5 - 0x610Eu, rd32(m, a5 - 0x610Eu) + 0x2000u);
    }

    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;
    r->a[7] = sp + 4u;                                 /* 0x0A4B10 rts */
    return 0;
}
