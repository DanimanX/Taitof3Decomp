/* ROM 0x005DA6: the all-matched tail of the serial-EEPROM verify routine that
 * opens at 0x005D66.  The 64-word compare loop only falls through here when
 * every word matched (the mismatch path jumps straight to 0x005DA8 with
 * D0 = -1), so it clears D0/A0, sends the 93C46 EWDS (erase/write disable)
 * command 0x100 through the shared bit-banged driver at 0x005DC4, then runs
 * the epilogue the 0x005D66 prologue pushed: D0 = A0, pop saved D2/A6, rts.
 *
 *   005DA6  moveq   #0,D0                 result accumulator A0 = 0
 *   005DA8  movea.l D0,A0
 *   005DAA  move.l  #$100,D0              EWDS command word
 *   005DB0  moveq   #9,D1                 index of its top bit
 *   005DB2  lea.l   $5DBC(PC),A6          continuation address
 *   005DB6  jmp     $5DC4(PC)             shared transaction driver
 *   (0x005DC4 is stackless and leaves through `jmp (A6)`)
 *   005DBC  move.l  A0,D0
 *   005DBE  movem.l (A7)+,D2/A6           mask 0x4004: D2 at [SP], A6 at [SP+4]
 *   005DC2  rts                           [SP+8] is 0x005D66's caller
 *
 * Entry stack (set up by 0x005D66's `movem.l D2/A6,-(SP)`): [SP] = saved D2,
 * [SP+4] = saved A6, [SP+8] = the caller's return address.  D0/D1/D2/A0/A6
 * are rewritten; D3-D7 and A1-A5 are untouched.  The command path touches
 * only the EEPROM latch shadow 0x4001EC in Work RAM (0x4A0013 is the port). */
#include "ea_auto.h"

int Ea_005DA6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0;

    /* 0x005DA6 moveq #0,D0 ; 0x005DA8 movea.l D0,A0 */
    a0 = 0u;
    r->d[0] = 0u;
    r->a[0] = a0;

    /* 0x005DAA move.l #$100,D0 ; 0x005DB0 moveq #9,D1 ;
     * 0x005DB2 lea.l $5DBC(PC),A6 ; 0x005DB6 jmp $5DC4(PC)
     *
     * The driver is jumped to, not called: no return address is pushed.  It
     * returns D0/D1 (the dbra leaves D1.w = 0xFFFF) and leaves through
     * `jmp (A6)` with A6 = 0x005DBC, so it is linearised here. */
    r->d[0] = 0x00000100u;
    r->d[1] = 9u;
    r->a[6] = 0x005DBCu;
    Ea_005DC4(m, r);

    /* 0x005DBC move.l A0,D0 */
    r->d[0] = a0;

    /* 0x005DBE movem.l (A7)+,D2/A6 */
    r->d[2] = rd32(m, sp + 0u);
    r->a[6] = rd32(m, sp + 4u);

    /* 0x005DC2 rts -- pop the 0x005D66 caller's return address */
    r->pc = rd32(m, sp + 8u);
    r->a[7] = sp + 12u;
    return 0;
}
