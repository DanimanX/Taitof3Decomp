/* ROM 0x04A916: raster wave + scroll step effect (state 0 init via Line-A
 * 0xA038 / Bb_0EE180, state 1 updates A5-0x7D7C and writes 0x80 wave words). */
#include "bb_auto.h"

static int line_a_a038(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc)
{
    uint32_t frame_a6;
    uint32_t sv_a0 = r->a[0], sv_a6 = r->a[6];

    r->a[7] -= 8u;
    wr16(m, r->a[7] + 0u, (uint16_t)(0x2700u | ((uint16_t)r->d[0] == 0u ? 0x04u : 0u) | (((uint16_t)r->d[0] & 0x8000u) ? 0x08u : 0u)));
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

int Bb_04A916(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t state = rd16(m, a5 + 0x01A8u);      /* 0x04A916 move.w $1a8(a5),d0 */
    uint32_t a4, a0, d6;
    uint16_t phase, d7;

    r->d[0] = set_word(r->d[0], state);
    if (state == 0u) {                         /* 0x04A91A jmp ([$4a920,pc,d0.w*4]) */
        int16_t flip_idx;
        uint16_t col;

        a4 = a5 + 0x2288u;                     /* 0x04A928 */
        r->a[4] = a4;
        wr16(m, a4 + 0x00u, 0u);               /* 0x04A92C */
        wr16(m, a4 + 0x02u, 0x0100u);          /* 0x04A930 */
        wr16(m, a4 + 0x04u, 0xFEE0u);          /* 0x04A936 */
        wr32(m, a4 + 0x06u, 0xFFE00000u);      /* 0x04A93C */
        wr32(m, a4 + 0x0Au, 0x0000C000u);      /* 0x04A944 */
        wr32(m, a4 + 0x0Eu, 0x00008000u);      /* 0x04A94C */
        flip_idx = (int16_t)rd16(m, a5 - 0x8000u); /* 0x04A954 */
        col = rd16(m, (uint32_t)(0x000064D4 + (int32_t)flip_idx * 2)); /* 0x04A958 */
        r->d[0] = set_word(r->d[0], col);
        push_word(m, r, 0x0602u);              /* 0x04A960 */
        push_word(m, r, col);                  /* 0x04A964 */
        if (line_a_a038(m, r, 0x0004A96Au) < 0) /* 0x04A966 dc.w $a038 */
            return -1;
        r->a[7] += 4u;                         /* 0x04A96A adda.w #4,a7 */
        r->d[0] += 0x0160u;                    /* 0x04A96E addi.l #$160,d0 */
        wr32(m, a4 + 0x12u, r->d[0]);          /* 0x04A974 */
        wr16(m, a5 + 0x01A8u, 1u);             /* 0x04A978 */
    }

    a4 = a5 + 0x2288u;                         /* 0x04A97E lea $2288(a5),a4 */
    r->a[4] = a4;
    r->d[0] = rd32(m, a4 + 0x0Eu);             /* 0x04A982 move.l $e(a4),d0 */
    wr32(m, a5 - 0x7D7Cu, rd32(m, a5 - 0x7D7Cu) + r->d[0]); /* 0x04A986 add.l d0,-$7d7c(a5) */
    phase = (uint16_t)(rd16(m, a4) + rd16(m, a4 + 2u)); /* 0x04A98A-0x04A98C */
    wr16(m, a4, phase);                        /* 0x04A990 */
    a0 = rd32(m, a4 + 0x12u);                  /* 0x04A996 */
    d6 = rd32(m, a4 + 0x06u);                  /* 0x04A99A */

    for (d7 = 0x007Fu; ; d7--) {               /* 0x04A992..0x04A9BE dbra d7 */
        uint32_t idx = phase >> 8;             /* 0x04A99E-0x04A9A0 */
        int16_t wave = (int16_t)rd16(m, 0x00005D16u + idx * 2u); /* 0x04A9A2 */
        uint32_t amp = d6 >> 16;               /* 0x04A9AA bfextu d6{0:16},d5 */
        uint32_t prod = (uint32_t)((int32_t)(int16_t)amp * (int32_t)wave); /* 0x04A9AE */
        uint32_t swapped = (prod << 16) | (prod >> 16); /* 0x04A9B0 */
        uint16_t out = (uint16_t)(swapped << 6); /* 0x04A9B2 */

        r->d[5] = amp;
        r->d[1] = (swapped & 0xFFFF0000u) | out;
        a0 -= 2u;                              /* 0x04A9B4 move.w d1,-(a0) */
        wr16(m, a0, out);
        phase = (uint16_t)(phase + rd16(m, a4 + 4u)); /* 0x04A9B6 */
        d6 += rd32(m, a4 + 0x0Au);             /* 0x04A9BA */
        if (d7 == 0u)
            break;
    }

    r->d[0] = set_word(r->d[0], phase);
    r->d[6] = d6;
    r->d[7] = set_word(r->d[7], 0xFFFFu);
    r->a[0] = a0;
    r->a[7] += 4u;                             /* 0x04A9C2 rts */
    return 0;
}
