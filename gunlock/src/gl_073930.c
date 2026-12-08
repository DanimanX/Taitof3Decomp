/* ROM 0x073930: find the first free slot (word == 0) in the 8-entry, 0x20-byte
 * table at A4+0x1A0, stamp it with D0's low word and the handler pointer taken
 * from the PC-relative long table at 0x07394C indexed by D0*4. */
#include "gl_auto.h"

int Gl_073930(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a3 = r->a[4] + 0x01A0u;   /* 0x073930 lea.l $1a0(a4),a3 */
    int32_t  d7 = 7;                   /* 0x073934 moveq #$7,d7 */

    for (;;) {
        uint16_t w;

        w = rd16(m, a3);               /* 0x073936 tst.w (a3) */
        if (w == 0u) {
            uint32_t idx;
            wr16(m, a3, (uint16_t)r->d[0]);              /* 0x07393A move.w d0,(a3) */
            idx = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0];
            /* 0x07393C move.l $7394c(pc,d0.w),$4(a3):
             * PC = extension word (0x07393E) + disp (0x0E) = 0x07394C, index *4 */
            wr32(m, a3 + 4u, rd32(m, 0x07394Cu + idx * 4u));
            r->d[7] = (uint32_t)d7;                      /* 0x073944 rts */
            r->a[3] = a3;
            r->a[7] = sp + 4u;
            return 0;
        }

        a3 += 0x20u;                                    /* 0x073946 lea.l $20(a3),a3 */
        d7 -= 1;                                        /* 0x07394A dbra d7,$73936 */
        if (d7 == -1) break;                            /* 0x07394E rts (table full) */
    }

    r->d[7] = 0xFFFFFFFFu;
    r->a[3] = a3;
    r->a[7] = sp + 4u;
    return 0;
}
