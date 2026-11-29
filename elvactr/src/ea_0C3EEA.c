/* ROM 0x0C3EEA: unlink a slot — search the A4-side table at A4+0x10C (count
 * in the word at A4+0x108) for the long equal to A2 and clear that entry, then
 * clear the long at (A3) and the word at (A2) and return:
 *
 *   0C3EEA  bsr.w $C412E                     ; drop A2 from the slot table
 *   0C3EEE  bra.b $C3EDA                     ; tail: shared clear-and-return
 *   0C3EDA  clr.l (A3)
 *   0C3EDC  clr.w (A2)
 *   0C3EDE  rts
 *
 * The tail block at 0x0C3EDA sits before this entry (the function is only the
 * 6 bytes 0x0C3EEA..0x0C3EF0 in Ghidra), so it is transplanted inline here;
 * the instructions after the bra (0x0C3EF0 move.w $C(a2),d1 ...) belong to
 * another path and are never reached from this entry.
 *
 * The helper leaves D0's low word = the slot count (A4+0x108, or the last
 * dbra value), A0 just past the scanned slot, and nothing else but the
 * cleared slot long. All other registers are unchanged by the routine. */
#include "ea_auto.h"

/* ROM 0x0C412E: clear the first table long (A4+0x10C, (D0.w)+1 entries) that
 * equals A2. cmpa.l does not write a register, so D0 changes only through the
 * dbra, and A0 always ends one long past the compared entry. */
static void ea_0C412E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0 = a4 + 0x10Cu;                     /* 0x0C412E lea.l $10C(a4),a0 */
    uint32_t d0 = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x108u); /* 0x0C4132 move.w $108(a4),d0 */

    r->d[0] = d0;
    for (;;) {
        uint32_t entry = rd32(m, a0);              /* 0x0C4136 cmpa.l (a0)+,a2 */
        a0 += 4u;
        if (entry == r->a[2]) {                    /* 0x0C4138 bne.b $C4140 */
            wr32(m, a0 - 4u, 0u);                  /* 0x0C413A clr.l -$4(a0) */
            break;                                 /* 0x0C413E rts */
        }
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)(d0 - 1u); /* 0x0C4140 dbra d0,$C4136 */
        r->d[0] = d0;
        if ((d0 & 0xFFFFu) == 0xFFFFu)
            break;                                 /* 0x0C4144 rts */
    }
    r->a[0] = a0;
}

int Ea_0C3EEA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    ea_0C412E(m, r);                               /* 0x0C3EEA bsr.w $C412E */

    wr32(m, r->a[3], 0u);                          /* 0x0C3EDA clr.l (a3) */
    wr16(m, r->a[2], 0u);                          /* 0x0C3EDC clr.w (a2) */

    r->a[7] = sp + 4u;                             /* 0x0C3EDE rts pops the caller's PC */
    return 0;
}
