/* ROM 0x034FB6: swap D0, load D0.w=(A0) and D1.l=2(A0), and call Kk_02AA50 (yields at 0x000A86). */
#include "kk_auto.h"

static int rts(const f3mem_t *m, f3regs_t *r)
{
    r->pc = rd32(m, r->a[7]);
    r->a[7] += 4u;
    return 0;
}

int Kk_034FB6(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x034FC4u: goto L_034FC4;
    default: goto L_034FB6;
    }

L_034FB6:
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x034FB6 swap d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0]));                     /* 0x034FB8 move.w (a0), d0 */
    r->d[1] = rd32(m, r->a[0] + 2u);                                   /* 0x034FBA move.l $2(a0), d1 */
    push_long(m, r, 0x034FC4u);                                        /* 0x034FBE jsr $2aa50.l */
    r->pc = 0x02AA50u;
    if (Kk_02AA50(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_034FC4:
    return rts(m, r);                                                  /* 0x034FC4 rts */
}
