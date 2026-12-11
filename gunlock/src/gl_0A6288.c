/* ROM 0x0A6288: upload 9 palette/color words from ROM 0xA77F1 to 0x61C2A4 via Gl_00252A with D1 high byte 0x20. */
#include "gl_auto.h"

int Gl_0A6288(const f3mem_t *m, f3regs_t *r)
{
    uint16_t i;

    push_long(m, r, r->d[7]);                   /* 0x0A6288 movem.l d7, -(a7) */
    r->d[1] = set_word(r->d[1], 0x2000u);       /* 0x0A628C move.w #$2000, d1 */
    r->a[0] = 0x0061C2A4u;                      /* 0x0A6290 lea.l $61c2a4.l, a0 */
    r->a[1] = 0x000A77F1u;                      /* 0x0A6296 lea.l $a77f1.l, a1 */

    for (i = 0u; i <= 8u; i++) {                /* 0x0A629C..0x0A62A6 moveq #8, d7; dbra d7 */
        uint8_t b = rd8(m, r->a[1]);            /* 0x0A629E move.b (a1)+, d1 */
        r->a[1] += 1u;
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | b;
        push_long(m, r, 0x000A62A6u);           /* 0x0A62A0 jsr $252a.l */
        Gl_00252A(m, r);
    }

    r->d[7] = rd32(m, r->a[7]);                 /* 0x0A62AA movem.l (a7)+, d7 */
    r->a[7] += 4u;
    r->a[7] += 4u;                              /* 0x0A62AE rts */
    return 0;
}
