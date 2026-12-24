/* ROM 0x032A76: AI handlers 0x032A76-0x032AA3 (bmi 032A80), ending in 0x030FBC, 0x032AAC, 0x032AEC */
/* DATA 0x032A70-0x032A75: command record (move 0x38, limits 0x80 and 0x40), loaded by lea.l at 0x032A0C and read as (a0), 2(a0), 4(a0) */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_032A70(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc == 0x032A76u) goto L_032A76;
L_032A76:
    wr16(m, r->a[2] + 0x138u, 0u);                                     /* 0x032A76 clr.w $138(a2) */
    push_long(m, r, 0x032A80u);                                        /* 0x032A7A jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((int16_t)r->d[0] >= 0) {                                       /* 0x032A80 bmi.w $32a8e */
        wr16(m, r->a[2] + 0x13Bu, 0x60u);                              /* 0x032A84 move.w #$60, $13b(a2) */
        return leave(r, 0x030FBCu);                                    /* 0x032A8A bra.w $30fbc */
    }
    if ((uint16_t)r->d[2] < 0xB0u) return leave(r, 0x032AACu);         /* 0x032A8E cmpi.w #$b0, d2; 0x032A92 bcs.w $32aac */
    push_long(m, r, 0x032A9Cu);                                        /* 0x032A96 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((r->d[0] & 0x1u) == 0u) return leave(r, 0x032AACu);            /* 0x032A9C btst.b #$0, d0; 0x032AA0 beq.b $32aac */
    return leave(r, 0x032AECu);                                        /* 0x032AA2 bra.b $32aec */
}
