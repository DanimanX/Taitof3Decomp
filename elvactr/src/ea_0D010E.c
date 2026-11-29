/* ROM 0x0D010E: one animation step of the object at A4. D7 selects the frame
 * descriptor bank (0x08000C00, or 0x08000400 when the frame counter A4+0x0E is
 * odd) for 0x0D0276, which queues the tile blocks. The frame counter is then
 * decremented: still non-negative re-arms this routine at A4+4, while the
 * counter underflowing clears it and falls through into 0x0D013C, which emits
 * the next small sprite frame (and pops our return address):
 *
 *   0D010E  d7 = 0x08000C00 ; even/odd A4+0x0E picks 0x08000400
 *   0D0124  bsr 0x0D0276
 *   0D0128  --w(A4+0x0E) ; >= 0 -> l(A4+4) = 0x0D010E ; rts
 *   0D0138  w(A4+0x0E) = 0 ; fall through to 0x0D013C */
#include "ea_auto.h"

int Ea_0D010E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    r->d[7] = 0x08000C00u;                       /* 0x0D010E move.l #$8000c00,d7 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x0Eu); /* 0x0D0114 */
    if (((uint8_t)r->d[0] & 0x01u) != 0u)        /* 0x0D0118 btst.b #$0,d0 ; beq */
        r->d[7] = 0x08000400u;                   /* 0x0D011E move.l #$8000400,d7 */

    push_long(m, r, 0x000D0128u);                /* 0x0D0124 bsr.w $d0276 */
    (void)Ea_0D0276(m, r);

    wr16(m, a4 + 0x0Eu, (uint16_t)(rd16(m, a4 + 0x0Eu) - 1u)); /* 0x0D0128 subq.w */
    if ((int16_t)rd16(m, a4 + 0x0Eu) < 0) {      /* 0x0D012C bmi.b */
        wr16(m, a4 + 0x0Eu, 0u);                 /* 0x0D0138 clr.w $e(a4) */
        return Ea_0D013C(m, r);                  /* 0x0D013C: falls through, pops the rts */
    }
    wr32(m, a4 + 0x04u, 0x000D010Eu);            /* 0x0D012E move.l #$d010e,$4(a4) */
    r->a[7] += 4u;                               /* 0x0D0136 rts */
    return 0;
}
