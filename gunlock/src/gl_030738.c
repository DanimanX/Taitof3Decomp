/* ROM 0x030738: broadcast object screen/world position (A4) to locked-on laser slots */
#include "gl_auto.h"

static void update_locked_lasers_a4(const f3mem_t *m, f3regs_t *r, uint32_t a4,
                                    uint8_t mask, uint32_t slot_base)
{
    uint32_t a1 = slot_base;
    uint16_t d4w = 0u;
    uint16_t d0w = 8u;

    r->d[1] = (r->d[1] & 0xFFFFFF00u) | mask;
    if (mask == 0u) {
        return;
    }
    r->d[5] = rd32(m, a4 + 8u);
    r->d[6] = rd32(m, a4 + 12u);
    r->d[7] = rd32(m, a4 + 16u);
    r->a[1] = a1;
    r->d[4] = 0u;
    r->d[0] = 8u;
    do {
        if ((r->d[1] & (1u << (d4w & 31u))) != 0u) {
            wr32(m, a1 + 0x38u, rd32(m, r->a[7]));
            wr32(m, a1 + 0x3Cu, r->d[5]);
            wr32(m, a1 + 0x40u, r->d[6]);
            wr32(m, a1 + 0x44u, r->d[7]);
        }
        a1 += 0x1C0u;
        r->a[1] = a1;
        d4w = (uint16_t)(d4w + 1u);
        r->d[4] = set_word(r->d[4], d4w);
    } while (d4w < d0w);
}

int Gl_030738(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a4 = r->a[4];

    push_long(m, r, rd32(m, a4 + 0x24u));               /* 0x030738 move.l $24(a4), -(a7) */
    update_locked_lasers_a4(m, r, a4, rd8(m, a4 + 0x3Cu), a5 + 0x4600u); /* 0x03073C..0x030766 */
    update_locked_lasers_a4(m, r, a4, rd8(m, a4 + 0x3Eu), a5 + 0x5400u); /* 0x030768..0x030792 */
    r->a[7] += 4u;                                      /* 0x030794 addq.l #$4, a7 */
    r->a[7] += 4u;                                      /* 0x030796 rts */
    return 0;
}
