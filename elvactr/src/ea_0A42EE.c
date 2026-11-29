/* ROM 0x0A42EE: load the word at A5-0x6104, use it as an index (scale 4) into the
 * ROM long table at 0x0A4308, store the selected long at A5-0x60F8, clear the
 * word at A5-0x60FA, and call the worker at 0x0A4C70.
 *
 *   0A42EE  move.w -$6104(a5), d0          ; d0.w = index
 *   0A42F2  move.l $a4308(pc, d0.w), -$60f8(a5)   ; full-format ext word: D0.w,
 *                                                 ; scale 4, disp +0x14 from the
 *                                                 ; extension word at 0A42F4
 *   0A42F8  nop
 *   0A42FA  nop
 *   0A42FC  move.w #$0, -$60fa(a5)
 *   0A4302  bsr.w  $a4c70
 *   0A4306  rts
 *
 * Only D0 (low word) changes here; the callee saves/restores its own registers. */
#include "ea_auto.h"

int Ea_0A42EE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint16_t idx;

    /* 0x0A42EE: move.w -$6104(a5),d0 -- replaces only D0's low word. */
    idx = rd16(m, a5 - 0x6104u);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint32_t)idx;

    /* 0x0A42F2: move.l $a4308(pc,d0.w),-$60f8(a5) -- long words, index sign-extended,
     * scaled by 4, base = extension-word address 0x0A42F4 + 0x14 = 0x0A4308. */
    wr32(m, a5 - 0x60F8u,
         rd32(m, 0x0A4308u + (uint32_t)((int32_t)(int16_t)idx * 4)));

    /* 0x0A42F8 .. 0x0A42FA: nop; nop */

    /* 0x0A42FC: move.w #$0,-$60fa(a5) */
    wr16(m, a5 - 0x60FAu, 0u);

    /* 0x0A4302: bsr.w $a4c70 (return address 0x0A4306). */
    push_long(m, r, 0x0A4306u);
    Ea_0A4C70(m, r);

    /* 0x0A4306: rts -- pops the caller's return address. */
    r->a[7] = sp + 4u;
    return 0;
}
