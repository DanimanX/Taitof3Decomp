/* ROM 0x0355F8: AI handlers 0x0355F8-0x035619 (ptr targets of the jump table 0x03381A), ending in 0x0338FE, 0x035690, 0x035706 */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_0355F8(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, r->a[2] + 0x138u, 0u);                                     /* 0x0355F8 clr.w $138(a2) */
    push_long(m, r, 0x035602u);                                        /* 0x0355FC jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x0338FEu);           /* 0x035602 beq.w $338fe */
    if ((uint16_t)r->d[2] > 0xD3u) return leave(r, 0x035706u);         /* 0x035606 cmpi.w #$d3, d2; 0x03560A bhi.w $35706 */
    if ((uint16_t)r->d[2] > 0xA8u) return leave(r, 0x035690u);         /* 0x03560E cmpi.w #$a8, d2; 0x035612 bhi.w $35690 */
    return leave(r, 0x035858u);                                        /* 0x035616 bra.w $35858 */
}
