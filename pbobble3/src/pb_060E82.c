/* ROM 0x060E82: UNVERIFIED (in unver_ok.tsv, inj.py gives 0 pairs; calls mid-instruction 0x000D4A inside 0x000D48 lea.l): unpack stack args into A1/D0/D1/D2, load 0x060F56 into A0, call 0x000D4A, and return A0 in D0. */
#include "pb_auto.h"

int Pb_060E82(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6_frame = sp - 4u;
    uint32_t save_sp = a6_frame - 16u;

    wr32(m, a6_frame, r->a[6]);                     /* 0x060E82 link.w a6, #$0 */
    r->a[6] = a6_frame;

    r->a[7] = save_sp;                              /* 0x060E86 movem.l d1-d2/a0-a1, -(a7) */
    wr32(m, save_sp + 0u, r->d[1]);
    wr32(m, save_sp + 4u, r->d[2]);
    wr32(m, save_sp + 8u, r->a[0]);
    wr32(m, save_sp + 12u, r->a[1]);

    r->a[1] = rd32(m, a6_frame + 0x08u);            /* 0x060E8A movea.l $8(a6), a1 */
    r->d[0] = rd32(m, a6_frame + 0x0Cu);            /* 0x060E8E move.l $c(a6), d0 */
    r->d[1] = rd32(m, a6_frame + 0x10u);            /* 0x060E92 move.l $10(a6), d1 */
    r->d[2] = rd32(m, a6_frame + 0x14u);            /* 0x060E96 move.l $14(a6), d2 */
    r->a[0] = 0x00060F56u;                          /* 0x060E9A lea.l $60f56(pc), a0 */

    push_long(m, r, 0x00060EA2u);                   /* 0x060E9E jsr $d4a.w (0x000D4A is mid-instruction of 0x000D48) */
    r->pc = 0x00000D4Au;
    return 0;

    r->d[0] = r->a[0];                              /* 0x060EA2 move.l a0, d0 */
    r->d[1] = rd32(m, save_sp + 0u);                /* 0x060EA4 movem.l (a7)+, d1-d2/a0-a1 */
    r->d[2] = rd32(m, save_sp + 4u);
    r->a[0] = rd32(m, save_sp + 8u);
    r->a[1] = rd32(m, save_sp + 12u);
    r->a[6] = rd32(m, a6_frame);                    /* 0x060EA8 unlk a6 */
    r->a[7] = sp + 4u;                              /* 0x060EAA rts */
    return 0;
}
