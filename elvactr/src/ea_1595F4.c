/* ROM 0x1595F4: apply the scripted scroll deltas to A4+0xDC: when the pointer
 * at A4+0xC6 is set, add its +0x1A word (after a discarded doubling of its
 * +0x18 word); then always add (A5+0x1BC6 - A4+0xD6) when that is non-zero. */
#include "ea_auto.h"

int Ea_1595F4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0];
    uint32_t ptr;

    if (rd32(m, a4 + 0x00C6u) != 0u) {              /* 0x1595F4 tst.l $c6(a4) */
        ptr = rd32(m, a4 + 0x00C6u);                /* memory-indirect base */
        d0 = set_word(d0, rd16(m, ptr + 0x0018u));  /* 0x1595FC */
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 + (uint16_t)d0)); /* 0x159604 add.w */
        d0 = set_word(d0, rd16(m, ptr + 0x001Au));  /* 0x159606 */
        wr16(m, a4 + 0x00DCu, (uint16_t)(rd16(m, a4 + 0x00DCu) + (uint16_t)d0)); /* 0x15960E */
    }

    d0 = set_word(d0, rd16(m, a5 + 0x1BC6u));       /* 0x159612 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 - rd16(m, a4 + 0x00D6u))); /* 0x159616 */
    if ((uint16_t)d0 != 0u)                         /* 0x15961A tst.w ; 0x15961C beq */
        wr16(m, a4 + 0x00DCu,
             (uint16_t)(rd16(m, a4 + 0x00DCu) + (uint16_t)d0)); /* 0x159620 */

    r->d[0] = d0;
    r->a[7] = sp + 4u;                              /* 0x159624 rts */
    return 0;
}
