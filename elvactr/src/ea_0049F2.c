/* ROM 0x0049F2: sector test for the actor at A4.  D0.w = 0xFFFF when its Y
 * (A4+0x4A, relative to A5+0x1BC6) is outside the bounds {0x0008,0x011F} at
 * 0x4A36; otherwise D0.w = 1 when its X (A4+0x46 + A4+0x52, relative to
 * A5+0x1BC4) is outside [0xFFF8,0x0147], or 0 with bit 1 of A4+0x5E set when
 * it is inside.  D1.w keeps the X offset from the bound that decided it.
 *
 *   0049F2  D0.w = A4+0x4A - A5+0x1BC6 ; cmp2.w {0x0008,0x011F} ; bcc ok
 *   004A02  D0.w = 0xFFFF ; rts
 *   004A08  D0.w = A4+0x46 + A4+0x52 - A5+0x1BC4 ; D1 = D0 - 0x0147
 *   004A1A  bgt -> D0.w = 1 ; rts
 *   004A1C  D1 = D0 - 0xFFF8 ; bge -> clear ; neg.w D1 ; D0.w = 1 ; rts
 *   004A2C  bfset A4+0x5E{1:1} ; D0.w = 0 ; rts */
#include "ea_auto.h"

/* CMP2.w: BCC means "inside" the SIGNED inclusive bounds {lo.w,hi.w}. */
static int cmp2_inside(uint16_t v, uint16_t lo, uint16_t hi)
{
    return !((int16_t)v < (int16_t)lo || (int16_t)v > (int16_t)hi);
}

int Ea_0049F2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t d0 = r->d[0], d1 = r->d[1];
    uint16_t v;

    v = (uint16_t)(rd16(m, a4 + 0x4Au) - rd16(m, a5 + 0x1BC6u)); /* 0x0049F2 */
    if (!cmp2_inside(v, rd16(m, 0x00004A36u),               /* 0x0049FA cmp2.w ; bcc */
                     rd16(m, 0x00004A38u))) {
        r->d[0] = (d0 & 0xFFFF0000u) | 0xFFFFu;             /* 0x004A02 */
        r->a[7] = r->a[7] + 4u;                             /* 0x004A06 rts */
        return 0;
    }

    v = (uint16_t)(rd16(m, a4 + 0x46u) + rd16(m, a4 + 0x52u) -
                   rd16(m, a5 + 0x1BC4u));                   /* 0x004A08..0x004A10 */
    d1 = (d1 & 0xFFFF0000u) | (uint16_t)(v - 0x0147u);       /* 0x004A14/0x004A16 */
    if ((int16_t)(uint16_t)d1 > 0) {                         /* 0x004A1A bgt */
        r->d[1] = d1;
        r->d[0] = (d0 & 0xFFFF0000u) | 1u;                   /* 0x004A26 */
        r->a[7] = r->a[7] + 4u;                              /* 0x004A2A rts */
        return 0;
    }
    d1 = (d1 & 0xFFFF0000u) | (uint16_t)(v - 0xFFF8u);       /* 0x004A1C/0x004A1E */
    if ((int16_t)(uint16_t)d1 < 0) {                         /* 0x004A22 bge 0x4a2c */
        d1 = (d1 & 0xFFFF0000u) | (uint16_t)(-(int16_t)(uint16_t)d1); /* 0x004A24 */
        r->d[1] = d1;
        r->d[0] = (d0 & 0xFFFF0000u) | 1u;                   /* 0x004A26 */
        r->a[7] = r->a[7] + 4u;                              /* 0x004A2A rts */
        return 0;
    }
    r->d[1] = d1;
    wr8(m, a4 + 0x5Eu, (uint8_t)(rd8(m, a4 + 0x5Eu) | 0x40u)); /* 0x004A2C bfset {1:1} */
    r->d[0] = (d0 & 0xFFFF0000u) | 0u;                       /* 0x004A32 clr.w d0 */
    r->a[7] = r->a[7] + 4u;                                  /* 0x004A34 rts */
    return 0;
}
