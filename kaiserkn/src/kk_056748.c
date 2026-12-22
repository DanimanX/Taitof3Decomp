/* ROM 0x056748: name plate for region 2: pick the palette set */
#include "kk_auto.h"

int Kk_056748(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x00056748u: goto L_056748;
    case 0x00056754u: goto L_056754;
    case 0x00056764u: goto L_056764;
    default: goto L_056748;
    }

L_056748:
    if (rd16(m, 0x001FFFFEu) != 0x0002u) { push_long(m, r, 0x000567AAu); r->pc = 0x00000CFEu; return 0; } /* 0x0567A6 jsr $cfe.w */ /* 0x056748..0x056750 cmpi.w #$2, $1ffffe.l ; bne.w $567a6 */
L_056754:
    r->a[0] = 0x00056764u;                                             /* 0x056754 lea.l $56764(pc), a0 */
    if (rd16(m, a5 - 0x1E4Cu) == 0u) { r->pc = 0x0005637Cu; return 0; } /* 0x056758..0x05675C tst.w -$1e4c(a5) ; beq.w $5637c */
    { r->pc = 0x0005638Au; return 0; }                                 /* 0x056760 bra.w $5638a */
L_056764:
    r->a[0] = 0x0005677Cu;                                             /* 0x056764 lea.l $5677c(pc), a0 */
    if ((int8_t)(uint8_t)r->d[6] <= 48) { r->pc = 0x000567AAu; return 0; } /* 0x056768..0x05676C cmpi.b #$30, d6 ; ble.w $567aa */
    if ((uint8_t)r->d[6] == 0x31u) { r->pc = 0x00056398u; return 0; }  /* 0x056770..0x056774 cmpi.b #$31, d6 ; beq.w $56398 */
    { r->pc = 0x000563E2u; return 0; }                                 /* 0x056778 bra.w $563e2 */
}
