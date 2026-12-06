/* ROM 0x0A6848: the velocity/offset table Ghidra takes for the entry of the
 * Fixed: A2 - 0x0A692A lea $a6c94(pc),a2 of the fall-through 0x0A686A now modelled.
 * "bubble/effect" spawn 0x0A686A (four 4-word records ending 0xFFFF). Executed
 * as code it is a MOVES.B from (A4+0x80) into D0's low byte, ORI.B #$36 into
 * D7, MOVEP.W D0,(0xD8,A0), ORI.B #$33 into D6, ORI.B #$C8,$6(A0), a MOVES.B
 * from (A5+0xB8) to (A0) and ORI.B #$FF into D7; then it falls through into
 * 0x0A686A, which allocates the effect record and runs its setup. Capture:
 * abort on the 0x0A6954 rts. */
#include "bb_auto.h"

int Bb_0A6848(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0], a5 = r->a[5];

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, r->a[4] + 0x80u); /* 0x0A6848 MOVES.B (a4),d0 */
    r->d[7] = (r->d[7] & 0xFFFFFF00u)
            | (uint8_t)((r->d[7] & 0xFFu) | 0x36u);              /* 0x0A684E ori.b #$36,d7 */
    wr8(m, a0 + 0xD8u, (uint8_t)(r->d[0] >> 8));                 /* 0x0A6852 MOVEP.W d0,(a0) */
    wr8(m, a0 + 0xDAu, (uint8_t)r->d[0]);
    r->d[6] = (r->d[6] & 0xFFFFFF00u)
            | (uint8_t)((r->d[6] & 0xFFu) | 0x33u);              /* 0x0A6856 ori.b #$33,d6 */
    wr8(m, a0 + 6u, (uint8_t)(rd8(m, a0 + 6u) | 0xC8u));         /* 0x0A685A ori.b #$c8,$6(a0) */
    wr8(m, a0, rd8(m, a5 + 0xB8u));                              /* 0x0A6860 MOVES.B (a5),(a0) */
    r->d[7] = (r->d[7] & 0xFFFFFF00u)
            | (uint8_t)((r->d[7] & 0xFFu) | 0xFFu);              /* 0x0A6866 ori.b #$ff,d7 */

    /* 0x0A686E movea.l $22(a7),a0 (16-byte movem frame): the object the
     * fall-through 0x0A686A spawns. Its +0x77 byte selects the A2 table
     * (0x0A692A lea $a6c94(pc),a2) that Bb_0A686A does not model. */
    {
        uint32_t obj = rd32(m, r->a[7] + 0x12u);
        uint16_t type = rd8(m, obj + 0x77u);

        if (Bb_0A686A(m, r) < 0)             /* 0x0A686A: the real spawn */
            return -1;
        if (type != 5u)
            r->a[2] = 0x000A6C94u;           /* 0x0A692A lea $a6c94(pc),a2 */
    }
    r->a[7] -= 4u;                            /* captured on its rts */
    return 0;
}
