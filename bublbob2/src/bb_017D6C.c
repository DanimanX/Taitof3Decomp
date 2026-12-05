/* ROM 0x017D6C: the two-long pointer table at 0x017D68 (0x00EBF4, 0x00EBAC)
 * ends here, so this entry executes its own second long as an instruction —
 * `ori.b #$AC,D0` (0x0000 with extension word 0xEBAC) — and then falls into
 * the real routine at 0x017D70 (player contact with the four hazard slots):
 *
 *   017D6C  ori.b #$ac,d0         (0x0000 0xEBAC, inside the table)
 *   017D70  movem.l d0-d3/a0-a2,-(a7) ... rts at 0x017E46
 *
 * Only the ORI is new; the body is Bb_017D70. 0x017E48 is the next routine. */
#include "bb_auto.h"

int Bb_017D6C(const f3mem_t *m, f3regs_t *r)
{
    uint8_t b = (uint8_t)((uint8_t)r->d[0] | 0xACu);

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;         /* 0x017D6C ori.b #$ac,d0 */
    r->sr = (uint16_t)((r->sr & 0xFFF0u)            /* ori clears V and C */
                       | (b & 0x80u ? 8u : 0u)      /* N */
                       | (b == 0u ? 4u : 0u));      /* Z */
    return Bb_017D70(m, r);                         /* 0x017D70 (rts pops the caller's PC) */
}
