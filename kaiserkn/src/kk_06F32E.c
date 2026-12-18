/* ROM 0x06F32E: set (A0).w bonus based on A5+0x6A7C flag and signed D6.w (>9 -> +10, >99 -> +20). */
#include "kk_auto.h"

int Kk_06F32E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    int16_t d6s = (int16_t)(r->d[6] & 0xFFFFu);

    wr16(m, a0, 0u);                                               /* 0x06F32E move.w #0,(a0) */
    if (rd8(m, r->a[5] + 0x6A7Cu) != 0u) {                         /* 0x06F332..0x06F336 tst.b $6a7c(a5) ; beq.b $6f34c */
        if (d6s > 9) {                                             /* 0x06F338..0x06F33C cmpi.w #9,d6 ; ble.b $6f34c */
            wr16(m, a0, (uint16_t)(rd16(m, a0) + 10u));            /* 0x06F33E addi.w #$a,(a0) */
            if (d6s > 99) {                                        /* 0x06F342..0x06F346 cmpi.w #$63,d6 ; ble.b $6f34c */
                wr16(m, a0, (uint16_t)(rd16(m, a0) + 20u));        /* 0x06F348 addi.w #$14,(a0) */
            }
        }
    }

    r->a[7] += 4u;                                                 /* 0x06F34C rts */
    return 0;
}
