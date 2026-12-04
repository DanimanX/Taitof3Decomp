/* ROM 0x0E9716: suspend the current task for the frame's delay word, then
 * scan the remaining task slots and return to the scheduler or resume a task. */
#include "bb_auto.h"

int Bb_0E9716(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7] - 52u;
    uint32_t slot;
    uint16_t index;

    /* 0x0E9716 movem.l d1-d7/a1-a6,-(a7) */
    for (unsigned i = 1; i <= 7; ++i)
        wr32(m, sp + 4u * (i - 1u), r->d[i]);
    for (unsigned i = 1; i <= 6; ++i)
        wr32(m, sp + 28u + 4u * (i - 1u), r->a[i]);
    r->a[7] = sp;
    slot = rd32(m, a5 - 0x7FE8u);              /* 0x0E971A */
    r->a[0] = slot;
    wr32(m, slot + 4u, sp);                    /* 0x0E971E */
    wr16(m, slot + 2u, rd16(m, r->a[6] + 12u)); /* 0x0E9722 */
    wr8(m, slot, rd8(m, slot) | 0x02u);        /* 0x0E9728 */

    /* 0x0E972C bra.w 0x0E9616, into the scheduler at 0x0E95A8. */
    if (a5 != 0x408000u)                      /* 0x0E9616-0x0E961C: error handler uses Line-A */
        return -1;
    do {
        slot = rd32(m, a5 - 0x7FE8u) + 16u;   /* 0x0E9620 */
        wr32(m, a5 - 0x7FE8u, slot);
        index = (uint16_t)(rd16(m, a5 - 0x7EDEu) + 1u); /* 0x0E9628 */
        wr16(m, a5 - 0x7EDEu, index);
        if (index >= 16u)                     /* 0x0E962C-0x0E9632 */
            break;

        r->a[0] = slot;                        /* 0x0E95BE */
        uint8_t status = rd8(m, slot);
        if (!(status & 0x80u) || (status & 0x04u)) /* 0x0E95C2-0x0E95CC, 0x0E965E */
            continue;
        if (status & 0x02u) {                  /* 0x0E95D0-0x0E95D4 */
            uint16_t delay = (uint16_t)(rd16(m, slot + 2u) - 1u);
            wr16(m, slot + 2u, delay);         /* 0x0E9650 */
            if (delay != 0u)                  /* 0x0E9654 */
                continue;
            wr8(m, slot, status & ~0x02u);    /* 0x0E9656-0x0E965A */
        }

        if (rd32(m, 0x300u) && rd32(m, 0x308u)) /* 0x0E95D8-0x0E95E8 */
            wr32(m, 0x4403BCu, rd32(m, 0x0E9662u + 4u * index));
        r->a[1] = 0x0E97CEu;                  /* 0x0E95F4-0x0E95FC */
        r->d[0] = rd32(m, r->a[1] + 4u + 4u * index); /* 0x0E9600 */
        sp = rd32(m, slot + 4u);
        if (r->d[0] >= sp)                    /* 0x0E9604-0x0E9608: error handler uses Line-A */
            return -1;
        uint32_t difference = r->d[0] - sp;
        uint16_t overflow = ((r->d[0] ^ sp) & (r->d[0] ^ difference)) >> 31;
        r->sr = (uint16_t)((r->sr & ~0x1Fu) | (difference >> 31) * 8u | overflow * 2u | 1u);
        /* 0x0E960C-0x0E9614 restore the next task and transfer control to it. */
        for (unsigned i = 1; i <= 7; ++i)
            r->d[i] = rd32(m, sp + 4u * (i - 1u));
        for (unsigned i = 1; i <= 6; ++i)
            r->a[i] = rd32(m, sp + 28u + 4u * (i - 1u));
        r->pc = rd32(m, sp + 52u) & 0xFFFFFFu;
        r->a[7] = sp + 56u;
        return 0;
    } while (1);

    if (rd8(m, a5 - 0x7FFCu) != 0u)            /* 0x0E9634-0x0E963A */
        wr32(m, 0x4403BCu, 0u);
    sp = rd32(m, a5 - 0x7FECu);                /* 0x0E9644 */
    r->sr = rd16(m, a5 - 0x7EE0u);             /* 0x0E9648-0x0E964C */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | r->sr;
    r->pc = rd32(m, sp) & 0xFFFFFFu;            /* 0x0E964E rts */
    r->a[7] = sp + 4u;
    return 0;
}
