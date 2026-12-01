/* ROM 0x0BFF1A: gate on the A4 object — only while its mode word $b2(a4) is 1
 * and its counter $108(a4) is still below 0xB does it tail-jump to the leaf
 * 0x0C2A16, which returns the sign of $38(a4) in D0.w (0x0000 / 0xFFFF);
 * every other path falls into the shared 0x0BFF9A thunk `moveq #0,D0 ; rts`.
 *
 *   0BFF1A  cmpi.w #$1,$b2(a4)
 *   0BFF20  bne.b  0BFF9A
 *   0BFF22  cmpi.w #$B,$108(a4)
 *   0BFF28  bge.b  0BFF9A
 *   0BFF2A  jmp    0C2A16.l
 *   0BFF9A  moveq  #0,D0 ; rts          (shared thunk, for the two branches)
 *   0C2A16  tst.w  $38(a4) ; spl.b D0 ; ext.w D0 ; rts
 *
 * The jmp is a tail call (no return address pushed), so 0x0C2A16's rts pops
 * the caller's own return address: A7 ends at entry SP+4 either way. Nothing
 * but D0 changes; D0's high word survives the .b/.w operations. */
#include "ea_auto.h"

int Ea_0BFF1A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];

    /* 0x0BFF1A..0x0BFF28: bne / bge both land on the 0x0BFF9A moveq #0 thunk;
     * the jmp at 0x0BFF2A is taken only when both tests pass. bge is signed. */
    if (rd16(m, a4 + 0x00B2u) == 0x0001u &&
        (int16_t)rd16(m, a4 + 0x0108u) < (int16_t)0x000B) {
        /* 0x0BFF2A jmp 0x0C2A16 -> 0x0C2A16 tst.w $38(a4) ; spl.b D0 ; ext.w D0 */
        uint32_t d0 = r->d[0];
        uint16_t v = rd16(m, a4 + 0x0038u);

        d0 &= 0xFFFF0000u;
        d0 |= (v & 0x8000u) ? 0x0000u : 0xFFFFu;   /* spl.b + ext.w */
        r->d[0] = d0;
        r->sr = (uint16_t)((r->sr & ~0x000Fu) | ((v & 0x8000u) ? 0x0004u : 0x0008u));
        /* 0x0C2A16 rts: the tail call returns straight to our caller */
    } else {
        /* 0x0BFF9A moveq #0,D0 ; rts: whole D0 cleared */
        r->d[0] = 0u;
        r->sr = (uint16_t)((r->sr & ~0x000Fu) | 0x0004u);
    }

    r->a[7] = sp + 4u;                            /* the single rts pops the PC */
    return 0;
}
