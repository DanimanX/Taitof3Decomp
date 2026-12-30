/* ROM 0x09A83E: look up character sprite/script pointer from ROM 0x09A968 for player D0.w (0 or 1). */
#include "pb_auto.h"

int Pb_09A83E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 4u;
    uint32_t ptr;
    uint16_t idx;

    r->a[7] = save_sp;                          /* 0x09A83E movem.l a0, -(a7) */
    wr32(m, save_sp, r->a[0]);

    /* 0x09A842..0x09A848 lea.l $9a8e8.l, a0 ; movea.l (a0, d0.w * 4), a0 */
    ptr = rd32(m, 0x0009A8E8u + (uint32_t)((int32_t)(int16_t)r->d[0] * 4));
    idx = (uint16_t)rd8(m, ptr);                /* 0x09A84C..0x09A84E move.b (a0), d0 ; andi.w #$ff, d0 */
    /* 0x09A852..0x09A858 lea.l $9a968.l, a0 ; move.l (a0, d0.w * 4), d0 */
    r->d[0] = rd32(m, 0x0009A968u + (uint32_t)idx * 4u);

    r->a[0] = rd32(m, save_sp);                 /* 0x09A85C movem.l (a7)+, a0 */
    r->a[7] = sp + 4u;                          /* 0x09A860 rts */
    return 0;
}
