/* ROM 0x003078: allocate a palette-fade slot to fade from arg0 to white (ROM 0x32FA) over 2^arg2 steps for arg3 colors at palette index arg1. */
#include "pb_auto.h"

int Pb_003078(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6_frame = sp - 4u;
    uint16_t d0w;

    /* 0x003078 link.w a6, #$0 */
    wr32(m, a6_frame, r->a[6]);
    r->a[6] = a6_frame;

    /* 0x00307C movem.l d1-d2/a0-a1, -(a7) */
    r->a[7] = a6_frame - 16u;
    wr32(m, r->a[7] + 0u, r->d[1]);
    wr32(m, r->a[7] + 4u, r->d[2]);
    wr32(m, r->a[7] + 8u, r->a[0]);
    wr32(m, r->a[7] + 12u, r->a[1]);

    r->a[0] = rd32(m, a6_frame + 8u);             /* 0x003080 movea.l $8(a6), a0 */
    d0w = rd16(m, a6_frame + 12u);                /* 0x003084 move.w $c(a6), d0 */
    r->d[1] = set_word(r->d[1], rd16(m, a6_frame + 14u)); /* 0x003088 move.w $e(a6), d1 */
    r->d[2] = set_word(r->d[2], rd16(m, a6_frame + 16u)); /* 0x00308C move.w $10(a6), d2 */
    r->a[1] = 0x000032FAu;                        /* 0x003090 lea.l $32fa(pc), a1 */
    r->d[0] = set_word(r->d[0], (uint16_t)(d0w << 6)); /* 0x003094 lsl.w #$6, d0 */

    push_long(m, r, 0x00309Au);                   /* 0x003096 jsr $2f00(pc) */
    if (Pb_002F00(m, r) < 0) {
        return -1;
    }

    r->d[0] = r->a[0];                            /* 0x00309A move.l a0, d0 */

    /* 0x00309C movem.l (a7)+, d1-d2/a0-a1 */
    r->d[1] = rd32(m, r->a[7] + 0u);
    r->d[2] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[1] = rd32(m, r->a[7] + 12u);

    r->a[6] = rd32(m, a6_frame);                  /* 0x0030A0 unlk a6 */
    r->a[7] = sp + 4u;                            /* 0x0030A2 rts */
    return 0;
}
