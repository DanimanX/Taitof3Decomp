/* ROM 0x0CE7D8: count down the phase timer and signal the next substep on expiry. */
#include "bb_auto.h"

int Bb_0CE7D8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint16_t timer = (uint16_t)(rd16(m, a6 + 0x64u) - 1u);

    wr16(m, a6 + 0x64u, timer);                       /* 0x0CE7D8 subq.w */
    if (timer & 0x8000u) {                            /* 0x0CE7DC bpl */
        uint32_t flags = r->a[5] + 0x6F00u;

        wr8(m, flags, (uint8_t)(rd8(m, flags) | 2u));  /* 0x0CE7DE bset */
        wr32(m, a6 + 0x64u, 0u);                     /* 0x0CE7E4 clr.l */
        wr8(m, a6 + 0x74u, (uint8_t)(rd8(m, a6 + 0x74u) + 1u)); /* 0x0CE7E8 addq.b */
    }
    r->a[7] += 4u;                                    /* 0x0CE7EC rts */
    return 0;
}
