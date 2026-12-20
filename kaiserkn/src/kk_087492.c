/* ROM 0x087492: queue packed-RGB palette upload via 0x0027FA, yielding 1 frame via 0x000A86 while DMA queue is full. */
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

int Kk_087492(const f3mem_t *m, f3regs_t *r)
{
    int full = dma_queue_full(m, r->a[5]);

    push_long(m, r, 0x00087496u);                                  /* 0x087492 jsr $27fa.w */
    if (Kk_0027FA(m, r) < 0) {
        return -1;
    }

    if (full) {                                                    /* 0x087496 beq.b $874a4 (no capture reaches it yet, not counted) */
        /* 0x087498..0x0874A2 (no capture reaches it yet, not counted):
         * 0x0027FA returned Z=0; push arg=1 and yield via 0x000A86. */
        r->d[1] = 0x0000FFFFu;                                     /* 0x002C9E..0x002CA8 dbra leaves D1=0x0000FFFF */
        push_word(m, r, 1u);                                       /* 0x087498 move.w #$1,-(a7) */
        push_long(m, r, 0x000874A0u);                              /* 0x08749C jsr $a86.w */
        r->pc = 0x000A86u;
        return 0;
    }

    r->a[7] += 4u;                                                 /* 0x0874A4 rts */
    return 0;
}
