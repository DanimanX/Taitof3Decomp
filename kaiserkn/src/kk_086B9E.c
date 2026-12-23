/* ROM 0x086B9E: loop that calls 0x086D00 for ever; 0x086BA4: clear the selection of the player viewer, goes on at 0x086BB2.
 * Every jsr ends the run: return address pushed, r->pc = callee; the
 * code goes on at that return address. */
#include "kk_auto.h"

int Kk_086B9E(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x086BA4u: goto L_086BA4;
    case 0x086BA2u: goto L_086BA2;
    default: goto L_086B9E;
    }
L_086B9E:
    push_long(m, r, 0x086BA2u);                                        /* 0x086B9E jsr $86d00(pc) */
    r->pc = 0x086D00u;
    return 0;
L_086BA2:
    goto L_086B9E;                                                     /* 0x086BA2 bra.b $86b9e */
L_086BA4:
    r->d[0] = 0xFFFFFFFFu;                                             /* 0x086BA4 moveq #$ff, d0 */
    wr8(m, r->a[5] + 0x760Eu, (uint8_t)r->d[0]);                       /* 0x086BA6 move.b d0, $760e(a5) */
    wr8(m, r->a[5] + 0x760Fu, (uint8_t)r->d[0]);                       /* 0x086BAA move.b d0, $760f(a5) */
    wr8(m, r->a[5] + 0x7614u, 0u);                                     /* 0x086BAE sf.b $7614(a5) */
    r->pc = 0x086BB2u;
    return 0;
}
