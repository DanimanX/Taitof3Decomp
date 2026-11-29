/* ROM 0x14F5BA: per-frame integrator on the A4 work block — adds the delta at
 * A4+0x64 to the 32-bit cursor at A4+0x46, then clamps its low word into
 * [A4+0xC0, A4+0xBE] (the clamp being enabled by A4+0xC2 / A4+0xC4), and adds
 * the delta at A4+0x68 to the long at A4+0x4A:
 *
 *   14F5BA  move.l $64(A4),D0 ; add.l D0,$46(A4)
 *   14F5C2  D0 = word A4+0x46 ; cmp.w A4+0xBE,D0 ; bge 0x14F5E0
 *   14F5CE  tst.w A4+0xC2 ; beq 0x14F5FA
 *   14F5D6  word A4+0xBE -> A4+0x46 ; bra 0x14F5FA
 *   14F5E0  D0 = word A4+0x46 ; cmp.w A4+0xC0,D0 ; ble 0x14F5FA
 *   14F5EC  tst.w A4+0xC4 ; beq 0x14F5FA
 *   14F5F4  word A4+0xC0 -> A4+0x46
 *   14F5FA  move.l $68(A4),D0 ; add.l D0,$4A(A4) ; rts
 *
 * Only D0 changes; A4+0x46, A4+0x4A and (when clamping) A4+0x46's word are the
 * work RAM writes. */
#include "ea_auto.h"

int Ea_14F5BA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0;
    uint16_t w;

    /* 0x14F5BA: full 32-bit add, so a carry out of the low word also moves the
     * word at A4+0x46 that is compared below. */
    wr32(m, a4 + 0x46u, rd32(m, a4 + 0x46u) + rd32(m, a4 + 0x64u));

    /* 0x14F5C2: D0 = low word of the cursor, signed compare against A4+0xBE */
    w = rd16(m, a4 + 0x46u);
    if ((int16_t)w < (int16_t)rd16(m, a4 + 0xBEu)) {
        /* 0x14F5CE: below the upper limit */
        if (rd16(m, a4 + 0xC2u) != 0u) {
            wr16(m, a4 + 0x46u, rd16(m, a4 + 0xBEu));      /* 0x14F5D6 */
        }
    } else {
        /* 0x14F5E0: D0 = low word of the cursor, signed compare vs A4+0xC0 */
        if ((int16_t)w > (int16_t)rd16(m, a4 + 0xC0u)) {
            /* 0x14F5EC: above the lower limit */
            if (rd16(m, a4 + 0xC4u) != 0u) {
                wr16(m, a4 + 0x46u, rd16(m, a4 + 0xC0u));  /* 0x14F5F4 */
            }
        }
    }

    /* 0x14F5FA: second accumulator, and D0 holds the delta on return */
    d0 = rd32(m, a4 + 0x68u);
    wr32(m, a4 + 0x4Au, rd32(m, a4 + 0x4Au) + d0);
    r->d[0] = d0;

    r->a[7] += 4u;                     /* the rts pops the caller's PC */
    return 0;
}
