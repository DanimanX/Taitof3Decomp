/* ROM 0x014228: decrement layer timer at (A4+0x40); when negative, call 0x009DFC and advance state to 0x01423E. */
#include "gl_auto.h"

int Gl_014228(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    int16_t timer = (int16_t)(rd16(m, a4 + 0x40u) - 1u); /* 0x014228 subq.w #$1, $40(a4) */

    wr16(m, a4 + 0x40u, (uint16_t)timer);
    if (timer >= 0) {                               /* 0x01422C bmi.b $14230 */
        r->a[7] += 4u;                              /* 0x01422E rts */
        return 0;
    }

    push_long(m, r, 0x00014236u);                   /* 0x014230 jsr $9dfc.l */
    if (Gl_009DFC(m, r) < 0)
        return -1;
    wr32(m, a4, 0x0001423Eu);                       /* 0x014236 move.l #$1423e, (a4) */
    r->a[7] += 4u;                                  /* 0x01423C rts */
    return 0;
}
