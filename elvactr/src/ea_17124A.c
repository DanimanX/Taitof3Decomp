/* ROM 0x17124A: third ring-stack pusher — while the free-count word at
 * A5+0x1CFE is non-zero, push an 8-word record downward from the top pointer
 * at A5+0x1D1C: {0,0}, D0.w, D1.w, D2.w, {0,0} and the long at
 * (A1 + (int16)D4.w) (brief extension 0x4000: scale 1, disp 0). */
#include "ea_auto.h"

int Ea_17124A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a3;

    if ((int16_t)rd16(m, a5 + 0x1CFEu) == 0) {      /* 0x17124A tst.w ; 0x17124E beq */
        r->a[7] += 4u;                              /* 0x17126E rts */
        return 0;
    }

    a3 = rd32(m, a5 + 0x1D1Cu);                     /* 0x171250 movea.l $1d1c(a5),a3 */
    a3 -= 2u; wr16(m, a3, 0u);                      /* 0x171254 clr.w -(a3) */
    a3 -= 2u; wr16(m, a3, 0u);                      /* 0x171256 clr.w -(a3) */
    a3 -= 2u; wr16(m, a3, (uint16_t)r->d[2]);       /* 0x171258 move.w d2,-(a3) */
    a3 -= 2u; wr16(m, a3, (uint16_t)r->d[1]);       /* 0x17125A move.w d1,-(a3) */
    a3 -= 2u; wr16(m, a3, (uint16_t)r->d[0]);       /* 0x17125C move.w d0,-(a3) */
    a3 -= 2u; wr16(m, a3, 0u);                      /* 0x17125E clr.w -(a3) */
    a3 -= 2u; wr16(m, a3, 0u);                      /* 0x171260 clr.w -(a3) */
    a3 -= 4u;                                       /* 0x171262 move.l (a1,d4.w),-(a3) */
    wr32(m, a3, rd32(m, r->a[1] +
                  (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[4]));
    r->a[3] = a3;

    wr16(m, a5 + 0x1CFEu,                           /* 0x171266 subq.w #1,$1cfe(a5) */
         (uint16_t)(rd16(m, a5 + 0x1CFEu) - 1u));
    wr32(m, a5 + 0x1D1Cu, a3);                      /* 0x17126A move.l a3,$1d1c(a5) */
    r->a[7] += 4u;                                  /* 0x17126E rts */
    return 0;
}
