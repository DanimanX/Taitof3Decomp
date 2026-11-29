/* ROM 0x003C02: pop a long off the list pointed at by A3, hand it to
 * 0x003DC4, store its result in A4+0x14, then re-arm through the shared
 * epilogue at 0x003DBE which copies the *next* list entry to A4+0x1C:
 *
 *   003C02  move.l  (A3)+,D0        ; fetch entry, advance the list cursor
 *   003C04  bsr.w   0x003DC4        ; D0 = result for that entry
 *   003C08  move.l  D0,$14(A4)      ; live/count field
 *   003C0C  bra.w   0x003DBE        ; -> 003DBE move.l A3,$1C(A4) ; rts
 *
 * Only D0 changes and A3 advances by 4 (plus whatever the callee does to its
 * caller-saved registers); A4/A5 keep their values. */
#include "ea_auto.h"

int Ea_003C02(const f3mem_t *m, f3regs_t *r)
{
    /* 0x003C02 move.l (A3)+,D0 */
    r->d[0] = rd32(m, r->a[3]);
    r->a[3] = r->a[3] + 4u;

    /* 0x003C04 bsr.w 0x003DC4 (callee pops the return address itself) */
    push_long(m, r, 0x003C08u);
    Ea_003DC4(m, r);

    /* 0x003C08 move.l D0,$14(A4) */
    wr32(m, r->a[4] + 0x0014u, r->d[0]);

    /* 0x003C0C bra.w 0x003DBE: move.l A3,$1C(A4) ; rts */
    wr32(m, r->a[4] + 0x001Cu, r->a[3]);

    r->a[7] = r->a[7] + 4u;                        /* rts pops the caller's PC */
    return 0;
}
