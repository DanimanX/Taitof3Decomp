/* ROM 0x04AB24: set up the raster line-scroll slot at A5+0x2288 (phase 0,
 * step 0x100, amplitude 0xFEE0, long step 0xFFE00000, growth 0xC000), resolve
 * its text RAM destination row 0x602 / column from the table at 0x64D4 via
 * Line-A 0xA038 (0x0EA2BC -> Bb_0EE180), set state A5+0x1A8 = 1, then fall
 * through into 0x04AB54: write 0x38 copies of (phase << 6) to the buffer and
 * advance the 32-bit accumulator at A4+0xE by 0x2000. */
#include "bb_auto.h"

/* 0x0EA2BC -> Bb_0EE180: Line-A 0xA038 text RAM address lookup */
static int line_a_a038(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc)
{
    uint32_t frame_a6;
    uint32_t sv_a0 = r->a[0], sv_a6 = r->a[6];

    r->a[7] -= 8u;                             /* 68020 format-0 exception frame */
    wr16(m, r->a[7] + 0u, (uint16_t)(0x2700u | ((uint16_t)r->d[0] == 0u ? 0x04u : 0u) | (((uint16_t)r->d[0] & 0x8000u) ? 0x08u : 0u)));
    wr32(m, r->a[7] + 2u, ret_pc);
    wr16(m, r->a[7] + 6u, 0x0028u);
    push_long(m, r, sv_a6);                    /* 0x0EA2BC link.w a6,#0 */
    frame_a6 = r->a[7];
    r->a[6] = frame_a6;
    r->a[7] -= 8u;                             /* 0x0EA2C0 movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, sv_a0);
    r->d[0] = 0x00000038u;                     /* 0x0EA2C8-0x0EA2D0 opcode & 0x7f */
    push_long(m, r, 0x000EA2DAu);              /* 0x0EA2D4 jsr 0x0EE180 */
    if (Bb_0EE180(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, frame_a6 - 8u);          /* 0x0EA2DC movem.l (a7)+,d0/a0 */
    r->a[0] = sv_a0;
    r->a[6] = rd32(m, frame_a6);               /* 0x0EA2E0 unlk a6 */
    r->a[7] = frame_a6 + 12u;                  /* rte */
    return 0;
}

int Bb_04AB24(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a4 = a5 + 0x2288u;
    uint16_t col, d0, d7;

    r->a[4] = a4;                              /* 0x04AB24 lea $2288(a5),a4 */
    wr32(m, a4 + 0x0Eu, 0u);                   /* 0x04AB28 */
    col = rd16(m, 0x000064D4u + (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x8000u) * 2u); /* 0x04AB30-0x04AB34 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | col;
    push_word(m, r, 0x0602u);                  /* 0x04AB3C */
    push_word(m, r, col);                      /* 0x04AB40 */
    if (line_a_a038(m, r, 0x0004AB46u) < 0)    /* 0x04AB42 dc.w $a038 */
        return -1;
    r->a[7] += 4u;                             /* 0x04AB46 adda.w #$4,a7 */
    wr32(m, a4 + 0x12u, r->d[0]);              /* 0x04AB4A move.l d0,$12(a4) */
    wr16(m, a5 + 0x01A8u, 1u);                 /* 0x04AB4E */

    a4 = a5 + 0x2288u;                         /* 0x04AB54 lea $2288(a5),a4 */
    r->a[4] = a4;
    d0 = (uint16_t)(rd16(m, a4 + 0x0Eu) << 6); /* 0x04AB58-0x04AB5C */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    wr32(m, a4 + 0x0Eu, rd32(m, a4 + 0x0Eu) + 0x2000u); /* 0x04AB5E */
    d7 = 0x37u;                                /* 0x04AB66 move.w #$37,d7 */
    r->a[0] = rd32(m, a4 + 0x12u);             /* 0x04AB6A movea.l $12(a4),a0 */
    for (;;) {
        wr16(m, r->a[0], d0);                  /* 0x04AB6E move.w d0,(a0)+ */
        r->a[0] += 2u;
        if (d7 == 0u)                          /* 0x04AB70 dbra d7 */
            break;
        d7--;
    }
    r->d[7] = (r->d[7] & 0xFFFF0000u) | 0xFFFFu;
    r->a[7] += 4u;                             /* 0x04AB74 rts */
    return 0;
}
