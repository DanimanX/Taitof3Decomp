/* ROM 0x056A00: from the (D0,D1) stick delta compute the sign/velocity pair
 * for object A4: store +-0x80 into A4+0x130 / A4+0x134 when |delta-A4+0x24|
 * (resp. A4+0x26) is >= 0xC, after clearing both first. */
#include "gl_auto.h"

int Gl_056A00(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint32_t d2, d3;
    uint16_t d0w, d1w, ref;

    /* 0x056A00  clr.l $130(a4) */
    wr32(m, a4 + 0x0130u, 0u);
    /* 0x056A04  clr.l $134(a4) */
    wr32(m, a4 + 0x0134u, 0u);

    /* 0x056A08  move.l #$80,d2 */
    d2 = 0x00000080u;
    /* 0x056A0E  sub.w $24(a4),d0  (word op: high word of D0 untouched) */
    ref = rd16(m, a4 + 0x0024u);
    d0w = (uint16_t)((uint16_t)r->d[0] - ref);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint32_t)d0w;
    /* 0x056A12  bpl.b $56a18 */
    if ((int16_t)d0w < 0) {
        /* 0x056A14  neg.l d2 */
        d2 = (uint32_t)(-(int32_t)d2);
        /* 0x056A16  neg.w d0 */
        d0w = (uint16_t)(0u - d0w);
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint32_t)d0w;
    }
    /* 0x056A18  cmpi.w #$c,d0 ; 0x056A1C bmi.b $56a22 */
    if (!((uint16_t)(d0w - 0x000Cu) & 0x8000u)) {
        /* 0x056A1E  move.l d2,$130(a4) */
        wr32(m, a4 + 0x0130u, d2);
    }

    /* 0x056A22  move.l #$80,d3 */
    d3 = 0x00000080u;
    /* 0x056A28  sub.w $26(a4),d1  (word op: high word of D1 untouched) */
    ref = rd16(m, a4 + 0x0026u);
    d1w = (uint16_t)((uint16_t)r->d[1] - ref);
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint32_t)d1w;
    /* 0x056A2C  bpl.b $56a32 */
    if ((int16_t)d1w < 0) {
        /* 0x056A2E  neg.l d3 */
        d3 = (uint32_t)(-(int32_t)d3);
        /* 0x056A30  neg.w d1 */
        d1w = (uint16_t)(0u - d1w);
        r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint32_t)d1w;
    }
    /* 0x056A32  cmpi.w #$c,d1 ; 0x056A36 bmi.b $56a3c */
    if (!((uint16_t)(d1w - 0x000Cu) & 0x8000u)) {
        /* 0x056A38  move.l d3,$134(a4) */
        wr32(m, a4 + 0x0134u, d3);
    }

    r->d[2] = d2;
    r->d[3] = d3;

    /* 0x056A3C  rts */
    r->a[7] = sp + 4u;
    return 0;
}
