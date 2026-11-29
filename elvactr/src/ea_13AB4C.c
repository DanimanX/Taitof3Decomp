/* ROM 0x13AB4C: 2-frame blink timer of the object at A4 - count the word
 * A4+0x2E down and, when it reaches 0, reload it with 2 and toggle the
 * 1-bit flag A4+0x30 (addq then andi #1):
 *
 *   13AB4C  subq.w #1,A4+0x2E
 *   13AB50  bgt.b 13AB4A          (shared rts: still counting)
 *   13AB52  move.w #2,A4+0x2E
 *   13AB58  addq.w #1,A4+0x30
 *   13AB5C  andi.w #1,A4+0x30
 *   13AB62  rts
 *
 * Called from the object state routines 0x139922 / 0x13995A (bsr at
 * 0x13992E / 0x139966) with A4 = the object; no other register is touched. */
#include "ea_auto.h"

int Ea_13AB4C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t cnt;

    /* 0x13AB4C subq.w #1,A4+0x2E */
    cnt = (uint16_t)(rd16(m, a4 + 0x002Eu) - 1u);
    wr16(m, a4 + 0x002Eu, cnt);

    if ((int16_t)cnt > 0) {                        /* 0x13AB50 bgt.b 13AB4A */
        r->a[7] = r->a[7] + 4u;                    /* rts pops the caller's PC */
        return 0;
    }

    wr16(m, a4 + 0x002Eu, 2u);                     /* 0x13AB52 */
    wr16(m, a4 + 0x0030u,                          /* 0x13AB58 addq.w #1,A4+0x30 */
         (uint16_t)((rd16(m, a4 + 0x0030u) + 1u) & 1u)); /* 0x13AB5C andi.w #1 */

    r->a[7] = r->a[7] + 4u;
    return 0;
}
