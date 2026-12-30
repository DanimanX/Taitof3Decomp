/* ROM 0x0AD802: copy 128-byte table from 0x0AD828 to 0x41F090. */
#include "pb_auto.h"

int Pb_0AD802(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 12u;
    uint32_t a0;
    uint32_t a1;
    uint16_t i;

    r->a[7] = save_sp;                              /* 0x0AD802 movem.l d0/a0-a1, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->a[0]);
    wr32(m, save_sp + 8u, r->a[1]);

    a0 = 0x0041F090u;                               /* 0x0AD806 lea.l $41f090.l, a0 */
    a1 = 0x000AD828u;                               /* 0x0AD80C lea.l $ad828.l, a1 */
    for (i = 0u; i <= 7u; i++) {                    /* 0x0AD812..0x0AD81E move.w #$7, d0 ; 4x move.l (a1)+,(a0)+ ; dbra */
        wr32(m, a0 + 0u, rd32(m, a1 + 0u));
        wr32(m, a0 + 4u, rd32(m, a1 + 4u));
        wr32(m, a0 + 8u, rd32(m, a1 + 8u));
        wr32(m, a0 + 12u, rd32(m, a1 + 12u));
        a0 += 16u;
        a1 += 16u;
    }

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x0AD822 movem.l (a7)+, d0/a0-a1 */
    r->a[0] = rd32(m, save_sp + 4u);
    r->a[1] = rd32(m, save_sp + 8u);
    r->a[7] = sp + 4u;                              /* 0x0AD826 rts */
    return 0;
}
