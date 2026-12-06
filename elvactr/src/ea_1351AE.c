/* ROM 0x1351AE: compare two 16-bit fields at A5+0x36E0/0x36F0 and A5+0x36E4/0x36F4;
 * if equal, reset state and copy target longs; otherwise add deltas to the longs and tick animation. */
#include "ea_auto.h"

int Ea_1351AE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];

    /* 0x1351AE move.w $36e0(a5), d0
     * 0x1351B2 cmp.w $36f0(a5), d0
     * 0x1351B6 bne.w $1351e0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a5 + 0x36E0);
    if ((uint16_t)r->d[0] != rd16(m, a5 + 0x36F0)) {
        goto skip;
    }

    /* 0x1351BA move.w $36e4(a5), d0
     * 0x1351BE cmp.w $36f4(a5), d0
     * 0x1351C2 bne.w $1351e0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a5 + 0x36E4);
    if ((uint16_t)r->d[0] != rd16(m, a5 + 0x36F4)) {
        goto skip;
    }

    /* 0x1351C6 move.w #$4, $3626(a5)
     * 0x1351CC move.w #$0, $3628(a5)
     * 0x1351D2 move.l $36f0(a5), $36e0(a5)
     * 0x1351D8 move.l $36f4(a5), $36e4(a5)
     * 0x1351DE rts */
    wr16(m, a5 + 0x3626, 4);
    wr16(m, a5 + 0x3628, 0);
    wr32(m, a5 + 0x36E0, rd32(m, a5 + 0x36F0));
    wr32(m, a5 + 0x36E4, rd32(m, a5 + 0x36F4));
    r->a[7] = sp + 4;
    return 0;

skip:
    /* 0x1351E0 move.l $36e8(a5), d0
     * 0x1351E4 move.l $36ec(a5), d1
     * 0x1351E8 add.l d0, $36e0(a5)
     * 0x1351EC add.l d1, $36e4(a5)
     * 0x1351F0 bsr.w $134f66
     * 0x1351F4 rts */
    r->d[0] = rd32(m, a5 + 0x36E8);
    r->d[1] = rd32(m, a5 + 0x36EC);
    wr32(m, a5 + 0x36E0, rd32(m, a5 + 0x36E0) + r->d[0]);
    wr32(m, a5 + 0x36E4, rd32(m, a5 + 0x36E4) + r->d[1]);
    push_long(m, r, 0x1351F4u);
    Ea_134F66(m, r);
    r->a[7] = sp + 4;
    return 0;
}
