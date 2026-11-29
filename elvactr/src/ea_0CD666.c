/* ROM 0x0CD666: allocate a node from the 64-slot pool at 0x41B920 (0x80
 * bytes each, 0x0BE034) and initialise it from the template record at A0:
 *
 *   0CD666  subq.w #4,SP ; jsr $0BE034     (the slot goes into the SP slot)
 *   0CD66E  a1 = (SP)+ ; beq -> bare rts at 0CD664  (pool exhausted)
 *   0CD672  a1+0x04.w = 0
 *   0CD676  a1+0x0C.l = word 0x04(a0) << 16 ; a1+0x10.l = word 0x06(a0) << 16
 *   0CD68E  a1+0x44.l = long (a0) ; a1+0x4C.w = 0x08(a0) ; a1+0x48.w = 0x0A(a0)
 *   0CD69E  a1+0x7E.w = 0x0E(a0)
 *   0CD6A4  a1+0x00.l = long (a1+0x44)      (memory-indirect (bd,An) form)
 *   0CD6AA  clear 0x18/0x1A/0x1C/0x1E/0x20/0x22/0x28/0x38/0x30/0x40/0x7C
 *   0CD6D6  a1+0x4A.w = 0xFFFE ; a1+0x0A.w = 0xFFFF ; a1+0x06.w = 0x80
 *   0CD6E8  rts
 *
 * Ghidra splits this flow at 0x0CD698/0x0CD6BE; the capture's exit is the rts
 * at 0x0CD6E8. */
#include "ea_auto.h"

/* ROM 0x0BE034: claim the next free slot of the node pool at 0x41B920.
 * Searches the 64 slots round-robin from 0x41B81A for a non-positive first
 * long, publishes the new index/count in 0x41B81A / 0x41B818, appends the
 * slot pointer to the list at 0x41B81C and writes it to the caller's result
 * slot at entry SP+4. Returns 1 on success, 0 when the pool is full (the
 * caller's next `beq` sees the Z flag); D0-D2/A0-A1 are restored. */
static int h_0BE034(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t ret = r->a[7];                  /* entry SP: return address */
    const uint32_t res = ret + 4u;                 /* caller's reserved long */
    uint32_t d0, d2 = r->d[2], a0;
    uint16_t tries;

    r->a[7] -= 20u;                                /* 0x0BE034 movem.l d0-d2/a0-a1 */
    wr32(m, r->a[7] + 0x00u, r->d[0]);
    wr32(m, r->a[7] + 0x04u, r->d[1]);
    wr32(m, r->a[7] + 0x08u, r->d[2]);
    wr32(m, r->a[7] + 0x0Cu, r->a[0]);
    wr32(m, r->a[7] + 0x10u, r->a[1]);

    a0 = 0x0041B920u;                              /* 0x0BE038 lea */
    d0 = set_word(r->d[0], rd16(m, 0x0041B81Au));  /* 0x0BE03E */
    tries = 0x3Fu;                                 /* 0x0BE044 moveq #$3f,d1 */

    for (;;) {
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 + 1u)); /* 0x0BE046 addq.w #1 */
        d0 = set_word(d0, (uint16_t)(d0 & 0x3Fu));        /* 0x0BE048 andi.w #$3f */
        d2 = set_word(d2, (uint16_t)d0);                  /* 0x0BE04C */
        d2 = set_word(d2, (uint16_t)((uint16_t)d2 << 7)); /* 0x0BE04E lsl.w #7 */
        if ((int32_t)rd32(m, a0 + (uint32_t)(int32_t)(int16_t)(uint16_t)d2) <= 0) /* 0x0BE050 ble */
            break;
        if (tries == 0u) {                             /* 0x0BE056 dbra d1 */
            wr32(m, res, 0u);                          /* 0x0BE05A clr.l $18(a7) */
            r->a[7] += 20u;                            /* 0x0BE05E movem.l (a7)+ */
            r->a[7] += 4u;                             /* 0x0BE062 rts */
            return 0;
        }
        tries = (uint16_t)(tries - 1u);
    }

    a0 += (uint32_t)(int32_t)(int16_t)(uint16_t)d2;    /* 0x0BE064 adda.w d2,a0 */
    wr16(m, 0x0041B81Au, (uint16_t)d0);                /* 0x0BE066 */
    wr16(m, 0x0041B818u,                            /* 0x0BE06C addq.w #1,$41b818 */
         (uint16_t)(rd16(m, 0x0041B818u) + 1u));
    d0 = set_word(d0, rd16(m, 0x0041B818u));           /* 0x0BE078 */
    wr32(m, a0 + 0x24u, 0u);                           /* 0x0BE07E clr.l $24(a0) */
    wr32(m, 0x0041B81Cu + (uint32_t)(int32_t)(int16_t)(uint16_t)d0 * 4u,
         a0);                                          /* 0x0BE082 move.l a0,(a1,d0.w*4) */
    wr32(m, res, a0);                                  /* 0x0BE086 */

    r->d[0] = rd32(m, r->a[7] + 0x00u);                /* 0x0BE08A movem.l (a7)+ */
    r->d[1] = rd32(m, r->a[7] + 0x04u);
    r->d[2] = rd32(m, r->a[7] + 0x08u);
    r->a[0] = rd32(m, r->a[7] + 0x0Cu);
    r->a[1] = rd32(m, r->a[7] + 0x10u);
    r->a[7] += 24u;                                    /* pops + rts */
    return 1;
}

int Ea_0CD666(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a1;

    r->a[7] -= 4u;                                     /* 0x0CD666 subq.w #4,a7 */
    push_long(m, r, 0x0CD66Eu);                        /* 0x0CD668 jsr $be034.l */
    if (!h_0BE034(m, r)) {                             /* 0x0CD670 beq $cd664 */
        r->a[1] = rd32(m, r->a[7]);                    /* 0x0CD66E movea.l (a7)+,a1 */
        r->a[7] += 4u;
        r->a[7] += 4u;                                 /* 0x0CD664 rts */
        return 0;
    }
    a1 = rd32(m, r->a[7]);                             /* 0x0CD66E movea.l (a7)+,a1 */
    r->a[7] += 4u;
    r->a[1] = a1;

    wr16(m, a1 + 0x04u, 0u);                           /* 0x0CD672 clr.w $4(a1) */

    r->d[0] = set_word(r->d[0], rd16(m, a0 + 0x04u));  /* 0x0CD676 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);       /* 0x0CD67A swap d0 */
    r->d[0] = set_word(r->d[0], 0u);                   /* 0x0CD67C clr.w d0 */
    wr32(m, a1 + 0x0Cu, r->d[0]);                      /* 0x0CD67E move.l d0,$c(a1) */

    r->d[0] = set_word(r->d[0], rd16(m, a0 + 0x06u));  /* 0x0CD682 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);       /* 0x0CD686 swap d0 */
    r->d[0] = set_word(r->d[0], 0u);                   /* 0x0CD688 clr.w d0 */
    wr32(m, a1 + 0x10u, r->d[0]);                      /* 0x0CD68A move.l d0,$10(a1) */

    wr32(m, a1 + 0x44u, rd32(m, a0));                  /* 0x0CD68E move.l (a0),$44(a1) */
    wr16(m, a1 + 0x4Cu, rd16(m, a0 + 0x08u));          /* 0x0CD692 */
    wr16(m, a1 + 0x48u, rd16(m, a0 + 0x0Au));          /* 0x0CD698 */
    wr16(m, a1 + 0x7Eu, rd16(m, a0 + 0x0Eu));          /* 0x0CD69E */
    /* 0x0CD6A4 move.l ([$44,a1]),(a1): memory-indirect, so the operand is the
     * long at the pointer held in a1+0x44 (the template's first field). */
    wr32(m, a1 + 0x00u, rd32(m, rd32(m, a1 + 0x44u)));

    wr16(m, a1 + 0x18u, 0u);                           /* 0x0CD6AA */
    wr16(m, a1 + 0x1Au, 0u);                           /* 0x0CD6AE */
    wr16(m, a1 + 0x1Cu, 0u);                           /* 0x0CD6B2 */
    wr16(m, a1 + 0x1Eu, 0u);                           /* 0x0CD6B6 */
    wr16(m, a1 + 0x20u, 0u);                           /* 0x0CD6BA */
    wr16(m, a1 + 0x22u, 0u);                           /* 0x0CD6BE */
    wr32(m, a1 + 0x28u, 0u);                           /* 0x0CD6C2 */
    wr32(m, a1 + 0x38u, 0u);                           /* 0x0CD6C6 */
    wr32(m, a1 + 0x30u, 0u);                           /* 0x0CD6CA */
    wr32(m, a1 + 0x40u, 0u);                           /* 0x0CD6CE */
    wr16(m, a1 + 0x7Cu, 0u);                           /* 0x0CD6D2 */
    wr16(m, a1 + 0x4Au, 0xFFFEu);                      /* 0x0CD6D6 */
    wr16(m, a1 + 0x0Au, 0xFFFFu);                      /* 0x0CD6DC */
    wr16(m, a1 + 0x06u, 0x0080u);                      /* 0x0CD6E2 */

    r->a[7] += 4u;                                     /* 0x0CD6E8 rts */
    return 0;
}
