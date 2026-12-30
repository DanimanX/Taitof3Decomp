/* partial 0x08D282: draw region-2 continue prompt if ROM word 0x1FFFFE == 2, else restore regs and return. */
#include "pb_auto.h"

int Pb_08D282(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 52u;

    r->a[7] = save_sp;                              /* 0x08D282 movem.l d0-d7/a0-a4, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);
    wr32(m, save_sp + 16u, r->d[4]);
    wr32(m, save_sp + 20u, r->d[5]);
    wr32(m, save_sp + 24u, r->d[6]);
    wr32(m, save_sp + 28u, r->d[7]);
    wr32(m, save_sp + 32u, r->a[0]);
    wr32(m, save_sp + 36u, r->a[1]);
    wr32(m, save_sp + 40u, r->a[2]);
    wr32(m, save_sp + 44u, r->a[3]);
    wr32(m, save_sp + 48u, r->a[4]);

    if (rd16(m, 0x001FFFFEu) == 2u) {               /* 0x08D286..0x08D28E cmpi.w #$2, $1ffffe.l ; bne.w $8d2ce */
        /* 0x08D292 (no capture reaches it yet, not counted) */
        return -1;
    }

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x08D2CE movem.l (a7)+, d0-d7/a0-a4 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->d[4] = rd32(m, save_sp + 16u);
    r->d[5] = rd32(m, save_sp + 20u);
    r->d[6] = rd32(m, save_sp + 24u);
    r->d[7] = rd32(m, save_sp + 28u);
    r->a[0] = rd32(m, save_sp + 32u);
    r->a[1] = rd32(m, save_sp + 36u);
    r->a[2] = rd32(m, save_sp + 40u);
    r->a[3] = rd32(m, save_sp + 44u);
    r->a[4] = rd32(m, save_sp + 48u);
    r->a[7] = sp + 4u;                              /* 0x08D2D2 rts */
    return 0;
}
