/* ROM 0x135B46: manage frame counters at A5+0x36D6/0x36D8 and push a script entry to A0 */
#include "ea_auto.h"

int Ea_135B46(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int16_t v16;
    uint32_t v32;

    /* 0x135B46 subq.w #$1, $36d6(a5) */
    v16 = (int16_t)(rd16(m, a5 + 0x36D6u) - 1);
    wr16(m, a5 + 0x36D6u, (uint16_t)v16);

    /* 0x135B4A bgt.w $135b68 */
    if (v16 > 0) goto skip_counter_reset;

    /* 0x135B4E move.w #$4, $36d6(a5) */
    wr16(m, a5 + 0x36D6u, 4);

    /* 0x135B54 addq.w #$1, $36d8(a5) */
    v16 = (int16_t)(rd16(m, a5 + 0x36D8u) + 1);
    wr16(m, a5 + 0x36D8u, (uint16_t)v16);

    /* 0x135B58 cmpi.w #$d, $36d8(a5) */
    /* 0x135B5E bls.w $135b68 */
    if (v16 <= 13) goto skip_counter_reset;

    /* 0x135B62 move.w #$0, $36d8(a5) */
    wr16(m, a5 + 0x36D8u, 0);

skip_counter_reset:
    /* 0x135B68 move.w -$6104(a5), d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)rd16(m, a5 - 0x6104u);

    /* 0x135B6C andi.w #$7, d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (rd16(m, a5 - 0x6104u) & 7);

    /* 0x135B70 tst.w $135bb4(pc, d0.w) */
    v16 = (int16_t)rd16(m, 0x135BB4u + (r->d[0] & 7) * 2);
    if (v16 == 0) goto do_rts;

    /* 0x135B7C move.w $36d8(a5), d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)rd16(m, a5 + 0x36D8u);

    /* 0x135B80 tst.w $1cf0(a5) */
    v16 = (int16_t)rd16(m, a5 + 0x1CF0u);
    if (v16 == 0) goto do_rts;

    /* 0x135B86 movea.l $1d00(a5), a0 */
    r->a[0] = rd32(m, a5 + 0x1D00u);

    /* 0x135B88 clr.w -(a0) */
    r->a[0] -= 2; wr16(m, r->a[0], 0);
    /* 0x135B8A clr.w -(a0) */
    r->a[0] -= 2; wr16(m, r->a[0], 0);
    /* 0x135B8C move.w $135bb4(pc, d0.w), -(a0) */
    v16 = (int16_t)rd16(m, 0x135BB4u + (r->d[0] & 7) * 2);
    r->a[0] -= 2; wr16(m, r->a[0], (uint16_t)v16);
    /* 0x135B94 move.w #$0, -(a0) */
    r->a[0] -= 2; wr16(m, r->a[0], 0);
    /* 0x135B96 move.w #$8, -(a0) */
    r->a[0] -= 2; wr16(m, r->a[0], 8);
    /* 0x135B9E clr.w -(a0) */
    r->a[0] -= 2; wr16(m, r->a[0], 0);
    /* 0x135BA0 clr.w -(a0) */
    r->a[0] -= 2; wr16(m, r->a[0], 0);
    /* 0x135BA2 move.l $135bc4(pc, d1.w), -(a0) */
    v32 = rd32(m, 0x135BC4u + (r->d[1] & 0xFFFFu) * 4);
    r->a[0] -= 4; wr32(m, r->a[0], v32);

    /* 0x135BA4 subq.w #$1, $1cf0(a5) */
    v16 = (int16_t)(rd16(m, a5 + 0x1CF0u) - 1);
    wr16(m, a5 + 0x1CF0u, (uint16_t)v16);

    /* 0x135BA6 move.l a0, $1d00(a5) */
    wr32(m, a5 + 0x1D00u, r->a[0]);

do_rts:
    r->a[7] = r->a[7] + 4;
    return 0;
}
