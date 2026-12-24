/* ROM 0x000C34: shared routine (was private in 34 files) */
#include "kk_auto.h"

/* ROM 0x000C34: replace matching task and initialize its stack in the first free slot. */
int Kk_000C34(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint16_t id = rd16(m, sp + 4u);
    uint32_t slot;

    push_word(m, r, id);                                           /* 0x000C34 move.w $4(a7), -(a7) */
    push_long(m, r, 0x00000C3Cu);                                  /* 0x000C38 jsr $b56(pc) */
    if (Kk_000B56(m, r) < 0) {
        return -1;
    }
    r->a[7] += 2u;                                                 /* 0x000C3C addq.l #$2, a7 */
    push_long(m, r, r->a[6]);                                      /* 0x000C3E move.l a6, -(a7) */
    push_long(m, r, r->d[1]);                                      /* 0x000C46 move.l d1, -(a7) */
    for (slot = 0x00408162u; slot < 0x0040E162u; slot += 0x200u) { /* 0x000C40..0x000C70 */
        if (rd16(m, slot) == 0u) {
            uint32_t stack = slot + 0x1BCu;                        /* 0x000C84 */
            push_word(m, r, (uint16_t)r->d[0]);                    /* 0x000C78 */
            push_long(m, r, r->a[0]);                              /* 0x000C7E */
            wr16(m, slot, 0xFF01u);                                /* 0x000C80 */
            wr32(m, slot + 2u, stack);                             /* 0x000C88 */
            wr16(m, slot + 6u, id);                                /* 0x000C8A */
            wr32(m, slot + 8u, 0u);                                /* 0x000C8C */
            wr16(m, slot + 14u, 0xFFFFu);                          /* 0x000C8E */
            for (unsigned i = 0; i < 15u; ++i) {                   /* 0x000C98..0x000C9E */
                wr32(m, stack + 4u * i, 0u);
            }
            wr32(m, stack + 52u, 0x00410000u);                     /* 0x000CA2 */
            wr32(m, stack + 60u, rd32(m, 0x00000FF6u + (int16_t)id * 4)); /* 0x000C92, 0x000CAA */
            wr32(m, stack + 64u, rd32(m, sp + 6u));                /* 0x000CAC */
            r->a[0] = rd32(m, r->a[7]);                            /* 0x000CB0 */
            r->d[0] = set_word(r->d[0], rd16(m, r->a[7] + 4u));    /* 0x000CB2 */
            break;
        }
    }
    r->d[1] = rd32(m, sp - 8u);                                    /* 0x000C72 / 0x000CB4 */
    r->a[6] = rd32(m, sp - 4u);                                    /* 0x000C74 / 0x000CB6 */
    r->a[7] = sp + 4u;                                             /* 0x000C76 / 0x000CB8 */
    return 0;
}
