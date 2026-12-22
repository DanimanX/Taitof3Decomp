/* ROM 0x061DC0: if bit 0 of D2 is clear, increment a word counter at A5-0x7ED4 by 2; otherwise just return */
#include "kk_auto.h"

int Kk_061DC0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d2 = r->d[2];

    /* 0x061DC0  btst.b #$0, d2 ; 0x061DC4 beq.w $61dca */
    if (d2 & 1u) {
        /* 0x061DC8  rts */
        r->a[7] = sp + 4u;
        return 0;
    }

    /* 0x061DCA  addq.w #$2, -$7ED4(a5) */
    {
        uint32_t addr = a5 + (uint32_t)(int16_t)0x812C; /* -0x7ED4 as signed 16-bit = 0x812C */
        uint16_t v = rd16(m, addr);
        wr16(m, addr, v + 2u);
    }

    /* 0x061DCE  rts */
    r->a[7] = sp + 4u;
    return 0;
}
