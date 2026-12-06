/* ROM 0x04B70A: initialise the 224-line raster slot at A5+0x2288 (phase 0,
 * step 0x100, amplitude 0xFEE0, long step 0xFFE00000, growth 0xC000) and pass
 * the flip index to the shared setup at 0x04B732.
 *
 * Stack fix: 0x04B732 is a fallthrough continuation, not a jsr callee (the ROM
 * runs 0x04B70A .. 0x04B78E in one frame), so its body is inlined here and its
 * Line-A 0xA038 frame stores the SR the ROM runs the trap with: supervisor,
 * IPL 7 and the CCR of the last flag-setting move.w (bb_04B732.c's standalone
 * model hard-codes 0x2000, which is only right when it is entered directly). */
#include "bb_auto.h"

/* ROM 0x0EA2BC: Line-A 0xA038 dispatcher (0x0EE180): build the 68020
 * format-0 frame under the caller's arguments, link a6, save d0/a0, call the
 * service and return through the rte. */
static int line_a_a038(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc, uint16_t sr)
{
    uint32_t frame_a6;
    uint32_t sv_a0 = r->a[0], sv_a6 = r->a[6];

    r->a[7] -= 8u;                             /* 68020 format-0 exception frame */
    wr16(m, r->a[7] + 0u, sr);
    wr32(m, r->a[7] + 2u, ret_pc);
    wr16(m, r->a[7] + 6u, 0x0028u);
    push_long(m, r, sv_a6);                    /* 0x0EA2BC link.w a6,#0 */
    frame_a6 = r->a[7];
    r->a[6] = frame_a6;
    r->a[7] -= 8u;                             /* 0x0EA2C0 movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, sv_a0);
    r->d[0] = 0x00000038u;                     /* 0x0EA2C8-0x0EA2D0 */
    push_long(m, r, 0x000EA2DAu);              /* 0x0EA2D4 jsr 0x0EE180 */
    if (Bb_0EE180(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, frame_a6 - 8u);          /* 0x0EA2DC movem.l (a7)+,d0/a0 */
    r->a[0] = sv_a0;
    r->a[6] = rd32(m, frame_a6);               /* 0x0EA2E0 unlk a6 */
    r->a[7] = frame_a6 + 12u;                  /* rte */
    return 0;
}

int Bb_04B70A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a4 = a5 + 0x2288u;

    r->a[4] = a4;                              /* 0x04B70A lea $2288(a5),a4 */
    wr16(m, a4 + 0x00u, 0u);                   /* 0x04B70E */
    wr16(m, a4 + 0x02u, 0x0100u);              /* 0x04B712 */
    wr16(m, a4 + 0x04u, 0xFEE0u);              /* 0x04B718 */
    wr32(m, a4 + 0x06u, 0xFFE00000u);          /* 0x04B71E */
    wr32(m, a4 + 0x0Au, 0x0000C000u);          /* 0x04B726 */
    r->d[0] = set_word(r->d[0], rd16(m, a5 - 0x8000u)); /* 0x04B72E */

    /* 0x04B732 falls through from 0x04B70A (no jsr): same frame, same SP. */
    {
        int16_t flip_idx = (int16_t)(uint16_t)r->d[0];
        uint16_t col = rd16(m, (uint32_t)(0x000064D4 + (int32_t)flip_idx * 2)); /* 0x04B732 */

        r->d[0] = set_word(r->d[0], col);
        push_word(m, r, 0x0602u);              /* 0x04B73A move.w #$602,-(a7) */
        push_word(m, r, col);                  /* 0x04B73E move.w d0,-(a7) */
        /* SR at the 0x04B740 trap: supervisor + IPL 7 + the CCR of the last
         * flag-setting instruction (the move.w d0: Z when the column is 0,
         * N when bit 15 is set). */
        if (line_a_a038(m, r, 0x0004B744u,
                        (uint16_t)(0x2700u | (col == 0u ? 0x04u : 0u) |
                                   ((col & 0x8000u) ? 0x08u : 0u))) < 0)
            return -1;
        r->a[7] += 4u;                         /* 0x04B744 adda.w #4,a7 */
    }
    wr32(m, r->a[4] + 0x12u, r->d[0]);         /* 0x04B748 move.l d0,$12(a4) */
    wr16(m, a5 + 0x01A8u, 1u);                 /* 0x04B74C move.w #1,$1a8(a5) */

    a4 = a5 + 0x2288u;                         /* 0x04B752 lea $2288(a5),a4 */
    r->a[4] = a4;
    {
        uint16_t d0 = (uint16_t)(rd16(m, a4) + rd16(m, a4 + 2u)); /* 0x04B756-0x04B758 */
        uint16_t d7 = 0x00DFu;                 /* 0x04B75E move.w #$df,d7 */
        uint32_t a0 = rd32(m, a4 + 0x12u);     /* 0x04B762 movea.l $12(a4),a0 */
        uint32_t d6 = rd32(m, a4 + 0x06u);     /* 0x04B766 move.l $6(a4),d6 */

        wr16(m, a4, d0);                       /* 0x04B75C move.w d0,(a4) */
        for (;;) {
            uint32_t idx = (uint16_t)(d0 >> 8); /* 0x04B76A-0x04B76C */
            int16_t wave = (int16_t)rd16(m, 0x00005D16u + idx * 2u); /* 0x04B76E */
            uint32_t amp = d6 >> 16;           /* 0x04B776 bfextu d6{0:16},d5 */
            uint32_t prod = (uint32_t)((int32_t)(int16_t)amp * (int32_t)wave); /* 0x04B77A muls.w */
            uint32_t swapped = (prod << 16) | (prod >> 16); /* 0x04B77C swap */
            uint16_t out = (uint16_t)(swapped << 6); /* 0x04B77E asl.w #6,d1 */

            r->d[5] = amp;
            r->d[1] = (swapped & 0xFFFF0000u) | out;
            wr16(m, a0, out);                  /* 0x04B780 move.w d1,(a0)+ */
            a0 += 2u;
            d0 = (uint16_t)(d0 + rd16(m, a4 + 4u)); /* 0x04B782 add.w $4(a4),d0 */
            d6 += rd32(m, a4 + 0x0Au);         /* 0x04B786 add.l $a(a4),d6 */
            if (d7 == 0u)                      /* 0x04B78A dbra d7 */
                break;
            d7--;
        }
        r->d[0] = set_word(r->d[0], d0);
        r->d[6] = d6;
        r->d[7] = set_word(r->d[7], 0xFFFFu);
        r->a[0] = a0;
    }
    r->a[7] += 4u;                             /* 0x04B78E rts */
    return 0;
}
