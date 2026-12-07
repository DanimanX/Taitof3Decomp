/* ROM 0x003A6E: coin 2 stuck-switch check; increment frame counter at A5-0x5D6F while A5-0x5D84 == 2 (fatal COIN 2 ERROR at 30), else clear A5-0x5D6F. */
#include "gl_auto.h"

int Gl_003A6E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if (rd16(m, a5 - 0x5D84u) != 2u) {         /* 0x003A6E..0x003A74 (no capture reaches it yet, not counted) */
        wr8(m, a5 - 0x5D6Fu, 0u);              /* 0x003A86 clr.b -$5d6f(a5) */
        r->a[7] += 4u;                         /* 0x003A8A rts */
        return 0;
    }

    uint8_t cnt = (uint8_t)(rd8(m, a5 - 0x5D6Fu) + 1u); /* 0x003A76 addq.b #$1, -$5d6f(a5) */
    wr8(m, a5 - 0x5D6Fu, cnt);
    if (cnt == 0x1Eu) {                        /* 0x003A7A..0x003A80 (no capture reaches it yet, not counted) */
        return -1;                             /* 0x003B38 COIN 2 ERROR halt (infinite loop) */
    }

    r->a[7] += 4u;                             /* 0x003A84 rts */
    return 0;
}
