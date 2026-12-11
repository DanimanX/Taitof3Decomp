/* ROM 0x08D78A: Adjust a bounded object state when its countdown expires. */
#include "gl_auto.h"

int Gl_08D78A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t object = r->a[4];
    uint32_t timer_addr = object + 0x18Au;
    uint32_t state_addr = object + 0x188u;
    uint16_t timer = rd16(m, timer_addr);
    if (timer == 0u) {                     /* 0x08D78A..0x08D78E */
        uint16_t state = rd16(m, state_addr);
        if (rd16(m, object + 0x1FEu) == 0u) { /* 0x08D790..0x08D794 */
            wr16(m, timer_addr, 8u);        /* 0x08D796 */
            --state;
            wr16(m, state_addr, state);    /* 0x08D79C */
            if ((state & 0x8000u) != 0u)   /* 0x08D7A0 */
                wr16(m, state_addr, 0u);    /* 0x08D7A2 */
            /* 0x08D7A6: join the countdown path. */
        } else {
            wr16(m, timer_addr, 8u);        /* 0x08D7A8 */
            ++state;
            wr16(m, state_addr, state);    /* 0x08D7AE */
            if ((int16_t)state > 2)        /* 0x08D7B2..0x08D7B8 */
                wr16(m, state_addr, 2u);    /* 0x08D7BA */
        }
        timer = 8u;
    }
    wr16(m, timer_addr, (uint16_t)(timer - 1u)); /* 0x08D7C0 */
    r->a[7] += 4u;                         /* 0x08D7C4 */
    return 0;
}
