/* ROM 0x003BFA: reset sound DPRAM (0xC00000..0xC007FF) and initialize sound table pointer A5-0x1B5C and flag A5-0x1B58. */
#include "pb_auto.h"

int Pb_003BFA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 60u;
    uint32_t a0 = 0x00C00000u;
    uint16_t d0 = 0x01FFu;
    int i;

    r->a[7] = save_sp;                              /* 0x003BFA movem.l d0-d7/a0-a6, -(a7) */
    for (i = 0; i < 8; i++) {
        wr32(m, save_sp + (uint32_t)(i * 4), r->d[i]);
    }
    for (i = 0; i < 7; i++) {
        wr32(m, save_sp + 32u + (uint32_t)(i * 4), r->a[i]);
    }

    /* 0x003BFE move.w #$0, $c80100.l (hardware sound-reset assert ignored) */

    do {                                            /* 0x003C06..0x003C14 clear 0x200 longs at 0xC00000 */
        wr32(m, a0, 0u);                            /* 0x003C12 move.l d1, (a0)+ */
        a0 += 4u;
    } while (d0-- != 0u);                           /* 0x003C14 dbra d0, $3c12 */

    wr32(m, a5 - 0x1B5Cu, 0x00032046u);             /* 0x003C18 move.l #$32046, -$1b5c(a5) */
    wr8(m, a5 - 0x1B58u, 0u);                       /* 0x003C20 clr.b -$1b58(a5) */

    /* 0x003C24 move.w #$0, $c80000.l (hardware sound-reset release ignored) */

    for (i = 0; i < 8; i++) {                       /* 0x003C2C movem.l (a7)+, d0-d7/a0-a6 */
        r->d[i] = rd32(m, save_sp + (uint32_t)(i * 4));
    }
    for (i = 0; i < 7; i++) {
        r->a[i] = rd32(m, save_sp + 32u + (uint32_t)(i * 4));
    }
    r->a[7] = sp + 4u;                              /* 0x003C30 rts */
    return 0;
}
