/* ROM 0x0013F2: TRAP #3 handler — "task signal/wake"? It clears the calling
 * task's runnable bit: D1 = the current task slot word at A5-0x7D0E
 * (0x4002F2), D0 = the runnable mask long at A5-0x7D0C (0x4002F4); bit
 * D1 mod 32 of D0 is cleared and the mask stored back. A zero slot spins
 * forever (the ROM's own `beq.s *`), so only slots 1..31 arrive here. The
 * handler then tail-jumps to the scheduler step 0x001820 (Ea_001820) whose
 * rte switches to the next task; that jump is this routine's exit.
 *
 *   0013F2  ori.w #$700,sr            (interrupts masked)
 *   0013F6  D0 = long (A5-0x7D0C)
 *   0013FA  D1.w = word (A5-0x7D0E)
 *   0013FC  beq.s *                   (slot 0: hang)
 *   0013FE  bclr.b D1,D0
 *   001400  long (A5-0x7D0C) = D0
 *   001406  bra.w 0x001820            (scheduler)
 *
 * Capture: F3_INJECT_ABORT=1 F3_EXIT=001820, slot poked to 5 and mask
 * 0x0000C5FF -> 0x0000C5DF. */
#include "ea_auto.h"

int Ea_0013F2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = rd32(m, a5 - 0x7D0Cu);           /* 0x0013F6 */
    uint32_t d1 = (r->d[1] & 0xFFFF0000u) | rd16(m, a5 - 0x7D0Eu); /* 0x0013FA */

    r->d[1] = d1;
    if ((uint16_t)d1 == 0u) {                      /* 0x0013FC beq.s * */
        for (;;) { }                               /* the real ROM hangs here */
    }
    d0 &= ~(1u << (d1 & 31u));                     /* 0x0013FE bclr.b D1,D0 */
    r->d[0] = d0;
    wr32(m, a5 - 0x7D0Cu, d0);                     /* 0x001400 */
    /* 0x001406 bra.w 0x001820: tail jump to Ea_001820; the capture's post is
     * that entry, so the translation stops here with the stack untouched. */
    return 0;
}
