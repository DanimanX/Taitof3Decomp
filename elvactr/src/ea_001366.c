/* ROM 0x001366: the warm-boot entry (jmp $1366 from 0x0100FC). Loads the
 * whole register file from the ROM boot table at 0x18D0 (which also sets
 * A7 = 0x41B644, a fresh supervisor stack), saves it, resets the task state
 * and creates the main game task at 0x10438 with TRAP #1, then falls through
 * to the kernel main loop at 0x0018BA:
 *
 *   001366  ori.w #$700,sr
 *   00136a  movem.l $562(pc),d0-d7/a0-a7   ; base 0x136e -> 16 longs at 0x18d0
 *   001370  nop
 *   001372  movem.l d0-d7/a0-a6,-(a7)      ; 60 bytes on the new stack
 *   001376  clr.l A5-0x7d0c                ; the task mask
 *   00137a  move.b #$ff,A5-0x7d10
 *   001380  move.b #$ff,A5-0x7d0f
 *   001386  clr.l -(a7) ; 00138c clr.l -(a7)   ; arg3, arg2 (slot: scan up)
 *   001392  pea.l $10438                   ; arg1 = the task entry
 *   001398  trap #$1                       ; TaskCreate (0x001420)
 *   00139a  lea.l $c(a7),a7
 *   00139e  bra.w $18ba                   ; the capture's exit PC
 *
 * The TRAP #1 handler sees its format-0 frame at SP and the three pushed
 * arguments above it (8(a7) = arg1, 0xC(a7) = arg2, 0x10(a7) = arg3), exactly
 * the layout Ea_001420 expects. */
#include "ea_auto.h"

int Ea_001366(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint32_t sp, p;
    int i;

    /* 0x001366 ori.w #$700,sr (SR is not compared) ; 0x00136A/0x001370 */
    for (i = 0; i < 16; ++i) {
        uint32_t v = rd32(m, 0x0018D0u + (uint32_t)i * 4u);
        if (i < 8)
            r->d[i] = v;
        else
            r->a[i - 8] = v;
    }

    /* 0x001372 movem.l d0-d7/a0-a6,-(a7): A7 is now the table's stack */
    sp = r->a[7];
    r->a[7] = sp - 60u;
    for (i = 0; i < 8; ++i)
        wr32(m, sp - 60u + (uint32_t)i * 4u, r->d[i]);
    for (i = 0; i < 7; ++i)
        wr32(m, sp - 28u + (uint32_t)i * 4u, r->a[i]);

    wr32(m, a5 - 0x7D0Cu, 0u);                     /* 0x001376 clr.l A5-0x7d0c */
    wr8(m, a5 - 0x7D10u, 0xFFu);                   /* 0x00137A */
    wr8(m, a5 - 0x7D0Fu, 0xFFu);                   /* 0x001380 */

    /* 0x001386..0x001392: arg3 = 0, arg2 = 0 (slot scan), arg1 = 0x10438 */
    p = r->a[7] - 12u;
    wr32(m, p + 0u, 0x00010438u);
    wr32(m, p + 4u, 0u);
    wr32(m, p + 8u, 0u);

    /* 0x001398 trap #$1. The 68020 pushes a format-0 frame at p-8:
     * SR, PC (0x00139A), then format 0 / vector 0x84. Its SR is the entry SR
     * with IPL 7 (0x001366) and the CCR left by 0x00138C move.l #0: X is
     * carried over, N=V=C=0, Z=1. The capture needs F3_SRCOL=1 for r->sr. */
    {
        uint16_t sr = (uint16_t)(((r->sr | 0x0700u) & 0xFF00u) |
                                 (0x0004u | (r->sr & 0x0010u)));

        wr16(m, p - 8u, sr);
        wr16(m, p - 6u, 0x0000u);                  /* PC = 0x00139A */
        wr16(m, p - 4u, 0x139Au);
        wr16(m, p - 2u, 0x0084u);                  /* format 0, vector 33 */
    }
    r->a[7] = p - 8u;
    if (Ea_001420(m, r) < 0)
        return -1;
    r->a[7] = p + 12u;                             /* 0x00139A lea $c(a7),a7 */

    /* 0x00139E bra.w $18ba: the capture's exit PC */
    return 0;
}
