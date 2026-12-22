/* ROM 0x033C26: pack (A1).w into D0 high word, (A0).w into D0 low word, 2(A0).l into D1, and call 0x02AA50. */
#include "kk_auto.h"

static int rts(const f3mem_t *m, f3regs_t *r)
{
    r->pc = rd32(m, r->a[7]);
    r->a[7] += 4u;
    return 0;
}

int Kk_033C26(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x033C36u: goto L_033C36;
    default: goto L_033C26;
    }

L_033C26:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[1]));                     /* 0x033C26 move.w (a1), d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x033C28 swap d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0]));                     /* 0x033C2A move.w (a0), d0 */
    r->d[1] = rd32(m, r->a[0] + 2u);                                   /* 0x033C2C move.l $2(a0), d1 */
    push_long(m, r, 0x033C36u);                                        /* 0x033C30 jsr $2aa50.l */
    r->pc = 0x02AA50u;
    if (Kk_02AA50(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_033C36:
    return rts(m, r);                                                  /* 0x033C36 rts */
}
