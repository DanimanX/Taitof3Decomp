/* ROM 0x057BD0: turn bits 9..8 of the word at A4+0x66 into a small signed
 * "step" (0/2/4/6 + 6), keep it in D1 and store -3*it as a word at A4+0x148.
 *
 *   057BD0  move.w   $66(a4),d0      ; low word only, D0's high word untouched
 *   057BD4  asr.w    #$8,d0          ; arithmetic, bits 15..8 -> 7..0
 *   057BD6  andi.w   #$6,d0          ; keep bits 1..0 of that (= bits 9..8)
 *   057BDA  addq.w   #$6,d0          ; v = (bits9..8 & 6) + 6   -> 6..12
 *   057BDC  move.w   d0,d1           ; D1 = v (high word preserved)
 *   057BDE  add.w    d0,d0           ; D0 = 2*v
 *   057BE0  add.w    d1,d0           ; D0 = 3*v
 *   057BE2  neg.w    d0              ; D0 = -3*v
 *   057BE4  move.w   d0,$148(a4)
 *   057BE8  rts
 *
 * Only the low words of D0/D1 change (every .w data-register op leaves the
 * high word alone) and only the word at A4+0x148 is written. */
#include "gl_auto.h"

int Gl_057BD0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w, v, t;

    /* 0x057BD0  move.w $66(a4),d0 */
    w = rd16(m, a4 + 0x0066u);

    /* 0x057BD4  asr.w #$8,d0  (arithmetic: sign of the loaded word) */
    v = (uint16_t)(((int16_t)w) >> 8);

    /* 0x057BD6  andi.w #$6,d0 */
    v = (uint16_t)(v & 0x0006u);

    /* 0x057BDA  addq.w #$6,d0 */
    v = (uint16_t)(v + 6u);

    /* 0x057BDC  move.w d0,d1 : low word := v, high word of D1 preserved */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint32_t)v;

    /* 0x057BDE  add.w d0,d0 ; 0x057BE0 add.w d1,d0  -> 3*v in the low word */
    t = (uint16_t)((uint32_t)v * 3u);

    /* 0x057BE2  neg.w d0 */
    t = (uint16_t)(0u - (uint32_t)t);

    /* 0x057BE4  move.w d0,$148(a4) */
    wr16(m, a4 + 0x0148u, t);

    /* D0 now holds -3*v in its low word, high word untouched */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint32_t)t;

    /* 0x057BE8  rts */
    r->a[7] = r->a[7] + 4u;
    return 0;
}
