/* ROM 0x066F38: write 0x0201 to 29 stride-0x80 entries starting at 0x61C000. */
#include "pb_auto.h"

int Pb_066F38(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 12u;
    uint32_t a0;
    uint16_t d0w, d1w;

    r->a[7] = save_sp;                              /* 0x066F38 movem.l d0-d1/a0, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->a[0]);

    a0 = 0x0061C000u;                               /* 0x066F3C lea.l $61c000.l, a0 */
    d0w = 0x001Cu;                                  /* 0x066F42 moveq #$1c, d0 */
    d1w = 0x0201u;                                  /* 0x066F44..0x066F4C move.w #1,d1 ; lsl.w #8,d1 ; add.w d1,d1 ; move.b #1,d1 */
    do {
        wr16(m, a0, d1w);                           /* 0x066F50 move.w d1, (a0) */
        a0 += 0x80u;                                /* 0x066F52 lea.l $80(a0), a0 */
    } while (d0w-- != 0u);                          /* 0x066F56 dbra d0, $66f50 */

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x066F5A movem.l (a7)+, d0-d1/a0 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->a[0] = rd32(m, save_sp + 8u);
    r->a[7] = sp + 4u;                              /* 0x066F5E rts */
    return 0;
}
