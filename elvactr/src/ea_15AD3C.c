/* ROM 0x15AD3C: (re)initialise the object at A4 — clear the +0x64 long and the
 * +0xAC direction word, load the +0x1C handler from the state table at
 * 0x15AD6A indexed by (A4+0x5A - 0x141), point +0x20 at the +0x34 scratch
 * block and clear the +0x44 phase word. */
#include "ea_auto.h"

int Ea_15AD3C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0 = r->d[0];
    uint32_t a0;
    uint32_t off;

    wr32(m, a4 + 0x0064u, 0u);                     /* 0x15AD3C move.l #$0,$64(a4) */
    wr16(m, a4 + 0x00ACu, 0u);                     /* 0x15AD44 move.w #$0,$ac(a4) */

    d0 = set_word(d0, rd16(m, a4 + 0x005Au));      /* 0x15AD4A move.w $5a(a4),d0 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 - 0x0141u)); /* 0x15AD4E subi.w #$141 */

    a0 = 0x0015AD6Au;                              /* 0x15AD52 lea.l $15ad6a(pc),a0 */
    off = (uint32_t)(int32_t)(int16_t)(uint16_t)d0 * 4u;
    wr32(m, a4 + 0x001Cu, rd32(m, a0 + off));      /* 0x15AD56 move.l (a0,d0.w*4),$1c(a4) */

    a0 = a4 + 0x0034u;                             /* 0x15AD5C lea.l $34(a4),a0 */
    wr32(m, a4 + 0x0020u, a0);                     /* 0x15AD60 move.l a0,$20(a4) */
    wr16(m, a4 + 0x0044u, 0u);                     /* 0x15AD64 clr.w $44(a4) */

    r->d[0] = d0;
    r->a[0] = a0;
    r->a[7] += 4u;                                 /* 0x15AD68 rts */
    return 0;
}
