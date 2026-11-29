/* ROM 0x0C000C: weak capture (an empty function also passes); checked by hand against the ROM bytes. */
/* ROM 0x0C000C: a bare `rts` (bytes 4E 75) -- the dead tail of the script-VM
 * predicate at 0x0BFFEE. The whole "function" is two bytes
 * (elvactr/work/functions.tsv "0C000C  2  FUN_000c000c"; no callees).
 *
 *   0BFFEE  cmpi.w #$1,$b2(a4)
 *   0BFFF4  bne.b  $c000e
 *   0BFFF6  tst.w  $b4(a4)
 *   0BFFFA  ble.b  $c000e
 *   0BFFFC  jsr    $c2904
 *   0C0002  beq.b  $c000e
 *   0C0004  jmp    $c2a16          <- unconditional, so 0x0C000A..0x0C0011 is dead
 *   0C000A  moveq  #-1,d0
 *   0C000C  rts                   <- this entry
 *   0C000E  moveq  #0,d0
 *   0C0010  rts
 *
 * Nothing reaches 0x0C000C: the handler jumps away at 0x0C0004, and a sweep of
 * the 2 MiB image finds no jsr/jmp abs.l or (d16,PC) to 0x0C000A/0x0C000C and
 * no bcc.b/.w resolving there. The 0x0C000C long values in the ROM (0x0B2130,
 * 0x0B21A4, 0x0B5398, 0x0B540C, 0x0CCC20) are two adjacent 16-bit fields
 * (000c 000c) in coordinate tables, not code pointers. Traced play
 * (elvactr/work/exec_pcs.txt) runs 0x0BFF9C and next 0x0C0036: the block never
 * executes. The routine's only effect is popping the return address:
 * A7 = entry SP + 4, every other register and every memory byte unchanged.
 *
 * Capture: 20/20 BIT-EXACT, only SP differs (+4) per pair, 0 Work RAM bytes
 * differ across all 20 pre/post images (see elvactr/work/recipes/0C000C.env). */
#include "ea_auto.h"

int Ea_0C000C(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->a[7] += 4u;                                 /* 0x0C000C rts */
    return 0;
}
