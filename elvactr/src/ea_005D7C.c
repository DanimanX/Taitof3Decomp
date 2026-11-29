/* ROM 0x005D7C: verify the serial-EEPROM (93C46) image against the caller's
 * 128-byte RAM block without repairing it: for EEPROM word addresses 0x3F
 * down to 0x00 issue a read command through the shared bit-banger at
 * 0x005DC4 and compare the word clocked back with the block's words walking
 * DOWN from block+0x80; stop at the first mismatch. Then close the session
 * with EWDS (0x100). D0 = 0 when all 64 words matched, D0 = -1 (and A0 = -1)
 * on the first mismatch.
 *
 * This entry is the body of the routine that opens at 0x005D66
 * (`movem.l d2/a6,-(a7)`); the harness enters it past that prologue, so on
 * entry the frame is [SP] = saved D2, [SP+4] = saved A6, [SP+8] = the
 * caller's return address and [SP+0xC] = the block pointer (arg 0).
 *
 *   005D7C  A0 = long 0xC(SP) ; A0 += 0x80 ; D2 = 0x3F
 *   loop:   005D86  D0 = D2 | $80000180 (READ, 10 bits) ; D1 = 9 ;
 *           005D90  A6 = 0x5D9A ; jmp 0x5DC4     (shared bit-bang body)
 *           005D9A  cmp.w -(A0),D0 ; beq -> 005DA2
 *           005D9E  D0 = -1 ; bra 0x5DA8         (first mismatch)
 *           005DA2  dbra D2,0x5D86
 *           005DA6  D0 = 0                       (all 64 words matched)
 *   005DA8  A0 = D0 ; D0 = 0x100 (EWDS, 10 bits) ; D1 = 9 ; A6 = 0x5DBC ;
 *           jmp 0x5DC4
 *   005DBC  D0 = A0 ; movem.l (SP)+,d2/a6 ; rts  (A7 = entry SP + 12)
 *
 * 0x005DC4 is already translated (Ea_005DC4, src/ea_005DC4.c): it is jumped
 * to with the continuation address in A6 and leaves through `jmp (a6)`, so it
 * never touches SP or A6 and the continuation is just the next statement
 * here. It leaves D0 = the data word and D1 = 0xFFFF (its dbra counter).
 *
 * Segment: this routine never yields to the kernel (no TRAP, and its only
 * callee returns through jmp (a6)), so it is one segment: entry 0x005D7C to
 * the rts at 0x005DC2, whose exit PC is the return address popped from
 * [SP+8]. The C therefore runs the whole routine and finally pops the saved
 * D2/A6 and the return address exactly as the ROM's epilogue does. */
#include "ea_auto.h"

int Ea_005D7C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0 = rd32(m, sp + 0x0Cu);        /* 0x005D7C movea.l $c(a7),a0 */
    uint32_t d0, d1, d2;

    a0 += 0x80u;                              /* 0x005D80 lea.l $80(a0),a0 */
    d2 = 0x3Fu;                               /* 0x005D84 moveq #$3f,d2 */

    for (;;) {
        /* 0x005D86..0x005D94: READ word D2, continuation 0x005D9A */
        d0 = (d2 & 0xFFFFu) | 0x80000180u;    /* move.l d2,d0 ; ori.l */
        d1 = 9u;                              /* 0x005D8E moveq #$9,d1 */
        r->a[6] = 0x005D9Au;                  /* 0x005D90 lea.l $5d9a(pc),a6 */
        r->d[0] = d0;
        r->d[1] = d1;
        Ea_005DC4(m, r);                      /* 0x005D94 jmp $5dc4(pc) */
        d0 = r->d[0];
        d1 = r->d[1];

        a0 -= 2u;                             /* 0x005D9A cmp.w -(a0),d0 */
        if ((uint16_t)d0 != rd16(m, a0)) {
            d0 = 0xFFFFFFFFu;                 /* 0x005D9E moveq #-$1,d0 */
            break;                            /* 0x005DA0 bra.b $5da8 */
        }
        /* 0x005DA2 dbra d2,$5d86 : word D2 down to 0, then out */
        d2 = (d2 & 0xFFFF0000u) | (uint16_t)((uint16_t)d2 - 1u);
        if ((uint16_t)d2 == 0xFFFFu) {
            d0 = 0u;                          /* 0x005DA6 moveq #$0,d0 */
            break;
        }
    }

    /* 0x005DA8..0x005DB6: EWDS, continuation 0x005DBC */
    a0 = d0;                                  /* 0x005DA8 movea.l d0,a0 */
    d0 = 0x100u;                              /* 0x005DAA move.l #$100,d0 */
    d1 = 9u;                                  /* 0x005DB0 moveq #$9,d1 */
    r->a[6] = 0x005DBCu;                      /* 0x005DB2 lea.l $5dbc(pc),a6 */
    r->d[0] = d0;
    r->d[1] = d1;
    Ea_005DC4(m, r);                          /* 0x005DB6 jmp $5dc4(pc) */
    d1 = r->d[1];

    /* 0x005DBC move.l a0,d0 ; 0x005DBE movem.l (a7)+,d2/a6 ; 0x005DC2 rts */
    r->d[0] = a0;
    r->d[1] = d1;
    r->a[0] = a0;
    r->d[2] = rd32(m, sp + 0u);
    r->a[6] = rd32(m, sp + 4u);
    r->a[7] = sp + 12u;
    r->pc = rd32(m, sp + 8u);
    return 0;
}
