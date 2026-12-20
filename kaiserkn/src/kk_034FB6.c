/* ROM 0x034FB6: swap D0, load D0.w=(A0) and D1.l=2(A0), and call Kk_02AA50 (yields at 0x000A86). */
#include "kk_auto.h"

int Kk_034FB6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = r->d[0];
    uint32_t a0 = r->a[0];

    d0 = (d0 << 16) | (d0 >> 16);                                  /* 0x034FB6 swap d0 */
    d0 = set_word(d0, rd16(m, a0));                                /* 0x034FB8 move.w (a0), d0 */
    r->d[0] = d0;
    r->d[1] = rd32(m, a0 + 2u);                                    /* 0x034FBA move.l $2(a0), d1 */
    push_long(m, r, 0x00034FC4u);                                  /* 0x034FBE jsr $2aa50.l */
    if (Kk_02AA50(m, r) < 0) {
        return -1;
    }
    return 0;
    /* 0x034FC4 rts (no capture reaches it yet, not counted) */
}
