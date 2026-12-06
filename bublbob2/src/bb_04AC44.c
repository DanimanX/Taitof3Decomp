/* ROM 0x04AC44: raster fill effect (state 0 init via Line-A 0xA038 / Bb_0EE180,
 * state 1 fills 0x40 words at *(A5+0x229A) and increments A5+0x2296 by 0x2000). */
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

int Bb_04AC44(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t state = rd16(m, a5 + 0x01A8u);      /* 0x04AC44 move.w $1a8(a5),d0 */
    uint32_t a4, a0;
    uint16_t d0, d7;

    r->d[0] = set_word(r->d[0], state);
    if (state == 0u) {                         /* 0x04AC48 jmp ([$4ac4e,pc,d0.w*4]) */
        int16_t flip_idx;
        uint16_t col;

        a4 = a5 + 0x2288u;                     /* 0x04AC56 */
        r->a[4] = a4;
        wr32(m, a4 + 0x0Eu, 0u);               /* 0x04AC5A */
        flip_idx = (int16_t)rd16(m, a5 - 0x8000u); /* 0x04AC62 */
        col = rd16(m, (uint32_t)(0x000064D4 + (int32_t)flip_idx * 2)); /* 0x04AC66 */
        r->d[0] = set_word(r->d[0], col);
        push_word(m, r, 0x0602u);              /* 0x04AC6E */
        push_word(m, r, col);                  /* 0x04AC72 */
        if (line_a_a038(m, r, 0x0004AC78u) < 0) /* 0x04AC74 dc.w $a038 */
            return -1;
        r->a[7] += 4u;                         /* 0x04AC78 adda.w #4,a7 */
        wr32(m, a4 + 0x12u, r->d[0]);          /* 0x04AC7C */
        wr16(m, a5 + 0x01A8u, 1u);             /* 0x04AC80 */
    }

    a4 = a5 + 0x2288u;                         /* 0x04AC86 lea $2288(a5),a4 */
    r->a[4] = a4;
    d0 = (uint16_t)(rd16(m, a4 + 0x0Eu) << 6); /* 0x04AC8A-0x04AC8E */
    r->d[0] = set_word(r->d[0], d0);
    wr32(m, a4 + 0x0Eu, rd32(m, a4 + 0x0Eu) + 0x2000u); /* 0x04AC90 */
    a0 = rd32(m, a4 + 0x12u);                  /* 0x04AC9C movea.l $12(a4),a0 */
    for (d7 = 0x003Fu; ; d7--) {               /* 0x04AC98..0x04ACA2 dbra d7 */
        wr16(m, a0, d0);                       /* 0x04ACA0 move.w d0,(a0)+ */
        a0 += 2u;
        if (d7 == 0u)
            break;
    }
    r->d[7] = set_word(r->d[7], 0xFFFFu);
    r->a[0] = a0;
    r->a[7] += 4u;                             /* 0x04ACA6 rts */
    return 0;
}
