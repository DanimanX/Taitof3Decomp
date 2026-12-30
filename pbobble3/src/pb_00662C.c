/* ROM 0x00662C: copy 32 longs from (A1)+ into palette RAM starting after 0x440F40, skipping 0x40-aligned slots. */
#include "pb_auto.h"

int Pb_00662C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 16u;
    uint32_t a1 = r->a[1];
    uint32_t a2 = 0x00440F40u;                      /* 0x006630 lea.l $440f40.l, a2 */
    uint16_t d0 = 0x001Fu;                          /* 0x006636 move.w #$1f, d0 */

    r->a[7] = save_sp;                              /* 0x00662C movem.l d0-d1/a1-a2, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->a[1]);
    wr32(m, save_sp + 12u, r->a[2]);

    for (;;) {
        do {
            a2 += 4u;                               /* 0x00663A addq.l #$4, a2 */
        } while ((a2 & 0x3Fu) == 0u);               /* 0x00663C..0x006642 move.l a2, d1 ; andi.w #$3f, d1 ; beq.b $663a */
        wr32(m, a2, rd32(m, a1));                   /* 0x006644 move.l (a1)+, (a2) */
        a1 += 4u;
        if (d0-- == 0u) {                           /* 0x006646 dbra d0, $663a */
            break;
        }
    }

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x00664A movem.l (a7)+, d0-d1/a1-a2 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->a[1] = rd32(m, save_sp + 8u);
    r->a[2] = rd32(m, save_sp + 12u);
    r->a[7] = sp + 4u;                              /* 0x00664E rts */
    return 0;
}
