/* ROM 0x0C273C: "can step here" hook -- runs the two-stage record probe
 * 0x0C29AE and, when it reports 0x0000 (record not free), answers 0 without
 * doing anything; otherwise it runs the three-cell solidity probe 0x0C2776
 * and returns whatever that leaves.
 *
 *   0C273C  jsr   $c29ae.l                  ; D0.w = 0xFFFF / 0x0000
 *   0C2742  beq.b $c274c                   ; Z from ext.w D0 (D0.w == 0)
 *   0C2744  jsr   $c2776.l
 *   0C274A  rts
 *   0C274C  moveq #$0,d0
 *   0C274E  rts
 *
 * Only D0 (and the callees' own effects) changes; A7 ends at entry SP + 4. */
#include "ea_auto.h"

int Ea_0C273C(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0C2742u);                    /* 0x0C273C jsr $c29ae.l */
    if (Ea_0C29AE(m, r) < 0)
        return -1;
    if ((uint16_t)r->d[0] == 0u) {                 /* 0x0C2742 beq.b $c274c */
        r->d[0] = 0u;                              /* 0x0C274C moveq #$0,d0 */
        r->sr = (uint16_t)((r->sr & ~0x000Fu) | 0x0004u);
        r->a[7] += 4u;                             /* 0x0C274E rts */
        return 0;
    }

    push_long(m, r, 0x0C274Au);                    /* 0x0C2744 jsr $c2776.l */
    if (Ea_0C2776(m, r) < 0)
        return -1;

    r->a[7] += 4u;                                 /* 0x0C274A rts pops the caller's PC */
    return 0;
}
