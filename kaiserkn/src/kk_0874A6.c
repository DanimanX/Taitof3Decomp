/* ROM 0x0874A6: queue palette zero-fill via 0x002812, yielding 1 frame via 0x000A86 while DMA queue is full. */
#include "kk_auto.h"

static int dma_queue_full(const f3mem_t *m, uint32_t a5)
{
    uint32_t a0 = a5 - 0x028Cu;                                    /* 0x002C9A lea.l -$28c(a5),a0 */
    unsigned i;
    for (i = 0u; i < 16u; i++, a0 += 0x12u) {                      /* 0x002C9E..0x002CA8 */
        if (rd32(m, a0) == 0u) {
            return 0;
        }
    }
    return 1;
}

int Kk_0874A6(const f3mem_t *m, f3regs_t *r)
{
    int full;

    if (r->pc == 0x0874B4u) {                                        /* back from the yield */
        r->a[7] += 2u;                                             /* 0x0874B4 addq.l #$2,a7 ; 0x0874B6 bra.b $874a6 */
    }
    full = dma_queue_full(m, r->a[5]);

    push_long(m, r, 0x000874AAu);                                  /* 0x0874A6 jsr $2812.w */
    if (Kk_002812(m, r) < 0) {
        return -1;
    }

    if (full) {                                                    /* 0x0874AA beq.b $874b8: Z=0 when the queue is full */
        wr32(m, r->a[7] - 0x1Cu, 0x00002D08u);                    /* 0x002C98 move.l d1,-(a7): stack residue that Kk_002812 does not model */
        push_word(m, r, 1u);                                       /* 0x0874AC move.w #$1,-(a7) */
        push_long(m, r, 0x000874B4u);                              /* 0x0874B0 jsr $a86.w */
        r->pc = 0x000A86u;
        return 0;
    }

    r->a[7] += 4u;                                                 /* 0x0874B8 rts */
    return 0;
}
