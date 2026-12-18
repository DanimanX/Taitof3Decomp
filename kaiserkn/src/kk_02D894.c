/* ROM 0x02D894: pop return address into A4 and return via jmp (A4) if A3+0x5C==1 or *(A3+0x2C)+1<0 or *(A3+0x30)+1<0; else roll PRNG and enter 0x02A96A. */
#include "kk_auto.h"

int Kk_02D894(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];

    r->a[4] = rd32(m, r->a[7]);                                    /* 0x02D894 movem.l (a7)+,a4 */
    r->a[7] += 4u;

    if (rd16(m, a3 + 0x5Cu) == 0x0001u) {                          /* 0x02D898..0x02D89E cmpi.w #$1,$5c(a3) ; beq.b $2d8ce */
        return 0;                                                  /* 0x02D8CE jmp (a4) */
    }
    if ((int8_t)rd8(m, rd32(m, a3 + 0x2Cu) + 1u) < 0) {            /* 0x02D8A0..0x02D8A8 tst.b ([$2c,a3],$1) ; bmi.b $2d8ce */
        return 0;                                                  /* 0x02D8CE jmp (a4) */
    }
    if ((int8_t)rd8(m, rd32(m, a3 + 0x30u) + 1u) < 0) {            /* 0x02D8AA..0x02D8B2 tst.b ([$30,a3],$1) ; bmi.w $2d8ce */
        return 0;                                                  /* 0x02D8CE jmp (a4) */
    }

    /* 0x02D8B6..0x02D8C8 (no capture reaches it yet, not counted) -> 0x02A96A -> 0x02A8A2 -> 0x000A86 (task yield, undecompiled) */
    return -1;
}
