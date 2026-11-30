/* ROM 0x01B3FE: clear 8 KiB of video RAM at 0x612000 (0x800 longs, shared loop
 * at 0x01B420); D0/A0 are saved and restored. */
#include "bb_auto.h"

int Bb_01B3FE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7] - 8u;
    uint32_t a0 = 0x00612000u;                      /* lea $612000.l,a0 */
    int i;

    wr32(m, sp, r->d[0]);                       /* movem.l d0/a0,-(a7) */
    wr32(m, sp + 4u, r->a[0]);
    for (i = 0; i < 0x800; i++) {               /* 0x01B420 move.w #$7ff,d0 ; dbra */
        wr32(m, a0, 0u);                        /* 0x01B424 move.l #0,(a0)+ */
        a0 += 4u;
    }
    r->a[7] += 4u;                              /* 0x01B42E movem.l (a7)+ ; 0x01B432 rts */
    return 0;
}
