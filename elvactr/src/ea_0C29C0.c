/* ROM 0x0C29C0: 16-bit predicate over two fields of the A4 block -- returns in
 * the low word of D0 0xFFFF when the word at A4+0x34 (or A4+0x36, chosen by the
 * flag word at A4+0x6A) is negative, else 0.
 *
 *   0C29C0  tst.w   $6a(a4)
 *   0C29C4  sne.b   d0          ; Scc true sets the byte to 0xFF
 *   0C29C6  ext.w   d0          ; 0xFF -> 0xFFFF = -1 index
 *   0C29C8  tst.w   $36(a4,d0.w*2)   ; brief ext word 0x0236: D0.w, scale 2
 *   0C29CC  smi.b   d0          ; 0xFF when N set
 *   0C29CE  ext.w   d0
 *   0C29D0  rts
 *
 * Only the low word of D0 changes; every other register is untouched. */
#include "ea_auto.h"

int Ea_0C29C0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0 = r->d[0];
    int32_t idx;
    uint16_t w;

    /* 0x0C29C0..0x0C29C6: Z clear -> 0xFF -> ext.w -> 0xFFFF (-1) */
    idx = (rd16(m, a4 + 0x006Au) != 0u) ? -1 : 0;
    d0 = (d0 & 0xFFFF0000u) | (uint32_t)(uint16_t)idx;

    /* 0x0C29C8: d16(A4,D0.w*2), d16 = 0x36 */
    w = rd16(m, a4 + 0x0036u + (uint32_t)(idx * 2));

    /* 0x0C29CC..0x0C29CE: smi.b d0 ; ext.w d0 */
    d0 = (d0 & 0xFFFF0000u) | (((w & 0x8000u) != 0u) ? 0xFFFFu : 0u);
    r->d[0] = d0;
    r->sr = (uint16_t)((r->sr & ~0x000Fu) | (((w & 0x8000u) != 0u) ? 0x0008u : 0x0004u));

    r->a[7] = r->a[7] + 4u;                        /* 0x0C29D0 rts */
    return 0;
}
