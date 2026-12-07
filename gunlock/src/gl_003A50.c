/* ROM 0x003A50: coin 1 stuck-switch check; increment frame counter at A5-0x5D70 while A5-0x5D86 == 2 (fatal COIN 1 ERROR at 30), else clear A5-0x5D70. */
#include "gl_auto.h"

int Gl_003A50(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if (rd16(m, a5 - 0x5D86u) != 2u) {         /* 0x003A50..0x003A56 (no capture reaches it yet, not counted) */
        wr8(m, a5 - 0x5D70u, 0u);              /* 0x003A68 clr.b -$5d70(a5) */
        r->a[7] += 4u;                         /* 0x003A6C rts */
        return 0;
    }

    uint8_t cnt = (uint8_t)(rd8(m, a5 - 0x5D70u) + 1u); /* 0x003A58 addq.b #$1, -$5d70(a5) */
    wr8(m, a5 - 0x5D70u, cnt);
    if (cnt == 0x1Eu) {                        /* 0x003A5C..0x003A62 (no capture reaches it yet, not counted) */
        return -1;                             /* 0x003AD0 COIN 1 ERROR halt (infinite loop) */
    }

    r->a[7] += 4u;                             /* 0x003A66 rts */
    return 0;
}
