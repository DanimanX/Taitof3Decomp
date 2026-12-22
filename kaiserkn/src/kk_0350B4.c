/* ROM 0x0350B4: AI handlers 0x0350B4-0x0350D3 (ptr targets of the jump table 0x03381A), ending in 0x0338FE, 0x0341F4, 0x03514A */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_0350B4(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, r->a[2] + 0x138u, 0u);                                     /* 0x0350B4 clr.w $138(a2) */
    push_long(m, r, 0x0350BEu);                                        /* 0x0350B8 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x0338FEu);           /* 0x0350BE beq.w $338fe */
    if ((uint16_t)r->d[2] < 0xA8u) return leave(r, 0x03514Au);         /* 0x0350C2 cmpi.w #$a8, d2; 0x0350C6 bcs.w $3514a */
    r->a[0] = 0x0350D4u;                                               /* 0x0350CA lea.l $350d4.l, a0 */
    return leave(r, 0x0341F4u);                                        /* 0x0350D0 bra.w $341f4 */
}
