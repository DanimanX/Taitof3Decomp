/* ROM 0x029792: set D6.w to 0x8900 and dispatch region-specific debug/build text if ROM word 0x1FFFFE is 1 or 2. */
#include "kk_auto.h"

int Kk_029792(const f3mem_t *m, f3regs_t *r)
{
    uint16_t flag;

    r->d[6] = set_word(r->d[6], 0x8900u);                          /* 0x029792 move.w #$8900,d6 */
    flag = rd16(m, 0x001FFFFEu);                                   /* 0x029796 cmpi.w #$1,$1ffffe.l */
    if (flag == 1u) {                                              /* 0x02979E beq.w $297b0 */
        /* 0x0297B0 (no capture reaches it yet, not counted) */
        return -1;
    }
    if (flag == 2u) {                                              /* 0x0297A2..0x0297AA cmpi.w #$2,$1ffffe.l ; beq.w $29988 */
        /* 0x029988 (no capture reaches it yet, not counted) */
        return -1;
    }
    r->a[7] += 4u;                                                 /* 0x0297AE rts */
    return 0;
}
