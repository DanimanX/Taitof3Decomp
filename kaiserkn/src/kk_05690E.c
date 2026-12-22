/* ROM 0x05690E: name plate for region 2 */
#include "kk_auto.h"

int Kk_05690E(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x0005690Eu: goto L_05690E;
    case 0x00056922u: goto L_056922;
    default: goto L_05690E;
    }

L_05690E:
    if (rd8(m, a5 - 0x7EF5u) != 0u) { push_long(m, r, 0x000568D4u); r->pc = 0x00000CFEu; return 0; } /* 0x0568D0 jsr $cfe.w */ /* 0x05690E..0x056912 tst.b -$7ef5(a5) ; bne.w $568d0 */
    if (rd16(m, 0x001FFFFEu) != 0x0002u) { push_long(m, r, 0x000568D4u); r->pc = 0x00000CFEu; return 0; } /* 0x0568D0 jsr $cfe.w */ /* 0x056916..0x05691E cmpi.w #$2, $1ffffe.l ; bne.w $568d0 */
L_056922:
    r->a[0] = 0x0005692Au;                                             /* 0x056922 lea.l $5692a(pc), a0 */
    { r->pc = 0x0005637Cu; return 0; }                                 /* 0x056926 bra.w $5637c */
}
