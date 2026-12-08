/* ROM 0x059BCE: per-frame ramp clamp on the two longs at A4+0x10 (current
 * value) and A4+0x20 (step). Below 0x10000 it does nothing; near the 0xDE00
 * limit the step is decremented by 0x40 (never below 0, and reset to the
 * 0x10000 floor if it goes negative), otherwise the step is ramped up by
 * 0x40 up to 0x400. Then the step is added to the current value. */
#include "gl_auto.h"

int Gl_059BCE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t cur, step;

    cur = rd32(m, a4 + 0x10u);                      /* 0x059BCE */
    if ((int32_t)(cur - 0x10000u) < 0) {            /* bmi 0x59BDA */
        cur = rd32(m, a4 + 0x10u);                  /* 0x059BDA */
        if ((int32_t)(cur - 0xDE00u) < 0) {         /* bmi 0x59BFC */
            step = rd32(m, a4 + 0x20u);             /* 0x059BFC */
            if ((int32_t)(step - 0x400u) < 0) {     /* bpl 0x59C0E not taken */
                step += 0x40u;                      /* 0x059C06 addi.l */
                wr32(m, a4 + 0x20u, step);
            }
        } else {
            step = rd32(m, a4 + 0x20u) - 0x40u;     /* 0x059BE4 subi.l */
            wr32(m, a4 + 0x20u, step);
            if ((int32_t)step < 0) {                /* bpl 0x59C0E not taken */
                wr32(m, a4 + 0x10u, 0x10000u);      /* 0x059BEE */
                wr32(m, a4 + 0x20u, 0u);            /* 0x059BF6 */
                r->a[7] += 4u;                      /* 0x059BFA rts */
                return 0;
            }
        }
        r->d[0] = rd32(m, a4 + 0x20u);              /* 0x059C0E */
        wr32(m, a4 + 0x10u, rd32(m, a4 + 0x10u) + r->d[0]); /* 0x059C12 */
    }
    r->a[7] += 4u;                                  /* 0x059BD8 / 0x059C16 rts */
    return 0;
}
