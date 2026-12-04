/* ROM 0x0E9812: allocate a scheduler task slot and build its initial stack.
 * Zero searches upwards, values at least 16 search downwards, and 1-15
 * request a specific slot. The task number or -1 is returned at A6-8. */
#include "bb_auto.h"

int Bb_0E9812(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], frame = r->a[6], sp = r->a[7];
    uint32_t table = a5 - 0x7FE4u;            /* 0x0E9816 */
    uint16_t request = rd16(m, frame + 18u);  /* 0x0E981A */
    unsigned index = request;
    uint32_t slot;
    uint32_t result;

    /* 0x0E9812 movem.l d1-d2/a1,-(a7) */
    wr32(m, sp - 12u, r->d[1]);
    wr32(m, sp - 8u, r->d[2]);
    wr32(m, sp - 4u, r->a[1]);
    if (request == 0u) {                     /* 0x0E981E-0x0E9820 */
        /* 0x0E98BA-0x0E98D0 search slots 0-15. */
        for (index = 0u; index < 15u; ++index)
            if (!(rd8(m, table + 16u * index) & 0x80u))
                break;
        result = 0xFFFF0000u | index;         /* 0x0E98BE moveq #-1, 0x0E98C2 addq.w */
    } else if (request >= 16u) {             /* 0x0E9824-0x0E9828 */
        /* 0x0E989C-0x0E98B2 search slots 15-0. */
        for (index = 15u; index > 0u; --index)
            if (!(rd8(m, table + 16u * index) & 0x80u))
                break;
        result = index;                       /* 0x0E98A0 moveq #16, 0x0E98A4 subq.w */
    } else {
        result = (r->d[0] & 0xFFFF0000u) | request; /* 0x0E981A move.w */
    }

    slot = table + 16u * index;               /* 0x0E982A-0x0E982C, 0x0E98A6, 0x0E98C4 */
    r->a[0] = slot;
    if (rd8(m, slot) & 0x80u) {               /* 0x0E982E-0x0E9836, 0x0E98B4, 0x0E98D4 */
        result = UINT32_MAX;
    } else {
        wr8(m, slot + 1u, rd8(m, a5 - 0x7EDDu)); /* 0x0E983A */
        wr16(m, slot + 2u, rd16(m, frame + 16u)); /* 0x0E9840 */
        wr8(m, slot, 0x80u);                  /* 0x0E9846 */

        uint32_t top = rd32(m, 0x0E97CEu + 4u * index); /* 0x0E984A-0x0E9856 */
        uint32_t stack = top - 16u;           /* 0x0E9858 */
        wr32(m, top - 4u, 0x0E98E0u);        /* 0x0E985E */
        wr16(m, top - 6u, 0x28u);            /* 0x0E9864 */
        wr32(m, top - 10u, rd32(m, frame + 12u)); /* 0x0E9868 */
        wr16(m, top - 12u, 0x2000u);          /* 0x0E986C */
        wr32(m, top - 16u, rd32(m, frame));   /* 0x0E9870 */
        wr32(m, top - 20u, rd32(m, frame - 4u));  /* 0x0E9872 */
        wr32(m, top - 24u, rd32(m, frame - 8u));  /* 0x0E9876 */
        wr32(m, top - 28u, rd32(m, frame - 12u)); /* 0x0E987A */
        wr32(m, top - 32u, stack);            /* 0x0E987E */
        for (unsigned i = 2u; i <= 5u; ++i)   /* 0x0E9880 movem.l a2-a5,-(a1) */
            wr32(m, top - 48u + 4u * (i - 2u), r->a[i]);
        wr32(m, top - 52u, rd32(m, frame - 16u)); /* 0x0E9884 */
        for (unsigned i = 3u; i <= 7u; ++i)   /* 0x0E9888 movem.l d3-d7,-(a1) */
            wr32(m, top - 72u + 4u * (i - 3u), r->d[i]);
        wr32(m, top - 76u, rd32(m, frame - 20u)); /* 0x0E988C */
        wr32(m, top - 80u, rd32(m, frame - 24u)); /* 0x0E9890 */
        wr32(m, slot + 4u, top - 80u);        /* 0x0E9894-0x0E9898 */
    }

    r->d[0] = result;
    wr32(m, frame - 8u, result);              /* 0x0E98D6 */
    r->sr = (uint16_t)((r->sr & ~0x1Fu) | ((result >> 31) << 3) | (result == 0u ? 4u : 0u));
    r->d[1] = rd32(m, sp - 12u);             /* 0x0E98DA movem.l (a7)+,d1-d2/a1 */
    r->d[2] = rd32(m, sp - 8u);
    r->a[1] = rd32(m, sp - 4u);
    r->a[7] = sp + 4u;                        /* 0x0E98DE rts */
    return 0;
}
