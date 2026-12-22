/* ROM 0x0359DA: AI handlers 0x0359DA-0x035A0F (bhi 0359F6), ending in 0x0338FE, 0x0341F4, 0x0358E2 */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_0359DA(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, r->a[2] + 0x138u, 0u);                                     /* 0x0359DA clr.w $138(a2) */
    push_long(m, r, 0x0359E4u);                                        /* 0x0359DE jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x0338FEu);           /* 0x0359E4 beq.w $338fe */
    if ((int16_t)rd16(m, r->a[3] + 0x62u) > 0x16) return leave(r, 0x0358E2u); /* 0x0359E8 cmpi.w #$16, $62(a3); 0x0359EE bgt.w $358e2 */
    if ((uint16_t)r->d[2] <= 0xCAu) {                                  /* 0x0359F2 cmpi.w #$ca, d2; 0x0359F6 bhi.w $35a06 */
        if ((uint16_t)r->d[2] > 0x80u) return leave(r, 0x035A7Cu);     /* 0x0359FA cmpi.w #$80, d2; 0x0359FE bhi.w $35a7c */
        return leave(r, 0x035AF2u);                                    /* 0x035A02 bra.w $35af2 */
    }
    r->a[0] = 0x035A10u;                                               /* 0x035A06 lea.l $35a10.l, a0 */
    return leave(r, 0x0341F4u);                                        /* 0x035A0C bra.w $341f4 */
}
