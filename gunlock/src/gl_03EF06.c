/* ROM 0x03EF06: subtract the 1/64 truncation of the two fixed-point deltas at
 * $18(A4)/$1C(A4) from themselves, then add the corrected deltas into the
 * accumulators at $8(A4)/$C(A4) (A4 = per-object/layer state block).
 *
 *   03EF06  move.l   $18(a4),d0 ; asr.l #6,d0 ; sub.l d0,$18(a4)
 *   03EF10  move.l   $1c(a4),d0 ; asr.l #6,d0 ; sub.l d0,$1c(a4)
 *   03EF1A  move.l   $18(a4),d0 ; add.l d0,$8(a4)
 *   03EF22  move.l   $1c(a4),d1 ; add.l d1,$c(a4)
 *   03EF2A  rts
 *
 * Only D0/D1 change; the four long fields at A4+0x08/0x0C/0x18/0x1C are updated. */
#include "gl_auto.h"

int Gl_03EF06(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint32_t x, y, s;

    /* 0x03EF06 move.l $18(a4),d0 */
    x = rd32(m, a4 + 0x18u);
    r->d[0] = x;
    /* 0x03EF0A asr.l #$6,d0  (arithmetic, signed) */
    s = (uint32_t)(((int32_t)x) >> 6);
    r->d[0] = s;
    /* 0x03EF0C sub.l d0,$18(a4) */
    wr32(m, a4 + 0x18u, x - s);

    /* 0x03EF10 move.l $1c(a4),d0 */
    y = rd32(m, a4 + 0x1Cu);
    r->d[0] = y;
    /* 0x03EF14 asr.l #$6,d0 */
    s = (uint32_t)(((int32_t)y) >> 6);
    r->d[0] = s;
    /* 0x03EF16 sub.l d0,$1c(a4) */
    wr32(m, a4 + 0x1Cu, y - s);

    /* 0x03EF1A move.l $18(a4),d0 */
    x = rd32(m, a4 + 0x18u);
    r->d[0] = x;
    /* 0x03EF1E add.l d0,$8(a4) */
    wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + x);

    /* 0x03EF22 move.l $1c(a4),d1 */
    y = rd32(m, a4 + 0x1Cu);
    r->d[1] = y;
    /* 0x03EF26 add.l d1,$c(a4) */
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + y);

    /* 0x03EF2A rts: pop the caller's return address */
    r->a[7] = sp + 4u;
    return 0;
}
