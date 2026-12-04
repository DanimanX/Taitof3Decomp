/* ROM 0x0E95A8: start a scheduler pass and transfer control to the first runnable task.
 * A resumed task runs separately at the PC popped from its stack. */
#include "bb_auto.h"

/* 0x0E9616: advance the task scan, resuming the next runnable task
 * or restoring the scheduler caller when the last slot has been scanned. */
static int scan_tasks(const f3mem_t *m, f3regs_t *r, int advance)
{
    uint32_t a5 = r->a[5];
    uint32_t slot = rd32(m, a5 - 0x7FE8u);
    uint16_t index = rd16(m, a5 - 0x7EDEu);

    for (;;) {
        if (advance) {
            if (a5 != 0x00408000u)                /* 0x0E9616-0x0E961C: scheduler error */
                return -1;
            slot += 0x10u;                        /* 0x0E9620 */
            wr32(m, a5 - 0x7FE8u, slot);
            ++index;                              /* 0x0E9628 */
            wr16(m, a5 - 0x7EDEu, index);
            if (index >= 16u) {                   /* 0x0E962C-0x0E9632 */
                if (rd8(m, a5 - 0x7FFCu))         /* 0x0E9634-0x0E963A */
                    wr32(m, 0x004403BCu, 0u);
                r->a[7] = rd32(m, a5 - 0x7FECu);  /* 0x0E9644 */
                r->sr = rd16(m, a5 - 0x7EE0u);    /* 0x0E9648-0x0E964C */
                r->d[0] = (r->d[0] & 0xFFFF0000u) | r->sr;
                break;
            }
        }

        r->a[0] = slot;                           /* 0x0E95BE */
        uint8_t flags = rd8(m, slot);
        advance = 1;
        if (!(flags & 0x80u) || (flags & 4u))     /* 0x0E95C2-0x0E95CC, 0x0E965E */
            continue;
        if (flags & 2u) {                        /* 0x0E95D0-0x0E95D4 */
            uint16_t delay = (uint16_t)(rd16(m, slot + 2u) - 1u);
            wr16(m, slot + 2u, delay);            /* 0x0E9650 */
            if (delay)                            /* 0x0E9654 */
                continue;
            wr8(m, slot, flags & (uint8_t)~2u);   /* 0x0E9656-0x0E965A */
        }

        if (rd32(m, 0x300u) && rd32(m, 0x308u))  /* 0x0E95D8-0x0E95E8 */
            wr32(m, 0x004403BCu, rd32(m, 0x0E9662u + 4u * index));

        r->a[1] = 0x0E97CEu;                     /* 0x0E95F4-0x0E95FA */
        uint32_t limit = rd32(m, r->a[1] + 4u + 4u * index); /* 0x0E9600 */
        r->d[0] = limit;
        uint32_t saved_sp = rd32(m, slot + 4u);
        if (limit >= saved_sp)                   /* 0x0E9604-0x0E9608: scheduler error */
            return -1;

        /* The final CMP.L leaves borrow set. ASL.W on the slot index clears X. */
        uint32_t difference = limit - saved_sp;
        r->sr = (r->sr & 0xFFE0u) | 1u;
        if (difference & 0x80000000u)
            r->sr |= 8u;
        if ((limit ^ saved_sp) & (limit ^ difference) & 0x80000000u)
            r->sr |= 2u;

        r->a[7] = saved_sp;                       /* 0x0E960C */
        for (unsigned reg = 1; reg <= 7; ++reg) {  /* 0x0E9610 */
            r->d[reg] = rd32(m, r->a[7]);
            r->a[7] += 4u;
        }
        for (unsigned reg = 1; reg <= 6; ++reg) {
            r->a[reg] = rd32(m, r->a[7]);
            r->a[7] += 4u;
        }
        break;
    }

    r->pc = rd32(m, r->a[7]);                    /* 0x0E9614 or 0x0E964E: RTS */
    r->a[7] += 4u;
    return 0;
}

int Bb_0E95A8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp = r->a[7];

    wr32(m, a5 - 0x7FECu, sp);                   /* 0x0E95A8 */
    r->sr &= 0xFFF0u;                            /* MOVE.L SP updates NZVC before SR is saved */
    if (sp == 0u)
        r->sr |= 4u;
    if (sp & 0x80000000u)
        r->sr |= 8u;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | r->sr;   /* 0x0E95AC */
    wr16(m, a5 - 0x7EE0u, r->sr);                /* 0x0E95AE */
    wr16(m, a5 - 0x7EDEu, 0u);                   /* 0x0E95B2 */
    r->a[0] = a5 - 0x7FE4u;                      /* 0x0E95B6 */
    wr32(m, a5 - 0x7FE8u, r->a[0]);              /* 0x0E95BA */
    return scan_tasks(m, r, 0);                   /* 0x0E95BE */
}
