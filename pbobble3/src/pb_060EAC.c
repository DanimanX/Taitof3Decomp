/* ROM 0x060EAC: UNVERIFIED (in unver_ok.tsv; inj.py gives 0 pairs because 0x000D4A is mid-instruction ($8801) of 0x000D48 lea.l $1(a0,a0.l),a0 inside an unrelated input loop): frame wrapper passing stack args to 0x000D4A. */
#include "pb_auto.h"

int Pb_060EAC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6_frame = sp - 4u;
    uint32_t save_sp = a6_frame - 16u;

    wr32(m, a6_frame, r->a[6]);                     /* 0x060EAC link.w a6, #$0 */
    r->a[6] = a6_frame;

    r->a[7] = save_sp;                              /* 0x060EB0 movem.l d1-d2/a0-a1, -(a7) */
    wr32(m, save_sp + 0u, r->d[1]);
    wr32(m, save_sp + 4u, r->d[2]);
    wr32(m, save_sp + 8u, r->a[0]);
    wr32(m, save_sp + 12u, r->a[1]);

    r->a[0] = rd32(m, a6_frame + 8u);               /* 0x060EB4 movea.l $8(a6), a0 */
    r->d[0] = rd32(m, a6_frame + 0x0Cu);            /* 0x060EB8 move.l $c(a6), d0 */
    r->d[1] = rd32(m, a6_frame + 0x10u);            /* 0x060EBC move.l $10(a6), d1 */
    r->d[2] = rd32(m, a6_frame + 0x14u);            /* 0x060EC0 move.l $14(a6), d2 */
    r->a[1] = 0x00060F56u;                          /* 0x060EC4 lea.l $60f56(pc), a1 */

    push_long(m, r, 0x00060ECCu);                   /* 0x060EC8 jsr $d4a.w (0x000D4A is mid-insn $8801 of 0x000D48) */
    r->pc = 0x00000D4Au;
    return 0;

    r->d[0] = r->a[0];                              /* 0x060ECC move.l a0, d0 */
    r->d[1] = rd32(m, save_sp + 0u);                /* 0x060ECE movem.l (a7)+, d1-d2/a0-a1 */
    r->d[2] = rd32(m, save_sp + 4u);
    r->a[0] = rd32(m, save_sp + 8u);
    r->a[1] = rd32(m, save_sp + 12u);
    r->a[6] = rd32(m, a6_frame);                    /* 0x060ED2 unlk a6 */
    r->a[7] = sp + 4u;                              /* 0x060ED4 rts */
    return 0;
}
