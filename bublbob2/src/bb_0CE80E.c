/* ROM 0x0CE80E: count down the phase byte and advance on underflow. */
#include "bb_auto.h"

int Bb_0CE80E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint8_t timer = (uint8_t)(rd8(m, a6 + 0x70u) - 1u);

    wr8(m, a6 + 0x70u, timer);                       /* 0x0CE80E subq.b */
    if (timer & 0x80u) {                             /* 0x0CE812 bpl */
        wr8(m, a6 + 0x70u, (uint8_t)(timer + 1u));    /* 0x0CE814 addq.b */
        wr8(m, a6 + 0x74u, (uint8_t)(rd8(m, a6 + 0x74u) + 1u)); /* 0x0CE818 addq.b */
    }
    r->a[7] += 4u;                                   /* 0x0CE81C rts */
    return 0;
}
