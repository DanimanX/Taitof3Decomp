/* ROM 0x05C950: initialize slot (D1 & 3) state pointers and copy tilemap base pointers into A0+0x08/A0+0x10. */
#include "kk_auto.h"

int Kk_05C950(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint16_t d1w = (uint16_t)(r->d[1] & 0x0003u);                  /* 0x05C954 andi.w #$3, d1 */
    uint32_t idx = (uint32_t)((int32_t)(int16_t)d1w * 12);         /* 0x05C958..0x05C95A move.w d1, d2 ; muls.w #$c, d2 */
    uint32_t a1 = rd32(m, 0x0005C84Eu + idx);                      /* 0x05C95E movea.l $5c84e(pc, d2.w), a1 */
    uint32_t a2 = rd32(m, 0x0005C852u + idx);                      /* 0x05C964 movea.l $5c852(pc, d2.w), a2 */

    push_long(m, r, r->a[2]);                                      /* 0x05C950 movem.l d2/a1-a2, -(a7) */
    push_long(m, r, r->a[1]);
    push_long(m, r, r->d[2]);

    wr32(m, a1, 0u);                                               /* 0x05C96A move.l #$0, (a1) */
    wr16(m, a2, 0x0060u);                                          /* 0x05C970 move.w #$60, (a2) */
    wr32(m, a0 + 0x08u, rd32(m, 0x0005C856u + idx));               /* 0x05C974 move.l $5c856(pc, d2.w), $8(a0) */
    wr32(m, a0 + 0x10u, rd32(m, 0x0005C856u + idx));               /* 0x05C97C move.l $5c856(pc, d2.w), $10(a0) */

    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = rd32(m, r->a[7] + 0u);                               /* 0x05C984 movem.l (a7)+, d2/a1-a2 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[2] = rd32(m, r->a[7] + 8u);
    r->a[7] += 16u;                                                /* pop d2/a1-a2 (12) + rts (4) ; 0x05C988 rts */
    return 0;
}
