/* ROM 0x0C412E: search the A2 pointer table at A4+0x10C for the entry equal to
 * A2 (word count at A4+0x108), clear the matching long, and leave A0 just past it.
 *
 *   0C412E  lea.l    $10c(a4),a0
 *   0C4132  move.w   $108(a4),d0     ; .w write: only D0's low word changes
 *   0C4136  cmpa.l   (a0)+,a2        ; compare A2 with the long at (A0), A0 += 4
 *   0C4138  bne.b    0C4140          ; no match -> decrement the counter
 *   0C413A  clr.l    -$4(a0)         ; match: clear the entry just compared
 *   0C413E  rts
 *   0C4140  dbra     d0,0C4136       ; count+1 compares in all; dbra ignores flags
 *   0C4144  rts
 *
 * The matching path returns at 0x0C413E with D0/A0 as loaded, the exhausted path
 * at 0x0C4144 with D0.w = $FFFF; both leave every other register alone and only
 * the matched long in Work RAM changes. */
#include "ea_auto.h"

int Ea_0C412E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a2 = r->a[2];
    uint32_t a0, d0;
    uint16_t cnt;

    a0 = a4 + 0x010Cu;                              /* 0x0C412E lea.l $10c(a4),a0 */

    cnt = rd16(m, a4 + 0x0108u);                    /* 0x0C4132 move.w $108(a4),d0 */
    d0 = set_word(r->d[0], cnt);

    for (;;) {
        uint32_t v = rd32(m, a0);                   /* 0x0C4136 cmpa.l (a0)+,a2 */
        a0 += 4u;
        if (a2 == v) {
            wr32(m, a0 - 4u, 0u);                   /* 0x0C413A clr.l -$4(a0) */
            break;                                  /* 0x0C413E rts */
        }
        cnt = (uint16_t)(cnt - 1u);                 /* 0x0C4140 dbra d0,0C4136 */
        d0 = set_word(d0, cnt);
        if (cnt == 0xFFFFu)
            break;                                  /* 0x0C4144 rts */
    }

    r->d[0] = d0;
    r->a[0] = a0;
    r->a[7] += 4u;                                  /* rts pops the return address */
    return 0;
}
