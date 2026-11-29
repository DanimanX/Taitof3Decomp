/* ROM 0x001556: TRAP #7 handler — saves the interrupted task context, posts the
 * caller's command word into the kernel command slot and tail-branches into the
 * scheduler at 0x001820, so it never returns to its caller:
 *
 *   001556  ori.w  #$700,sr
 *   00155A  movem.l d0-d7/a0-a6,-(a7)   ; 60-byte task context save
 *   00155E  movea.l -$7d08(a5),a6       ; A5-0x7D08 = 0x4002F8, current save slot
 *   001562  move.l a7,(a6)              ; record the task's SP
 *   001564  move.w -$7d0e(a5),d0        ; current task slot (0x4002F2)
 *   001568  swap   d0
 *   00156A  move.w $46(a7),d0           ; command word pushed before TRAP #7
 *   00156E  bset.b #$1e,d0              ; DR bit op: bit 30 of the whole long
 *   001572  movea.l -$7d04(a5),a4       ; A5-0x7D04 = 0x4002FC, command slot
 *   001576  move.l d0,(a4)
 *   001578  bra.w  $1820                ; scheduler: never returns
 *
 * A7 at entry is the SP the CPU left after the 68020 trap frame; after the
 * movem A7 = entry SP - 60, so $46(A7) = entry SP + 0xA, the low word of the
 * long pushed before TRAP #7.  bset on a data register is a long operation
 * (bit number mod 32), so #$1e sets bit 30.  The tail branch leaves A7 sixty
 * bytes below entry SP and the scheduler (0x001820) never comes back here. */
#include "ea_auto.h"

int Ea_001556(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0];
    uint32_t a4, a6;
    uint32_t k;

    /* 0x00155A movem.l d0-d7/a0-a6,-(a7): A6 lands highest, D0 at the new SP */
    r->a[7] = sp - 60u;
    for (k = 0u; k < 8u; k++)
        wr32(m, r->a[7] + 4u * k, r->d[k]);
    for (k = 0u; k < 7u; k++)
        wr32(m, r->a[7] + 32u + 4u * k, r->a[k]);

    /* 0x00155E movea.l -$7d08(a5),a6 ; 0x001562 move.l a7,(a6) */
    a6 = rd32(m, a5 - 0x7D08u);
    wr32(m, a6, r->a[7]);

    /* 0x001564 move.w -$7d0e(a5),d0 ; 0x001568 swap d0 ;
     * 0x00156A move.w $46(a7),d0 ; 0x00156E bset.b #$1e,d0 */
    d0 = (d0 & 0xFFFF0000u) | (uint32_t)rd16(m, a5 - 0x7D0Eu);
    d0 = (d0 << 16) | (d0 >> 16);
    d0 = (d0 & 0xFFFF0000u) | (uint32_t)rd16(m, r->a[7] + 0x46u);
    d0 |= 0x40000000u;                             /* bset #$1e on the long */

    /* 0x001572 movea.l -$7d04(a5),a4 ; 0x001576 move.l d0,(a4) */
    a4 = rd32(m, a5 - 0x7D04u);
    wr32(m, a4, d0);

    r->d[0] = d0;
    r->a[4] = a4;
    r->a[6] = a6;
    /* 0x001578 bra.w $1820: continue in the scheduler; no rts */
    return 0;
}
