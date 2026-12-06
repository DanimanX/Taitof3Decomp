/* ROM 0x04B6F8: raster line-scroll setup and 224-line wave table update (state A5+0x1A8). */
#include "bb_auto.h"

/* ROM 0x0EA2BC -> Bb_0EE180: Line-A 0xA038 text RAM address lookup */
static int line_a_a038(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc)
{
    uint32_t frame_a6;
    uint32_t sv_a0 = r->a[0], sv_a6 = r->a[6];

    r->a[7] -= 8u;
    wr16(m, r->a[7] + 0u, (uint16_t)(0x2000u | ((uint16_t)r->d[0] == 0u ? 0x04u : 0u) | (((uint16_t)r->d[0] & 0x8000u) ? 0x08u : 0u)));
    wr32(m, r->a[7] + 2u, ret_pc);
    wr16(m, r->a[7] + 6u, 0x0028u);
    push_long(m, r, sv_a6);
    frame_a6 = r->a[7];
    r->a[6] = frame_a6;
    r->a[7] -= 8u;
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, sv_a0);
    r->d[0] = 0x00000038u;
    push_long(m, r, 0x000EA2DAu);
    if (Bb_0EE180(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, frame_a6 - 8u);
    r->a[0] = sv_a0;
    r->a[6] = rd32(m, frame_a6);
    r->a[7] = frame_a6 + 12u;
    return 0;
}

int Bb_04B6F8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t state = rd16(m, a5 + 0x01A8u);      /* 0x04B6F8 move.w $1a8(a5),d0 */
    uint32_t a4, a0, d6;
    uint16_t phase, d7;

    r->d[0] = set_word(r->d[0], state);
    if (state == 0u) {                         /* 0x04B6FC jmp ([$4b702,pc,d0.w*4]) */
        int16_t flip_idx;
        uint16_t col;

        a4 = a5 + 0x2288u;
        r->a[4] = a4;
        wr16(m, a4 + 0x00u, 0u);
        wr16(m, a4 + 0x02u, 0x0100u);
        wr16(m, a4 + 0x04u, 0xFEE0u);
        wr32(m, a4 + 0x06u, 0xFFE00000u);
        wr32(m, a4 + 0x0Au, 0x0000C000u);
        flip_idx = (int16_t)rd16(m, a5 - 0x8000u);
        col = rd16(m, (uint32_t)(0x000064D4 + (int32_t)flip_idx * 2));
        r->d[0] = set_word(r->d[0], col);
        push_word(m, r, 0x0602u);
        push_word(m, r, col);
        if (line_a_a038(m, r, 0x0004B744u) < 0)
            return -1;
        r->a[7] += 4u;
        wr32(m, a4 + 0x12u, r->d[0]);
        wr16(m, a5 + 0x01A8u, 1u);
    }

    a4 = a5 + 0x2288u;                         /* 0x04B752 lea $2288(a5),a4 */
    r->a[4] = a4;
    phase = (uint16_t)(rd16(m, a4 + 0x00u) + rd16(m, a4 + 0x02u)); /* 0x04B756-0x04B758 */
    wr16(m, a4 + 0x00u, phase);                /* 0x04B75C move.w d0,(a4) */
    a0 = rd32(m, a4 + 0x12u);                  /* 0x04B762 movea.l $12(a4),a0 */
    d6 = rd32(m, a4 + 0x06u);                  /* 0x04B766 move.l $6(a4),d6 */

    for (d7 = 0x00DFu; ; d7--) {               /* 0x04B75E..0x04B78A dbra d7 */
        uint32_t idx = phase >> 8;             /* 0x04B76A-0x04B76C */
        int16_t wave = (int16_t)rd16(m, 0x00005D16u + idx * 2u); /* 0x04B76E */
        uint32_t amp = d6 >> 16;               /* 0x04B776 bfextu d6{0:16},d5 */
        uint32_t prod = (uint32_t)((int32_t)(int16_t)amp * (int32_t)wave); /* 0x04B77A muls.w d5,d1 */
        uint32_t swapped = (prod << 16) | (prod >> 16); /* 0x04B77C swap d1 */
        uint16_t out = (uint16_t)(swapped << 6); /* 0x04B77E asl.w #6,d1 */

        r->d[5] = amp;
        r->d[1] = (swapped & 0xFFFF0000u) | out;
        wr16(m, a0, out);                      /* 0x04B780 move.w d1,(a0)+ */
        a0 += 2u;
        phase = (uint16_t)(phase + rd16(m, a4 + 0x04u)); /* 0x04B782 add.w $4(a4),d0 */
        d6 += rd32(m, a4 + 0x0Au);             /* 0x04B786 add.l $a(a4),d6 */
        if (d7 == 0u)
            break;
    }

    r->d[0] = set_word(r->d[0], phase);
    r->d[6] = d6;
    r->d[7] = set_word(r->d[7], 0xFFFFu);
    r->a[0] = a0;
    r->a[7] += 4u;                             /* 0x04B78E rts */
    return 0;
}
