/* ROM 0x0C9EB6: process a pending jump, check range, and update the shot timer.
 * Stack: 0x0F42E6's D0 (velocity) / D1 (Y+dx) save slots are written as 0x0C7116 computes them. */
#include "bb_auto.h"

int Bb_0C9EB6(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x000C9EBAu);                  /* 0x0C9EB6 */
    if (Bb_0CA2AA(m, r) < 0)
        return -1;
    push_long(m, r, 0x000C9EBEu);                  /* 0x0C9EBA */
    if (Bb_0CA1E0(m, r) < 0)
        return -1;
    push_long(m, r, 0x000C9EC2u);                  /* 0x0C9EBE */
    if (Bb_0CA256(m, r) < 0)
        return -1;
    /* 0x0F42E6 (reached through 0x0CA256 -> 0x042694 -> 0x0C7116) saves the
     * velocity in D0 and Y+dx in D1; its translation still holds the command
     * word and the bare Y there. Store the values 0x0C7116 computes. */
    if (rd32(m, r->a[7] - 0x84u) == 0x000F4342u) {
        uint32_t parent = r->a[6];
        int32_t index = (int16_t)rd16(m, parent + 0x4Cu);
        uint32_t velocity = rd32(m, 0x0001BCE0u + (uint32_t)(index * 4)) + 0x18000u;
        uint32_t dx = 0x20000u;

        if (rd8(m, parent + 3u) & 1u) {
            velocity = 0u - velocity;
            dx = 0u - dx;
        }
        wr32(m, r->a[7] - 0x80u, velocity);                   /* 0x0F42E6 D0 save */
        wr32(m, r->a[7] - 0x7Cu, rd32(m, parent + 6u) + dx);  /* 0x0F42E6 D1 save */
    }
    r->a[7] += 4u;                                /* 0x0C9EC2 rts */
    return 0;
}
