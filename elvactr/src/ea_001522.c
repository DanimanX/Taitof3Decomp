/* ROM 0x001522: task-slot bootstrap. Saves the full register set on the stack,
 * stores the new stack pointer in the task's save cell at A5-0x7D08, and masks
 * the status word of the current task cell at A5-0x7D04 to its low 14 bits:
 *
 *   001522  ori.w #$700,sr
 *   001526  movem.l d0-d7/a0-a6,-(a7)      (60 bytes: d0 at 0(SP))
 *   00152A  a6 = long(A5-0x7D08) ; long(a6) = A7
 *   001530  a4 = long(A5-0x7D04) ; d0.w = word(a4) & 0x3FFF ; word(a4) = d0.w
 *   00153C  bra.w $1820                    (scheduler step; the capture stops
 *                                           at 0x1820, before it executes)
 *
 * SR is not part of the compared register set, so the ori is omitted. */
#include "ea_auto.h"

int Ea_001522(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a6, a4;
    uint16_t d0w;

    /* 0x001526 movem.l d0-d7/a0-a6,-(a7) */
    r->a[7] = sp - 60u;
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->d[3]);
    wr32(m, r->a[7] + 16u, r->d[4]);
    wr32(m, r->a[7] + 20u, r->d[5]);
    wr32(m, r->a[7] + 24u, r->d[6]);
    wr32(m, r->a[7] + 28u, r->d[7]);
    wr32(m, r->a[7] + 32u, r->a[0]);
    wr32(m, r->a[7] + 36u, r->a[1]);
    wr32(m, r->a[7] + 40u, r->a[2]);
    wr32(m, r->a[7] + 44u, r->a[3]);
    wr32(m, r->a[7] + 48u, r->a[4]);
    wr32(m, r->a[7] + 52u, r->a[5]);
    wr32(m, r->a[7] + 56u, r->a[6]);

    a6 = rd32(m, a5 - 0x7D08u);                    /* 0x00152A movea.l */
    r->a[6] = a6;
    wr32(m, a6, r->a[7]);                          /* 0x00152E move.l a7,(a6) */

    a4 = rd32(m, a5 - 0x7D04u);                    /* 0x001530 movea.l */
    r->a[4] = a4;
    d0w = (uint16_t)(rd16(m, a4) & 0x3FFFu);       /* 0x001534/0x001536 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
    wr16(m, a4, d0w);                              /* 0x00153A move.w d0,(a4) */

    /* 0x00153C bra.w $1820: tail entry into the scheduler (Ea_001820), which
     * is a separate function and runs past this capture's exit PC. */
    return 0;
}
