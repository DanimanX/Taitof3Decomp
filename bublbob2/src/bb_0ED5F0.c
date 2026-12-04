/* ROM 0x0ED5F0: deduct a credit or consume the configured coin units
 * from the partial-credit counter, masking interrupts during the update. */
#include "bb_auto.h"

static void store_word_result(const f3mem_t *m, f3regs_t *r, uint32_t addr,
                              uint16_t left, uint16_t right, int subtract)
{
    uint16_t result = subtract ? (uint16_t)(left - right) : (uint16_t)(left + right);
    int32_t signed_result = subtract ? (int16_t)left - (int16_t)right
                                     : (int16_t)left + (int16_t)right;
    int carry = subtract ? left < right : (uint32_t)left + right > 0xFFFFu;
    uint16_t flags = carry ? 0x11u : 0u;

    if (result & 0x8000u)
        flags |= 8u;
    if (result == 0u)
        flags |= 4u;
    if (signed_result < -32768 || signed_result > 32767)
        flags |= 2u;
    wr16(m, addr, result);
    r->sr = (uint16_t)((r->sr & 0xFFE0u) | flags);
}

int Bb_0ED5F0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], credits = a5 - 0x7DDEu, counter = a5 - 0x7DD4u;
    uint16_t cost = rd16(m, a5 - 0x7DA6u);       /* 0x0ED5F0 */

    r->d[0] = (r->d[0] & 0xFFFF0000u) | cost;
    if (cost == 0u) {                           /* 0x0ED5F4 */
        store_word_result(m, r, credits, rd16(m, credits), 1u, 1); /* 0x0ED622 */
    } else {
        uint16_t units;

        r->sr |= 0x0700u;                       /* 0x0ED5F6-0x0ED5FA */
        units = rd16(m, counter);               /* 0x0ED5FC */
        if ((int16_t)cost > (int16_t)units) {   /* 0x0ED600 */
            uint16_t change;

            wr16(m, credits, (uint16_t)(rd16(m, credits) - 1u)); /* 0x0ED602 */
            change = (uint16_t)(rd16(m, a5 - 0x7DA4u) - cost); /* 0x0ED606-0x0ED60C */
            r->d[0] = (r->d[0] & 0xFFFF0000u) | change;
            store_word_result(m, r, counter, rd16(m, counter), change, 0); /* 0x0ED610-0x0ED614 */
        } else {
            store_word_result(m, r, counter, rd16(m, counter), cost, 1); /* 0x0ED616 */
        }
        r->sr &= 0xF0FFu;                       /* 0x0ED61A-0x0ED620 */
    }
    r->a[7] += 4u;                              /* 0x0ED626 */
    return 0;
}
