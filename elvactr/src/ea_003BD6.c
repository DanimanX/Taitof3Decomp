/* ROM 0x003BD6: script-step trampoline. Pop the next handler address from the
 * ROM script cursor A3, park the advanced cursor in the task context at
 * A4+0x1C, call the handler, reload the cursor from that slot (the handler is
 * allowed to rewrite it) and tail-branch into the 0x003DBE re-arm thunk:
 *
 *   003BD6  movea.l (A3)+,A0
 *   003BD8  move.l  A3,$1C(A4)
 *   003BDC  jsr     (A0)
 *   003BDE  movea.l $1C(A4),A3
 *   003BE2  bra.w   $003DBE
 *   003DBE  move.l  A3,$1C(A4)
 *   003DC0  rts
 *
 * A4 is the task context, A3 the script cursor. On return D0/D1/A1 and
 * A4..A6 are unchanged, A0 holds the handler address, A3 the reloaded cursor
 * and SP = entry SP + 4. */
#include "ea_auto.h"

/* ROM 0x00158F0C: bchg.b #0,$CF(A4) ; rts -- flip bit 0 of the task's flag
 * byte. No other byte and no register changes. */
static void Ea_H158F0C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t p = r->a[4] + 0xCFu;

    wr8(m, p, (uint8_t)(rd8(m, p) ^ 0x01u));
}

int Ea_003BD6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a3 = r->a[3], a4 = r->a[4];
    uint32_t a0;

    a0 = rd32(m, a3);                      /* 0x003BD6 movea.l (A3)+,A0 */
    a3 += 4u;
    wr32(m, a4 + 0x1Cu, a3);               /* 0x003BD8 move.l A3,$1C(A4) */

    r->a[0] = a0;
    switch (a0) {                          /* 0x003BDC jsr (A0) */
    case 0x00158F0Cu:
        Ea_H158F0C(m, r);
        break;
    case 0x0015ABF0u:
        /* Sound-command handler: reads A4+0x46/0x4A, maps a nibble through
         * 0x000BDE8C and queues sound 0x15+table[nibble] via 0x00002F3A,
         * which writes the 0xC00000 DPRAM and the sound queue at A5-0x7E2C.
         * That driver chain (0x00002F3A -> 0x00002E8C / 0x00003706) is not
         * translated, so this target is left undecompiled. */
        return -1;
    default:
        return -1;                         /* handler not translated */
    }

    a3 = rd32(m, a4 + 0x1Cu);              /* 0x003BDE movea.l $1C(A4),A3 */
    r->a[3] = a3;
    wr32(m, a4 + 0x1Cu, a3);               /* 0x003DBE move.l A3,$1C(A4) */
    r->a[7] = sp + 4u;                     /* 0x003DC0 rts */
    return 0;
}
