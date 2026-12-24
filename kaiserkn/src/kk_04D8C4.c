/* ROM 0x04D8C4: initialize palette-cycle object state A2 from descriptor -(A2+8) and queue task 0x002D50 or 0x002D2C. */
#include "kk_auto.h"

int Kk_04D8C4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a0;
    uint16_t val;

    if (r->pc == 0x002D2Cu) { if (Kk_002D2C(m, r) < 0) return -1; r->pc = rd32(m, r->a[7] - 4u); return 0; }   /* back at the address that its rts took */
    wr16(m, a2 - 4u, 0x0002u);                                     /* 0x04D8C4 move.w #$2,-$4(a2) */
    wr32(m, a2 - 0x0Cu, 0x0004D8ECu);                              /* 0x04D8CA move.l #$4d8ec,-$c(a2) */
    a0 = rd32(m, a2 - 8u);                                         /* 0x04D8D2 movea.l -$8(a2),a0 */
    r->a[0] = a0;
    r->a[1] = rd32(m, a0);                                         /* 0x04D8D8 movea.l (a0),a1 */
    r->d[0] = (uint32_t)rd16(m, a0 + 4u);                          /* 0x04D8D6..0x04D8DA moveq #$0,d0 ; move.w $4(a0),d0 */
    val = rd16(m, a0 + 6u);                                        /* 0x04D8DE move.w $6(a0),(a2) */
    wr16(m, a2, val);
    if ((int16_t)val >= 0) {                                       /* 0x04D8E2 bmi.b $4d8e8 */
        return Kk_002D50(m, r);                                    /* 0x04D8E4 jmp $2d50.w */
    }
    return Kk_002D2C(m, r);                                       /* 0x04D8E8 jmp $2d2c.w */
}
