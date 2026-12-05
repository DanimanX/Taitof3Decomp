/* ROM 0x0E9032: run the boot service table at 0x0E904E: clear the 0x4A0000
 * output byte, then for every long entry of the table (0 terminates it) call
 * the service through `jsr (a0)` and go on with the next entry.
 *
 *   0E9032  lea.l $e904e(pc),a0
 *   0E9036  move.b #$0,$4a0000.l
 *   0E903E  move.l (a0)+,d0
 *   0E9040  bne.b $e9044
 *   0E9042  rts
 *   0E9044  move.l a0,-(a7) ; movea.l d0,a0 ; jsr (a0)
 *   0E904A  movea.l (a7)+,a0 ; bra.b $e9036
 *
 * PREFIX ONLY: the capture (inj.py 0E9032 ... F3_EXIT=0E9044) covers the table
 * head and the first entry, which is where the post state is taken. The
 * dispatcher itself cannot be captured: running the eleven services
 * (0E9170 0E9198 0E90EE 0E90E6 0E9214 0E90A6 0E90AE 0E91EC 0E921C 0E907E
 * 0E90B6) resets the machine - the MAME capture's frame counter drops to 0 in
 * the same call, so 0x0E9044 onwards (no capture reaches it yet, not
 * counted). */
#include "bb_auto.h"

int Bb_0E9032(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = 0x000E904Eu;                 /* 0x0E9032 lea.l $e904e(pc),a0 */
    uint32_t d0;

    wr8(m, 0x004A0000u, 0u);                   /* 0x0E9036 move.b #$0,$4a0000.l */
    d0 = rd32(m, a0);                          /* 0x0E903E move.l (a0)+,d0 */
    a0 += 4u;
    r->d[0] = d0;
    r->a[0] = a0;
    if (d0 == 0u) {                            /* 0x0E9040 bne 0x0E9044 */
        r->a[7] += 4u;                         /* 0x0E9042 rts */
        return 0;
    }
    /* 0x0E9044 move.l a0,-(a7) ; 0x0E9046 movea.l d0,a0 ; 0x0E9048 jsr (a0)
     * (no capture reaches it yet, not counted): the service table below runs
     * eleven boot services and resets the machine. */
    return 0;
}
