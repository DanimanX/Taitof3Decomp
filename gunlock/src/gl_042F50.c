/* ROM 0x042F50: walk the eight long pairs at A4+0x80 .. A4+0xBF, loading each
 * pair into D0/D1 and running the 0x0258D8 helper once per pair (8 passes,
 * A3 stepping by 8):
 *
 *   042F50  lea.l $80(a4),a3
 *   042F54  move.w #$7,d7            ; pass counter
 *   042F58  move.l (a3),d0
 *   042F5A  move.l $4(a3),d1
 *   042F5E  jsr  $258d8.l
 *   042F64  lea.l $8(a3),a3
 *   042F68  dbra d7,$42f58
 *   042F6C  rts
 *
 * The capture shows D7 still 0x0000FFFF on return while A3 ends at A4+0xC0
 * (exactly eight passes), so the pass counter is not part of the visible
 * register state: it lives in a C local and D7 is left exactly as found.
 * Only A3, D0, D1 and SP (the rts pop) differ from entry. */
#include "gl_auto.h"

int Gl_042F50(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t pass;

    r->a[3] = r->a[4] + 0x80u;                     /* 0x042F50 lea.l $80(a4),a3 */

    for (pass = 0u; pass < 8u; pass++) {           /* 0x042F54 / 0x042F68 counter */
        r->d[0] = rd32(m, r->a[3]);                /* 0x042F58 move.l (a3),d0 */
        r->d[1] = rd32(m, r->a[3] + 4u);           /* 0x042F5A move.l $4(a3),d1 */

        push_long(m, r, 0x042F64u);                /* 0x042F5E jsr $258d8.l */
        Gl_0258D8(m, r);

        r->a[3] = r->a[3] + 8u;                    /* 0x042F64 lea.l $8(a3),a3 */
    }

    r->a[7] = sp + 4u;                             /* 0x042F6C rts */
    return 0;
}
